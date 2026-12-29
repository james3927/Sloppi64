/**
 * sloppi_adapter.cpp - Custom GekkoNetAdapter implementing STUN-style UDP rendezvous,
 * simultaneous UDP hole punching (WAN + LAN hairpin), and automatic relay fallback.
 *
 * Wire format matches server/sloppi/sloppi_server/udp_rendezvous.py:
 *   PKT_HELLO      (0x01, 20B): "SLPR" | 0x01 | slot | lan_port(be16) | token(be64) | lan_ip(4B)
 *   PKT_PEER_INFO  (0x02, 26B): "SLPR" | 0x02 | peer_slot | pub_port(be16) | token(be64) | pub_ip(4B) | lan_ip(4B) | lan_port(be16)
 *   PKT_PUNCH_PING (0x03, 16B): "SLPR" | 0x03 | slot | 0(be16) | token(be64)
 *   PKT_PUNCH_PONG (0x04, 16B): "SLPR" | 0x04 | slot | 0(be16) | token(be64)
 *   PKT_RELAY_DATA (0x05, 16B+): "SLPR" | 0x05 | slot | target(be16) | token(be64) | <raw GekkoNet payload>
 *   Rooms append a private slot key to HELLO and also frame direct data (0x06).
 *   Legacy pairs keep target=0 and unframed direct data.
 */
#include "sloppi_adapter.h"
#include "sloppi_ping.h"

#include <atomic>
#include <chrono>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <memory>
#include <mutex>
#include <thread>
#include <vector>

#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <winsock2.h>
#include <ws2tcpip.h>
typedef SOCKET SloppiSock;
#define SLOPPI_BAD_SOCK INVALID_SOCKET
#define sloppi_close_sock closesocket
#else
#include <arpa/inet.h>
#include <fcntl.h>
#include <netdb.h>
#include <netinet/in.h>
#include <sys/select.h>
#include <sys/socket.h>
#include <unistd.h>
typedef int SloppiSock;
#define SLOPPI_BAD_SOCK (-1)
#define sloppi_close_sock close
#endif

extern "C" {
#include "port_log.h"
}

