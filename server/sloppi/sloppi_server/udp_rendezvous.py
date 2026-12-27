"""UDP rendezvous (STUN-style hole punching) + automatic low-latency relay fallback.

Packet wire format (big-endian, all packets start with 4-byte magic b'SLPR'):
  - HELLO (client -> server):
      4B magic 'SLPR' | 1B type=0x01 | 1B slot | 2B lan_port | 8B session_token | 4B lan_ipv4
      Total: 20 bytes, plus 8B private slot key for rooms only.
  - PEER_INFO (server -> client, sent as soon as both peers checked in):
      4B magic 'SLPR' | 1B type=0x02 | 1B peer_slot | 2B pub_port | 8B session_token | 4B pub_ipv4 | 4B lan_ipv4 | 2B lan_port
      Total: 26 bytes. lan_ipv4 and lan_port are zero unless both players have the same public address.
  - RELAY_DATA (client -> server -> peer, when symmetric NAT blocks direct punch):
      4B magic 'SLPR' | 1B type=0x05 | 1B sender_slot | 2B destination (legacy: 0) | 8B session_token | <payload>
      Header: 16 bytes
"""
from __future__ import annotations

import asyncio
import socket
import logging
import os
import struct
import sys
import time
from dataclasses import dataclass, field

MAGIC = b"SLPR"

# SLOPPI_UDP_DEBUG=1 logs each control datagram and why it was dropped (tokens are not logged).
_DEBUG = os.getenv("SLOPPI_UDP_DEBUG") == "1"
_log = logging.getLogger("sloppi.udp")
PKT_HELLO = 0x01
PKT_PEER_INFO = 0x02
PKT_RELAY_DATA = 0x05

HELLO_STRUCT = struct.Struct("!4sBBHQ4s")
ROOM_KEY = struct.Struct("!Q")
PEER_INFO_STRUCT = struct.Struct("!4sBBHQ4s4sH")
RELAY_HDR_STRUCT = struct.Struct("!4sBBHQ")


@dataclass
class PeerEndpoint:
    pub_addr: tuple[str, int]
    lan_ip: str
    lan_port: int
    last_seen: float = field(default_factory=time.monotonic)


@dataclass
class RelaySession:
    token: int
    keys: tuple[int, ...] = ()
    created_at: float = field(default_factory=time.monotonic)
    peers: dict[int, PeerEndpoint] = field(default_factory=dict)


def open_udp_socket(host: str, port: int) -> socket.socket:
    """Bind the rendezvous socket.

    On Windows a UDP socket reports an earlier ICMP "port unreachable" (a peer that already quit) as a reset on a later
    read, and Python 3.12's Windows event loop stops reading the socket for good after such an error. The server then
    ignores every later HELLO. Turn the report off, as the game client does.
    """
    sock = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
    if sys.platform == "win32":
        import ctypes

        sio_udp_connreset = 0x9800000C
        off, returned = ctypes.c_uint32(0), ctypes.c_uint32(0)
        ctypes.windll.ws2_32.WSAIoctl(ctypes.c_size_t(sock.fileno()), sio_udp_connreset, ctypes.byref(off), 4,
                                      None, 0, ctypes.byref(returned), None, None)
    sock.bind((host, port))
    return sock


class SloppiUDPProtocol(asyncio.DatagramProtocol):
    def __init__(self) -> None:
        self.transport: asyncio.DatagramTransport | None = None
        self.sessions: dict[int, RelaySession] = {}

    def register_session(self, token: int, keys: tuple[int, ...] = ()) -> None:
        self.sessions[token] = RelaySession(token=token, keys=keys)
        self._prune_expired()

    def unregister_session(self, token: int) -> None:
        self.sessions.pop(token, None)

    def _prune_expired(self) -> None:
        cutoff = time.monotonic() - 3600.0
        # Rematches keep one relay for the whole sitting, so age counts from the last packet, not the start.
        stale = [tok for tok, s in self.sessions.items()
                 if max([s.created_at, *(p.last_seen for p in s.peers.values())]) < cutoff]
        for tok in stale:
            del self.sessions[tok]

    def connection_made(self, transport: asyncio.BaseTransport) -> None:
        self.transport = transport  # type: ignore[assignment]

    def error_received(self, exc: Exception) -> None:
        _log.warning("udp socket error: %r", exc)

    def datagram_received(self, data: bytes, addr: tuple[str, int]) -> None:
        if self.transport is None or len(data) < 16 or data[:4] != MAGIC:
            return
        pkt_type = data[4]

        if pkt_type == PKT_HELLO and len(data) >= HELLO_STRUCT.size:
            _, _, slot, lan_port, token, lan_ip_bytes = HELLO_STRUCT.unpack_from(data, 0)
            sess = self.sessions.get(token)
            if _DEBUG:
                _log.warning("udp hello from %s:%s slot=%d len=%d session=%s known_sessions=%d", addr[0], addr[1],
                             slot, len(data), "found" if sess else "MISSING", len(self.sessions))
            if sess is None or slot >= (len(sess.keys) or 2):
                return
            if sess.keys:
                if len(data) != HELLO_STRUCT.size + ROOM_KEY.size:
                    return
                if ROOM_KEY.unpack_from(data, HELLO_STRUCT.size)[0] != sess.keys[slot]:
                    return
                if any(i != slot and p.pub_addr == addr for i, p in sess.peers.items()):
                    return
            lan_ip = socket.inet_ntoa(lan_ip_bytes)
            sess.peers[slot] = PeerEndpoint(pub_addr=addr, lan_ip=lan_ip, lan_port=lan_port)

            for other_slot in sess.peers:
                if other_slot == slot:
                    continue
                # Notify both peers immediately so they punch simultaneously.
                self._send_peer_info(token, slot, sess.peers[slot], other_slot, sess.peers[other_slot])
                self._send_peer_info(token, other_slot, sess.peers[other_slot], slot, sess.peers[slot])

        elif pkt_type == PKT_RELAY_DATA and len(data) > RELAY_HDR_STRUCT.size:
            _, _, slot, target, token = RELAY_HDR_STRUCT.unpack_from(data, 0)
            sess = self.sessions.get(token)
            if sess is None or slot not in sess.peers or sess.peers[slot].pub_addr != addr:
                return
            sess.peers[slot].last_seen = time.monotonic()
            if not sess.keys:
                target = 1 - slot
            if target == slot:
                return
            other = sess.peers.get(target)
            if other is not None:
                self.transport.sendto(data, other.pub_addr)

    def _send_peer_info(
        self, token: int, dst_slot: int, dst: PeerEndpoint, peer_slot: int, peer: PeerEndpoint
    ) -> None:
        if self.transport is None:
            return
        # The home network address is private, and only the player's own claim. It can help only a player behind the same
        # public address, so nobody else is told it. Every game since beta5 reads port 0 as "no address".
        home = peer.pub_addr[0] == dst.pub_addr[0]
        pkt = PEER_INFO_STRUCT.pack(
            MAGIC,
            PKT_PEER_INFO,
            peer_slot,
            peer.pub_addr[1],
            token,
            socket.inet_aton(peer.pub_addr[0]),
            socket.inet_aton(peer.lan_ip) if home else bytes(4),
            peer.lan_port if home else 0,
        )
        self.transport.sendto(pkt, dst.pub_addr)