namespace {

constexpr uint8_t kMagic[4] = { 'S', 'L', 'P', 'R' };
constexpr uint8_t kPktHello = 0x01;
constexpr uint8_t kPktPeerInfo = 0x02;
constexpr uint8_t kPktPunchPing = 0x03;
constexpr uint8_t kPktPunchPong = 0x04;
constexpr uint8_t kPktRelayData = 0x05;

constexpr int kHelloSize = 20;
constexpr int kPeerInfoSize = 26;
constexpr int kRelayHdrSize = 16;

uint64_t NowMs() {
    using namespace std::chrono;
    return (uint64_t)duration_cast<milliseconds>(steady_clock::now().time_since_epoch()).count();
}

void WriteBE16(uint8_t *p, uint16_t v) {
    p[0] = (uint8_t)(v >> 8);
    p[1] = (uint8_t)(v & 0xFF);
}

void WriteBE64(uint8_t *p, uint64_t v) {
    for (int i = 7; i >= 0; --i) {
        p[7 - i] = (uint8_t)((v >> (i * 8)) & 0xFF);
    }
}

uint16_t ReadBE16(const uint8_t *p) {
    return (uint16_t)(((uint16_t)p[0] << 8) | p[1]);
}

uint64_t ReadBE64(const uint8_t *p) {
    uint64_t v = 0;
    for (int i = 0; i < 8; ++i) {
        v = (v << 8) | p[i];
    }
    return v;
}

bool HasMagic(const uint8_t *buf, int len) {
    return len >= 16 && std::memcmp(buf, kMagic, 4) == 0;
}

SloppiSock sSock = SLOPPI_BAD_SOCK;
std::atomic<int> sState{SLOPPI_TRANS_IDLE}; // the check's thread may write it too (TakeDirect)
int sLocalSlot = 0;
uint64_t sToken = 0;
uint16_t sLocalPort = 0;
uint32_t sLocalLanIpNet = 0; /* network byte order */

sockaddr_in sServerAddr = {};
struct Peer {
    sockaddr_in pub = {}, lan = {}, direct = {};
    sockaddr_in heard[4] = {}; // where their punches came from, when that is none of the addresses the server named
    unsigned heardCount = 0;
    uint64_t punchStart = 0;
    bool known = false, relay = false;
};
constexpr int kMaxPlayers = 4;
constexpr uint8_t kPktDirectData = 6;
Peer sPeers[kMaxPlayers];
int sPlayerCount = 2;
uint64_t sSlotKey = 0; // Zero for legacy pairs only.
// The secret each other player and we share, in a room of more than two: everybody there has the session token, so only
// this says who sent a punch or direct data. Zero: the token stands in (two players, or a server that sends none).
uint64_t sPeerKeys[kMaxPlayers] = {};
const char *const kAddresses[] = {"sloppi:0", "sloppi:1", "sloppi:2", "sloppi:3"};

bool IsPeer(int slot) {
    return slot >= 0 && slot < sPlayerCount && slot != sLocalSlot;
}

// What a punch or direct data between that player and us carries. What goes through the server carries the session token:
// the server knows the sender by their address.
uint64_t PairKey(int slot) {
    return sPeerKeys[slot] ? sPeerKeys[slot] : sToken;
}

bool SameEndpoint(const sockaddr_in &a, const sockaddr_in &b) {
    return a.sin_port && a.sin_port == b.sin_port && a.sin_addr.s_addr == b.sin_addr.s_addr;
}

bool sForceRelay = false;
bool sNoPong = false; // tests only (SSB64_SLOPPI_TEST_NO_PONG): our punch hears no answer, while we still answer theirs
uint64_t sStartMs = 0;
uint64_t sLastSendMs = 0;

#ifdef SRD_NETPLAY
std::vector<GekkoNetResult *> sRecvBatch;
#endif

uint32_t DetectLocalLanIp() {
    char host[256] = {};
    if (gethostname(host, sizeof(host) - 1) == 0) {
        addrinfo hints = {};
        hints.ai_family = AF_INET;
        hints.ai_socktype = SOCK_DGRAM;
        addrinfo *res = nullptr;
        if (getaddrinfo(host, nullptr, &hints, &res) == 0 && res != nullptr) {
            for (addrinfo *p = res; p != nullptr; p = p->ai_next) {
                const auto *sin = reinterpret_cast<const sockaddr_in *>(p->ai_addr);
                const uint32_t ip_h = ntohl(sin->sin_addr.s_addr);
                if ((ip_h >> 24) == 127 || (ip_h >> 16) == 0xA9FE) continue;
                const uint32_t out = sin->sin_addr.s_addr;
                freeaddrinfo(res);
                return out;
            }
            freeaddrinfo(res);
        }
    }
    return htonl(INADDR_LOOPBACK);
}

void SendHello() {
    if (sSock == SLOPPI_BAD_SOCK) return;
    uint8_t pkt[kHelloSize + 8];
    std::memcpy(pkt, kMagic, 4);
    pkt[4] = kPktHello;
    pkt[5] = (uint8_t)sLocalSlot;
    WriteBE16(pkt + 6, sLocalPort);
    WriteBE64(pkt + 8, sToken);
    std::memcpy(pkt + 16, &sLocalLanIpNet, 4);
    if (sSlotKey) WriteBE64(pkt + kHelloSize, sSlotKey);
    sendto(sSock, (const char *)pkt, sSlotKey ? kHelloSize + 8 : kHelloSize, 0, (const sockaddr *)&sServerAddr, sizeof(sServerAddr));
}

void SendPunch(int slot, uint8_t type, const sockaddr_in &dst) {
    if (sSock == SLOPPI_BAD_SOCK || dst.sin_port == 0) return;
    uint8_t pkt[kRelayHdrSize];
    std::memcpy(pkt, kMagic, 4);
    pkt[4] = type;
    pkt[5] = (uint8_t)sLocalSlot;
    WriteBE16(pkt + 6, 0);
    WriteBE64(pkt + 8, PairKey(slot));
    sendto(sSock, (const char *)pkt, kRelayHdrSize, 0, (const sockaddr *)&dst, sizeof(dst));
}

bool ResolveUdpHost(const char *host, uint16_t port, sockaddr_in *out) {
    addrinfo hints = {};
    hints.ai_family = AF_INET;
    hints.ai_socktype = SOCK_DGRAM;
    addrinfo *res = nullptr;
    if (getaddrinfo(host, nullptr, &hints, &res) != 0 || res == nullptr) {
        return false;
    }
    *out = *reinterpret_cast<const sockaddr_in *>(res->ai_addr);
    out->sin_port = htons(port);
    freeaddrinfo(res);
    return true;
}

// Any address that is this player's: the one their punch answer came from, one of the two the server named, or one their
// punch came from. Data is taken from these only.
bool FromPeer(const sockaddr_in &from, const Peer &peer) {
    for (const auto &heard : peer.heard)
        if (SameEndpoint(from, heard)) return true;
    return SameEndpoint(from, peer.direct) || SameEndpoint(from, peer.pub) || SameEndpoint(from, peer.lan);
}

// Whether a punch with the right secret, from an address the server did not name, can be this player's. Of two players only
// the other one has the token. In a room of more everybody does, so the address must also be one of the player's own: a
// router that gives each destination a new port keeps the address.
bool MayBePeer(const sockaddr_in &from, const Peer &peer) {
    return sPlayerCount == 2 || (peer.known && (from.sin_addr.s_addr == peer.pub.sin_addr.s_addr ||
                                                from.sin_addr.s_addr == peer.lan.sin_addr.s_addr));
}

// Their punch or answer, with the right secret, from an address the server did not name: their data is taken from there
// from now on, and we punch it.
void Hear(int slot, const sockaddr_in &from) {
    Peer &peer = sPeers[slot];
    peer.heard[peer.heardCount++ % 4] = from;
    SendPunch(slot, kPktPunchPing, from);
}

void LogUnnamed(int slot, const sockaddr_in &from) {
    if (!SameEndpoint(from, sPeers[slot].pub) && !SameEndpoint(from, sPeers[slot].lan))
        port_log("SSB64 Sloppi: direct to a port the server did not name slot=%d\n", slot);
}

// We gave the punch up and took the relay, but their data arrives directly: our answer reached them just before. Send
// directly from here on. A router lets their packets in only while we send that way too.
void TakeDirect(int slot, const sockaddr_in &from) {
    Peer &peer = sPeers[slot];
    if (!peer.relay || sForceRelay) return;
    peer.relay = false;
    peer.direct = from;
    port_log("SSB64 Sloppi: direct UDP after all slot=%d\n", slot);
    LogUnnamed(slot, from);
    // What the game shows and reports is what is used: "relayed" only while anybody is still reached through the server.
    for (int i = 0; i < sPlayerCount; ++i)
        if (IsPeer(i) && sPeers[i].relay) return;
    if (sState == SLOPPI_TRANS_CONNECTED_RELAY) sState = SLOPPI_TRANS_CONNECTED_DIRECT;
}

// Keep answering late punch retries even after our own GekkoNet session starts.
void ControlPacket(const uint8_t *buf, int n, const sockaddr_in &from) {
    if (!HasMagic(buf, n) || !IsPeer(buf[5])) return;
    // The server's word about a player carries the token; the player's own packets carry the pair's secret.
    if (ReadBE64(buf + 8) != (buf[4] == kPktPeerInfo ? sToken : PairKey(buf[5]))) return;
    Peer &peer = sPeers[buf[5]];
    if (buf[4] == kPktPeerInfo && n == kPeerInfoSize && SameEndpoint(from, sServerAddr)) {
        if (peer.known) return;
        peer.known = true;
        peer.pub.sin_family = peer.lan.sin_family = AF_INET;
        peer.pub.sin_port = htons(ReadBE16(buf + 6));
        std::memcpy(&peer.pub.sin_addr, buf + 16, 4);
        std::memcpy(&peer.lan.sin_addr, buf + 20, 4);
        peer.lan.sin_port = htons(ReadBE16(buf + 24));
        peer.punchStart = NowMs();
        peer.relay = sForceRelay;
        if (!sForceRelay) {
            SendPunch(buf[5], kPktPunchPing, peer.pub);
            SendPunch(buf[5], kPktPunchPing, peer.lan);
        }
    } else if (n == kRelayHdrSize && !sForceRelay && !peer.relay) {
        if (buf[4] == kPktPunchPing) {
            // Their router may give each destination a port of its own, so their punch can come from one the server never
            // saw. It is answered only if their data will be taken from there too: the answer is what makes them send
            // directly. And we punch back that way, since the port the server named for them is the wrong one for us.
            const bool unnamed = !FromPeer(from, peer);
            if (unnamed && !MayBePeer(from, peer)) return;
            SendPunch(buf[5], kPktPunchPong, from);
            if (unnamed) Hear(buf[5], from);
        } else if (buf[4] == kPktPunchPong && peer.known && !peer.direct.sin_port && !sNoPong) {
            // An answer from an address we have not punched: our router may use another port towards it than any they
            // know, and they would not take our data from it. Punch it first: its answer to that connects.
            if (!FromPeer(from, peer)) {
                if (MayBePeer(from, peer)) Hear(buf[5], from);
                return;
            }
            peer.direct = from;
            port_log("SSB64 Sloppi: direct UDP hole punch CONNECTED slot=%d\n", (int)buf[5]);
            LogUnnamed(buf[5], from);
        }
    }
}

// Sends to one player, the way the connection to them needs it.
void SendTo(int slot, const char *data, int length) {
    if (sSock == SLOPPI_BAD_SOCK || !IsPeer(slot) || !data || length <= 0) return;
    const Peer &peer = sPeers[slot];
    const auto &dst = peer.relay ? sServerAddr : peer.direct;
    if (!sSlotKey && !peer.relay) {
        sendto(sSock, data, length, 0, (const sockaddr *)&dst, sizeof(dst));
        return;
    }
    std::vector<uint8_t> buf(kRelayHdrSize + (size_t)length);
    std::memcpy(buf.data(), kMagic, 4);
    buf[4] = peer.relay ? kPktRelayData : kPktDirectData;
    buf[5] = (uint8_t)sLocalSlot;
    WriteBE16(buf.data() + 6, sSlotKey ? (uint16_t)slot : 0);
    WriteBE64(buf.data() + 8, peer.relay ? sToken : PairKey(slot));
    std::memcpy(buf.data() + kRelayHdrSize, data, (size_t)length);
    sendto(sSock, (const char *)buf.data(), (int)buf.size(), 0, (const sockaddr *)&dst, sizeof(dst));
}

// One datagram from the socket. Above 0: its length. 0: one to step over, and read on: an empty one, or on Windows one too
// long for the buffer or the report that an earlier send reached a closed port. Below 0: none is waiting.
int ReadDatagram(uint8_t *buf, int size, sockaddr_in *from) {
    socklen_t from_len = sizeof(*from);
    const int n = recvfrom(sSock, (char *)buf, size, 0, (sockaddr *)from, &from_len);
    if (n >= 0) return n;
#ifdef _WIN32
    const int error = WSAGetLastError();
    if (error == WSAEMSGSIZE || error == WSAECONNRESET) return 0;
#endif
    return -1;
}

// Reads one datagram; false when there is none. *slot is -1 when it holds nothing from a player, else the payload is theirs.
bool NextData(uint8_t *raw, int size, int *slot, const uint8_t **payload, int *length) {
    sockaddr_in from = {};
    const int n = ReadDatagram(raw, size, &from);
    if (n < 0) return false;
    *slot = -1;
    if (n == 0) return true;
    int who = 1 - sLocalSlot, skip = 0;
    if (HasMagic(raw, n)) {
        if (raw[4] != kPktRelayData && raw[4] != kPktDirectData) {
            ControlPacket(raw, n, from);
            return true;
        }
        who = raw[5];
        if (n <= kRelayHdrSize || !IsPeer(who) || ReadBE64(raw + 8) != (raw[4] == kPktRelayData ? sToken : PairKey(who)))
            return true;
        if (sSlotKey && ReadBE16(raw + 6) != sLocalSlot) return true;
        if (raw[4] == kPktRelayData) {
            if (!SameEndpoint(from, sServerAddr)) return true;
        } else {
            if (!sSlotKey || !FromPeer(from, sPeers[who])) return true;
            TakeDirect(who, from);
        }
        skip = kRelayHdrSize;
    } else if (sSlotKey || !FromPeer(from, sPeers[who])) {
        return true;
    } else {
        TakeDirect(who, from);
    }
    *slot = who;
    *payload = raw + skip;
    *length = n - skip;
    return true;
}

// The check before the match (sloppi_ping.h) puts this before its messages, so the game's packets are told apart.
constexpr uint8_t kCheckMagic[4] = { 'S', 'P', 'N', 'G' };

bool IsCheck(const uint8_t *payload, int length) {
    return length >= 4 && std::memcmp(payload, kCheckMagic, 4) == 0;
}

// Its own thread: a ping read once a frame would be out by up to two frames.
std::mutex sCheckMutex;
std::unique_ptr<sloppi::ping::Check> sCheck;
std::atomic<bool> sCheckStop{false};
struct JoinedThread : std::thread {
    JoinedThread &operator=(std::thread &&other) { // not `using`: libc++ also declares a private one, and refuses it
        std::thread::operator=(std::move(other));
        return *this;
    }
    void Stop() {
        if (!joinable()) return;
        sCheckStop = true;
        join();
    }
    ~JoinedThread() { Stop(); } // the game may quit while a question is open
} sCheckThread;

void SendCheck(const std::vector<sloppi::ping::Packet> &packets) {
    for (const auto &packet : packets) {
        std::vector<char> data(kCheckMagic, kCheckMagic + 4);
        data.insert(data.end(), packet.data.begin(), packet.data.end());
        SendTo(packet.slot, data.data(), (int)data.size());
    }
}

void CheckThread() {
    uint8_t raw[4096];
    std::vector<sloppi::ping::Packet> out;
    while (!sCheckStop) {
        fd_set readable;
        FD_ZERO(&readable);
        FD_SET(sSock, &readable);
        timeval wait = { 0, 5000 };
        select((int)sSock + 1, &readable, nullptr, nullptr, &wait);
        {
            std::lock_guard<std::mutex> lock(sCheckMutex);
            int slot = -1, length = 0;
            const uint8_t *payload = nullptr;
            for (int i = 0; i < 64 && NextData(raw, sizeof(raw), &slot, &payload, &length); ++i) {
                if (slot < 0) continue;
                if (IsCheck(payload, length)) sCheck->Receive(slot, payload + 4, (size_t)(length - 4), NowMs());
                else sCheck->GameData(slot);
            }
            out = sCheck->Tick(NowMs());
        }
        SendCheck(out);
    }
    {
        std::lock_guard<std::mutex> lock(sCheckMutex);
        out = sCheck->Farewell();
    }
    for (int i = 0; i < 3; ++i) SendCheck(out); // the last word, which may be a "no"
}

#ifdef SRD_NETPLAY
void AdapterSendData(GekkoNetAddress *addr, const char *data, int length) {
    if (sSock == SLOPPI_BAD_SOCK || !addr || !addr->data || !data || length <= 0) return;
    for (int i = 0; i < sPlayerCount; ++i) {
        if (!IsPeer(i)) continue;
        const char *name = sloppi_adapter_address(i);
        if (addr->size != std::strlen(name) || std::memcmp(addr->data, name, addr->size)) continue;
        SendTo(i, data, length);
        return;
    }
}

void AdapterFreeData(void *data_ptr) {
    std::free(data_ptr);
}

GekkoNetResult **AdapterReceiveData(int *length) {
    sRecvBatch.clear();
    if (length) *length = 0;
    if (sSock == SLOPPI_BAD_SOCK) return nullptr;

    uint8_t raw[4096];
    for (int iter = 0; iter < 64; ++iter) {
        int slot = -1, payload_len = 0;
        const uint8_t *payload = nullptr;
        if (!NextData(raw, sizeof(raw), &slot, &payload, &payload_len)) break;
        if (slot < 0 || IsCheck(payload, payload_len)) continue; // a late message of the check before the match

        auto *res = (GekkoNetResult *)std::malloc(sizeof(GekkoNetResult));
        auto *copy = (uint8_t *)std::malloc((size_t)payload_len);
        const char *name = sloppi_adapter_address(slot);
        const size_t size = std::strlen(name);
        auto *addr_copy = (char *)std::malloc(size + 1);
        if (!res || !copy || !addr_copy) {
            std::free(res);
            std::free(copy);
            std::free(addr_copy);
            break;
        }
        std::memcpy(copy, payload, (size_t)payload_len);
        std::memcpy(addr_copy, name, size + 1);
        res->addr.data = addr_copy;
        res->addr.size = (unsigned int)size;
        res->data = copy;
        res->data_len = (unsigned int)payload_len;
        sRecvBatch.push_back(res);
    }

    if (length) *length = (int)sRecvBatch.size();
    return sRecvBatch.empty() ? nullptr : sRecvBatch.data();
}

GekkoNetAdapter sAdapter = { AdapterSendData, AdapterReceiveData, AdapterFreeData };
#endif

} // namespace

extern "C" {

const char *sloppi_adapter_address(int slot) {
    if (slot < 0 || slot >= sPlayerCount) return "";
    return sSlotKey ? kAddresses[slot] : "sloppi_peer";
}

int sloppi_adapter_begin(const char *udp_host, uint16_t udp_port, uint64_t session_token, int local_slot) {
    return sloppi_adapter_begin_room(udp_host, udp_port, session_token, local_slot, 2, 0);
}

int sloppi_adapter_begin_room(const char *udp_host, uint16_t udp_port, uint64_t session_token, int local_slot,
                              int player_count, uint64_t slot_key) {
    sloppi_adapter_close();
    if (player_count < 2 || player_count > kMaxPlayers || local_slot < 0 || local_slot >= player_count ||
        (!slot_key && player_count != 2)) return 0;
    if (udp_host == nullptr || *udp_host == '\0' || udp_port == 0 || session_token == 0) return 0;

#ifdef _WIN32
    static bool sWsaInit = false;
    if (!sWsaInit) {
        WSADATA wsa = {};
        if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0) return 0;
        sWsaInit = true;
    }
#endif

    if (!ResolveUdpHost(udp_host, udp_port, &sServerAddr)) {
        port_log("SSB64 Sloppi: failed to resolve UDP host %s:%u\n", udp_host, (unsigned)udp_port);
        sState = SLOPPI_TRANS_FAILED;
        return 0;
    }

    sSock = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    if (sSock == SLOPPI_BAD_SOCK) {
        sState = SLOPPI_TRANS_FAILED;
        return 0;
    }

#ifdef _WIN32
    u_long nb = 1;
    ioctlsocket(sSock, FIONBIO, &nb);
    // Windows turns an ICMP "port unreachable" (a punch sent before the other side listens) into an error on the next
    // read. Switch that off, as the lobby does; ReadDatagram steps over one that comes all the same.
    constexpr DWORD kSioUdpConnreset = 0x9800000C; // _WSAIOW(IOC_VENDOR, 12)
    BOOL report = FALSE;
    DWORD returned = 0;
    WSAIoctl(sSock, kSioUdpConnreset, &report, sizeof(report), nullptr, 0, &returned, nullptr, nullptr);
#else
    fcntl(sSock, F_SETFL, O_NONBLOCK);
#endif

    sockaddr_in bind_addr = {};
    bind_addr.sin_family = AF_INET;
    bind_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    bind_addr.sin_port = 0; /* ephemeral port */
    if (bind(sSock, (const sockaddr *)&bind_addr, sizeof(bind_addr)) != 0) {
        sloppi_adapter_close();
        sState = SLOPPI_TRANS_FAILED;
        return 0;
    }
    sockaddr_in bound = {};
    socklen_t blen = sizeof(bound);
    if (getsockname(sSock, (sockaddr *)&bound, &blen) == 0) {
        sLocalPort = ntohs(bound.sin_port);
    }

    sLocalSlot = local_slot;
    sToken = session_token;
    sLocalLanIpNet = DetectLocalLanIp();
    sPlayerCount = player_count;
    sSlotKey = slot_key;
    for (auto &peer : sPeers) peer = Peer{};
    const char *force_env = std::getenv("SSB64_SLOPPI_FORCE_RELAY");
    sForceRelay = (force_env != nullptr && force_env[0] == '1');
    const char *deaf_env = std::getenv("SSB64_SLOPPI_TEST_NO_PONG");
    sNoPong = (deaf_env != nullptr && deaf_env[0] == '1');
    sStartMs = NowMs();
    sLastSendMs = 0;
    sState = SLOPPI_TRANS_RENDEZVOUS;

    SendHello();
    port_log("SSB64 Sloppi: UDP rendezvous started -> %s:%u (local_port=%u slot=%d force_relay=%d)\n",
             udp_host, (unsigned)udp_port, (unsigned)sLocalPort, local_slot, sForceRelay ? 1 : 0);
    return 1;
}

void sloppi_adapter_poll(void) {
    if (sSock == SLOPPI_BAD_SOCK) return;
    if (sState != SLOPPI_TRANS_RENDEZVOUS && sState != SLOPPI_TRANS_PUNCHING) return;

    uint8_t buf[4096];
    for (int i = 0; i < 64; ++i) {
        sockaddr_in from = {};
        const int n = ReadDatagram(buf, sizeof(buf), &from);
        if (n < 0) break;
        if (n > 0) ControlPacket(buf, n, from);
    }

    const uint64_t now = NowMs();
    bool missing = false, punching = false, relayed = false;
    const bool retry = now - sLastSendMs >= 100;
    for (int i = 0; i < sPlayerCount; ++i) {
        if (!IsPeer(i)) continue;
        Peer &peer = sPeers[i];
        if (!peer.known) {
            missing = true;
            continue;
        }
        if (peer.direct.sin_port) continue;
        if (peer.relay || now - peer.punchStart >= 2000) {
            if (!peer.relay) port_log("SSB64 Sloppi: UDP relay fallback slot=%d\n", i);
            peer.relay = relayed = true;
        } else {
            punching = true;
            if (retry) {
                SendPunch(i, kPktPunchPing, peer.pub);
                SendPunch(i, kPktPunchPing, peer.lan);
                for (const auto &heard : peer.heard) SendPunch(i, kPktPunchPing, heard);
            }
        }
    }
    if (retry) {
        if (missing) SendHello();
        sLastSendMs = now;
    }
    if (missing && now - sStartMs >= 12000) {
        sState = SLOPPI_TRANS_FAILED;
        port_log("SSB64 Sloppi: UDP rendezvous timed out (12s)\n");
    } else if (missing || punching) {
        sState = missing ? SLOPPI_TRANS_RENDEZVOUS : SLOPPI_TRANS_PUNCHING;
    } else {
        sState = relayed ? SLOPPI_TRANS_CONNECTED_RELAY : SLOPPI_TRANS_CONNECTED_DIRECT;
    }
}

void sloppi_adapter_peer_keys(const uint64_t *keys, int count) {
    for (int i = 0; i < kMaxPlayers; ++i) sPeerKeys[i] = keys && i < count ? keys[i] : 0;
}

int sloppi_adapter_state(void) { return sState; }

int sloppi_adapter_is_ready(void) {
    return (sState == SLOPPI_TRANS_CONNECTED_DIRECT || sState == SLOPPI_TRANS_CONNECTED_RELAY) ? 1 : 0;
}

int sloppi_adapter_is_relayed(void) {
    return (sState == SLOPPI_TRANS_CONNECTED_RELAY) ? 1 : 0;
}

void sloppi_adapter_check_start(int ask) {
    sloppi_adapter_check_stop();
    if (sSock == SLOPPI_BAD_SOCK || !sloppi_adapter_is_ready()) return;
    sCheck = std::make_unique<sloppi::ping::Check>(sLocalSlot, sPlayerCount, ask != 0, NowMs());
    sCheckStop = false;
    sCheckThread = std::thread(CheckThread);
}

int sloppi_adapter_check(int *state, int *ms, int *seconds_left) {
    std::lock_guard<std::mutex> lock(sCheckMutex);
    if (!sCheck) return 0;
    if (state) *state = (int)sCheck->state();
    if (ms) *ms = sCheck->ms();
    if (seconds_left) *seconds_left = sCheck->seconds_left(NowMs());
    return 1;
}

void sloppi_adapter_check_answer(int yes) {
    std::lock_guard<std::mutex> lock(sCheckMutex);
    if (sCheck) sCheck->Answer(yes != 0);
}

void sloppi_adapter_check_stop(void) {
    sCheckThread.Stop();
    std::lock_guard<std::mutex> lock(sCheckMutex);
    sCheck.reset();
}

void sloppi_adapter_close(void) {
    sloppi_adapter_check_stop();
    if (sSock != SLOPPI_BAD_SOCK) {
        sloppi_close_sock(sSock);
        sSock = SLOPPI_BAD_SOCK;
    }
    sState = SLOPPI_TRANS_IDLE;
    sSlotKey = 0;
    sToken = 0;
    sloppi_adapter_peer_keys(nullptr, 0);
}

#ifdef SRD_NETPLAY
GekkoNetAdapter *sloppi_adapter_get(void) { return &sAdapter; }
#endif

} // extern "C"
