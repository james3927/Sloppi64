// Independent implementation from raphnet protocol documentation.
#include "raphnet_raw.h"

#include <algorithm>
#include <chrono>
#include <condition_variable>
#include <cstdio>
#include <mutex>
#include <thread>
#include <utility>

#ifdef RAPHNET_WITH_SDL_HID
#include <SDL_hidapi.h>
#include <cctype>
#include <cstdio>
#ifdef _WIN32
/* SDL's hidapi hides vendor-page (FF00) interfaces, which is where raphnet adapters take raw commands, so on Windows
 * the adapter is found and driven with the system HID API instead. */
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <setupapi.h>
#include <hidsdi.h>
#pragma comment(lib, "setupapi.lib")
#pragma comment(lib, "hid.lib")
#endif
#include <SDL_stdinc.h>
#endif

namespace raphnet {

const Product *lookup(uint16_t pid) {
    static constexpr Product products[] = {
        {0x0017, 0, 1, false}, {0x001D, 0, 1, false}, {0x0020, 0, 1, false},
        {0x0021, 0, 1, false}, {0x0022, 0, 2, false}, {0x0030, 0, 2, false},
        {0x0031, 0, 2, false}, {0x0032, 0, 1, true},  {0x0033, 0, 1, true},
        {0x0034, 0, 1, true},  {0x0038, 0, 1, true},  {0x0039, 0, 1, true},
        {0x003A, 0, 1, true},  {0x0060, 0, 1, true},  {0x0061, 0, 1, true},
        {0x0067, 0, 1, true},  {0x0035, 0, 2, true},  {0x0036, 0, 2, true},
        {0x0037, 0, 2, true},  {0x003B, 2, 2, true},  {0x003C, 2, 2, true},
        {0x003D, 2, 2, true},  {0x0063, 2, 2, true},  {0x0064, 2, 2, true},
    };
    for (const auto &p : products)
        if (p.pid == pid)
            return &p;
    return nullptr;
}

static Pad decode(const uint8_t *data) {
    return {true, static_cast<uint16_t>((data[0] << 8) | (data[1] & 0x3F)),
            static_cast<int8_t>(data[2]), static_cast<int8_t>(data[3])};
}

// Each status op needs 4 bytes on the way out and 5 on the way back.
constexpr size_t max_ops = (BlockRequest{}.size() - 1) / 5;

bool build_block(BlockRequest &out, const uint8_t *channels, size_t count) {
    if (!channels || !count || count > max_ops)
        return false;
    out.fill(0xFF);
    out[0] = 0x81;
    for (size_t i = 0; i < count; ++i) {
        if (channels[i] == 0xFF)
            return false;
        const size_t pos = 1 + 4 * i;
        out[pos] = channels[i];
        out[pos + 1] = 1;
        out[pos + 2] = 4;
        out[pos + 3] = 0x01;
    }
    return true;
}

bool parse_block(const uint8_t *reply, size_t size, Pad *pads, size_t count) {
    if (!pads || !count || count > max_ops)
        return false;
    std::fill_n(pads, count, Pad{});
    // The last failed op may end at its count byte. Earlier slots are fixed width.
    const size_t last = 1 + 5 * (count - 1);
    if (!reply || size <= last || reply[0] != 0x81 || (reply[last] == 4 && size < last + 5))
        return false;
    for (size_t i = 0; i < count; ++i) {
        const size_t pos = 1 + 5 * i;
        // Exact count also rejects timeout and partial flags. Slots stay four bytes wide.
        if (reply[pos] == 4)
            pads[i] = decode(reply + pos + 1);
    }
    return true;
}

RawRequest build_raw(uint8_t channel) {
    return {0x80, channel, 1, 0x01};
}

bool parse_raw(const uint8_t *reply, size_t size, Pad &pad) {
    pad = {};
    if (!reply || size < 3 || reply[0] != 0x80)
        return false;
    if (reply[2] == 4) {
        if (size < 7)
            return false;
        pad = decode(reply + 3);
    }
    return true;
}

bool Snapshot::mapped(int port) const {
    const auto i = static_cast<size_t>(port);
    return enabled && i < ports.size() && ports[i].adapter >= 0;
}

Pad Snapshot::pad(int port) const {
    if (!mapped(port))
        return {};
    const auto m = ports[static_cast<size_t>(port)];
    const auto index = static_cast<size_t>(m.adapter);
    if (index >= adapters.size())
        return {};
    const auto &a = adapters[index];
    if (!a.answering || m.channel < 0 || m.channel >= a.product.channels)
        return {};
    return a.pads[static_cast<size_t>(m.channel)];
}

namespace {

using Clock = std::chrono::steady_clock;
using Micros = std::chrono::microseconds;
using Report = std::array<uint8_t, 64>;

#if defined(RAPHNET_WITH_SDL_HID) && defined(_WIN32)
// Win32 HID needs the exact feature-report length (64 for every raphnet product); pad and trim around it.
struct WinTransport final : RaphnetTransport {
    HANDLE handle;
    size_t length;
    WinTransport(HANDLE h, size_t len) : handle(h), length(len) {}
    ~WinTransport() override { CloseHandle(handle); }
    int send_feature(const uint8_t *data, size_t size) override {
        std::array<uint8_t, 256> buf{};
        if (size > length || length > buf.size())
            return -1;
        std::copy_n(data, size, buf.data());
        return HidD_SetFeature(handle, buf.data(), static_cast<ULONG>(length)) ? static_cast<int>(size) : -1;
    }
    int get_feature(uint8_t *data, size_t size) override {
        std::array<uint8_t, 256> buf{};
        if (length > buf.size())
            return -1;
        buf[0] = data[0];
        if (!HidD_GetFeature(handle, buf.data(), static_cast<ULONG>(length)))
            return -1;
        const size_t n = size < length ? size : length;
        std::copy_n(buf.data(), n, data);
        return static_cast<int>(n);
    }
};
#endif

#ifdef RAPHNET_WITH_SDL_HID
struct SdlTransport final : RaphnetTransport {
    SDL_hid_device *handle;
    explicit SdlTransport(SDL_hid_device *h) : handle(h) {}
    ~SdlTransport() override { SDL_hid_close(handle); }
    int send_feature(const uint8_t *data, size_t size) override {
        return SDL_hid_send_feature_report(handle, data, size);
    }
    int get_feature(uint8_t *data, size_t size) override {
        return SDL_hid_get_feature_report(handle, data, size);
    }
};
#endif

struct Device {
    Product product;
    std::string name;
#ifdef RAPHNET_WITH_SDL_HID
    std::string path;
#else
    std::shared_ptr<RaphnetTransport> fake;
#endif
    std::shared_ptr<RaphnetTransport> io{};
    std::array<uint8_t, 2> channels{};
    size_t used = 0;

    // Return the reply payload length. Both HID calls include a leading ID of zero.
    size_t exchange(const uint8_t *payload, size_t length, Report &reply) {
        const size_t size = 1 + (product.block_io ? BlockRequest{}.size() : RawRequest{}.size());
        if (!length || length >= size || payload[0] == 0xFF)
            return 0;
        Report request{};
        std::copy_n(payload, length, request.data() + 1);
        if (io->send_feature(request.data(), size) != static_cast<int>(size))
            return 0;
        for (int retry = 0; ; ++retry) {
            reply[0] = 0;
            int n = io->get_feature(reply.data(), size);
            if (n != 0) {
                if (n < 2 || n > static_cast<int>(size) || reply[0] != 0 || reply[1] != payload[0])
                    return 0;
                return static_cast<size_t>(n - 1);
            }
            if (retry == 50)
                return 0;
            std::this_thread::sleep_for(Micros(200));
        }
    }

    bool suspend(bool on) {
        const uint8_t cmd[] = {0x03, static_cast<uint8_t>(on)};
        Report reply{};
        return exchange(cmd, sizeof(cmd), reply) != 0;
    }

    void close() {
        if (io) {
            suspend(false);
            io.reset();
        }
    }

    bool open(std::string &version) {
#ifdef RAPHNET_WITH_SDL_HID
#ifdef _WIN32
        HANDLE handle = CreateFileA(path.c_str(), GENERIC_READ | GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE,
                                    nullptr, OPEN_EXISTING, 0, nullptr);
        if (handle != INVALID_HANDLE_VALUE)
            io = std::make_shared<WinTransport>(handle, 64);
#else
        if (auto *handle = SDL_hid_open_path(path.c_str(), 0))
            io = std::make_shared<SdlTransport>(handle);
#endif
#else
        io = fake;
#endif
        if (!io || !suspend(true))
            return false;
        const uint8_t cmd = 0x04;
        Report reply{};
        const size_t n = exchange(&cmd, 1, reply);
        if (!n)
            return false;
        version.clear();
        for (size_t i = 2; i <= n && reply[i] >= 32 && reply[i] <= 126; ++i)
            version += static_cast<char>(reply[i]);
        return true;
    }
};

#if defined(RAPHNET_WITH_SDL_HID) && defined(_WIN32)
// Present HID interfaces whose path names VID 289B, the product's raw interface (mi_NN) and a 64-byte feature report.
std::vector<Device> enumerate() {
    std::vector<Device> devices;
    GUID guid;
    HidD_GetHidGuid(&guid);
    HDEVINFO set = SetupDiGetClassDevsA(&guid, nullptr, nullptr, DIGCF_PRESENT | DIGCF_DEVICEINTERFACE);
    if (set == INVALID_HANDLE_VALUE)
        return devices;
    SP_DEVICE_INTERFACE_DATA ifd{};
    ifd.cbSize = sizeof(ifd);
    for (DWORD i = 0; SetupDiEnumDeviceInterfaces(set, nullptr, &guid, i, &ifd); ++i) {
        DWORD need = 0;
        SetupDiGetDeviceInterfaceDetailA(set, &ifd, nullptr, 0, &need, nullptr);
        if (need == 0)
            continue;
        std::vector<uint8_t> storage(need + sizeof(SP_DEVICE_INTERFACE_DETAIL_DATA_A));
        auto *detail = reinterpret_cast<SP_DEVICE_INTERFACE_DETAIL_DATA_A *>(storage.data());
        detail->cbSize = sizeof(SP_DEVICE_INTERFACE_DETAIL_DATA_A);
        if (!SetupDiGetDeviceInterfaceDetailA(set, &ifd, detail, need, nullptr, nullptr))
            continue;
        std::string path = detail->DevicePath;
        std::string lower = path;
        for (auto &c : lower)
            c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
        unsigned pid = 0, mi = 0;
        const auto v = lower.find("vid_289b&pid_");
        if (v == std::string::npos || std::sscanf(lower.c_str() + v + 13, "%4x", &pid) != 1)
            continue;
        const auto m = lower.find("&mi_", v);
        if (m == std::string::npos || std::sscanf(lower.c_str() + m + 4, "%2x", &mi) != 1)
            continue;
        const auto *p = lookup(static_cast<uint16_t>(pid));
        if (!p || p->interface_number != static_cast<int>(mi))
            continue;
        HANDLE h = CreateFileA(path.c_str(), 0, FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr, OPEN_EXISTING, 0, nullptr);
        if (h == INVALID_HANDLE_VALUE)
            continue;
        std::string name = "raphnet";
        wchar_t product[128] = {};
        if (HidD_GetProductString(h, product, sizeof(product))) {
            char utf8[256] = {};
            if (WideCharToMultiByte(CP_UTF8, 0, product, -1, utf8, sizeof(utf8), nullptr, nullptr) > 1)
                name = utf8;
        }
        CloseHandle(h);
        devices.push_back({*p, name, path});
    }
    SetupDiDestroyDeviceInfoList(set);
    return devices;
}
#elif defined(RAPHNET_WITH_SDL_HID)
std::vector<Device> enumerate() {
    std::vector<Device> devices;
    auto *list = SDL_hid_enumerate(vendor, 0);
    for (auto *it = list; it; it = it->next) {
        const auto *p = lookup(it->product_id);
        if (it->vendor_id != vendor || !p || p->interface_number != it->interface_number || !it->path)
            continue;
        char *name = it->product_string ? SDL_iconv_wchar_utf8(it->product_string) : nullptr;
        devices.push_back({*p, name && *name ? name : "raphnet", it->path});
        SDL_free(name);
    }
    SDL_hid_free_enumeration(list);
    return devices;
}
#endif

int clamp_period(int micros) {
    return std::clamp(micros, 250, 4000);
}

std::string key(size_t port) {
    return "Raphnet.Port" + std::to_string(port + 1);
}

void read_mappings(Snapshot &s) {
    size_t port = 0;
    for (size_t i = 0; i < s.adapters.size(); ++i) {
        for (int c = 0; c < s.adapters[i].product.channels && port < s.ports.size(); ++c)
            s.ports[port++] = {static_cast<int>(i), c};
    }
    for (size_t i = 0; i < s.ports.size(); ++i) {
        auto &m = s.ports[i];
        m.adapter = raphnet_cfg_get_int((key(i) + ".Adapter").c_str(), m.adapter);
        m.channel = raphnet_cfg_get_int((key(i) + ".Channel").c_str(), m.channel);
        if (m.adapter < 0 || m.channel < 0 || m.channel > 1)
            m = {};
    }
}

// The worker exclusively owns the handles until joined. Readers take only the
// state lock, which is never held over a USB call, a thread join or a CVar call.
struct Manager {
    std::mutex mutex;
    Snapshot state;
    std::vector<Device> devices;
    std::thread worker;
    std::condition_variable wake;
    bool stopping = false;
#ifdef RAPHNET_WITH_SDL_HID
    bool hid_ready = false;
#else
    bool synchronous = true;
#endif
    Clock::time_point rate_start;
    int polls = 0;

    ~Manager() { shutdown(); }

    void stop() {
        if (worker.joinable()) {
            {
                std::lock_guard<std::mutex> lock(mutex);
                stopping = true;
            }
            wake.notify_one();
            worker.join();
            stopping = false;
        }
    }

    void release() {
        stop();
        for (auto &d : devices)
            d.close();
        devices.clear();
    }

    void shutdown() {
        release();
#ifdef RAPHNET_WITH_SDL_HID
        if (hid_ready)
            SDL_hid_exit();
        hid_ready = false;
#endif
        std::lock_guard<std::mutex> lock(mutex);
        state = {};
    }

    void scan() {
        release();
#ifdef RAPHNET_WITH_SDL_HID
        if (!hid_ready)
            hid_ready = SDL_hid_init() == 0;
        if (hid_ready)
            devices = enumerate();
#endif
        configure_scan();
    }

    void configure_scan() {
        Snapshot next;
        const int mode = raphnet_cfg_get_int("Raphnet.Enabled", kModeAuto);
        next.auto_mode = mode < 0;
        next.enabled = next.auto_mode ? !devices.empty() : mode != 0;
        next.poll_micros = clamp_period(raphnet_cfg_get_int("Raphnet.PollMicros", 1000));
        for (const auto &d : devices)
            next.adapters.push_back({d.product, d.name, {}});
        read_mappings(next);
        const bool enabled = next.enabled, automatic = next.auto_mode;
        const size_t found = devices.size();
        configure(std::move(next), true);
        char line[160];
        std::snprintf(line, sizeof line, "SSB64 raphnet: %s, %zu adapter(s) found: %s input\n",
                      automatic ? "auto" : (enabled ? "on" : "off"), found, enabled ? "raw" : "SDL");
        raphnet_log(line);
    }

    // Called with the worker stopped. Probe each adapter on scan, then retain
    // only the handles needed by enabled ports. Duplicate mappings cost one op.
    void configure(Snapshot next, bool scanning) {
        bool active = false;
        for (size_t i = 0; i < devices.size(); ++i) {
            auto &d = devices[i];
            auto &a = next.adapters[i];
            d.used = 0;
            if (next.enabled) {
                for (int c = 0; c < d.product.channels; ++c) {
                    auto uses_channel = [i, c](Mapping m) {
                        return m.adapter == static_cast<int>(i) && m.channel == c;
                    };
                    if (std::any_of(next.ports.begin(), next.ports.end(), uses_channel))
                        d.channels[d.used++] = static_cast<uint8_t>(c);
                }
            }
            if (!d.io && (scanning || (d.used && a.answering))) {
                a.answering = d.open(a.version);
                if (!a.answering)
                    ++next.errors;
            }
            if (!a.answering || !d.used)
                d.close();
            a.pads = {};
            active = active || d.io;
        }
        next.polls_per_sec = 0;
        next.round_trip_micros = 0;
        {
            std::lock_guard<std::mutex> lock(mutex);
            state = std::move(next);
        }
        rate_start = Clock::now();
        polls = 0;
#ifndef RAPHNET_WITH_SDL_HID
        if (synchronous)
            return;
#endif
        if (active)
            worker = std::thread(&Manager::run, this);
    }

    bool poll_once() {
        bool active = false;
        for (size_t i = 0; i < devices.size(); ++i) {
            auto &d = devices[i];
            if (!d.io)
                continue;
            std::array<Pad, 2> pads{};
            Report reply{};
            bool ok = true;
            int elapsed = 0;
            auto transact = [&](const auto &request) {
                auto start = Clock::now();
                size_t n = d.exchange(request.data(), request.size(), reply);
                elapsed = static_cast<int>(std::chrono::duration_cast<Micros>(Clock::now() - start).count());
                ++polls;
                return n;
            };
            if (d.product.block_io) {
                BlockRequest request;
                build_block(request, d.channels.data(), d.used);
                size_t n = transact(request);
                ok = parse_block(reply.data() + 1, n, pads.data(), d.used);
            } else {
                for (size_t j = 0; ok && j < d.used; ++j) {
                    size_t n = transact(build_raw(d.channels[j]));
                    ok = parse_raw(reply.data() + 1, n, pads[j]);
                }
            }
            {
                std::lock_guard<std::mutex> lock(mutex);
                auto &a = state.adapters[i];
                state.round_trip_micros = elapsed;
                a.answering = ok;
                if (ok) {
                    for (size_t j = 0; j < d.used; ++j) {
                        a.pads[d.channels[j]] = pads[j];
                        if (!pads[j].ok)
                            ++state.errors;
                    }
                } else {
                    a.pads = {};
                    ++state.errors;
                }
            }
            if (!ok)
                d.close();
            active |= ok;
        }
        auto now = Clock::now();
        std::chrono::duration<double> span = now - rate_start;
        if (!active || span.count() >= 1) {
            std::lock_guard<std::mutex> lock(mutex);
            state.polls_per_sec = active ? static_cast<int>(polls / span.count() + 0.5) : 0;
            polls = 0;
            rate_start = now;
        }
        return active;
    }

    void run() {
        for (;;) {
            auto start = Clock::now();
            if (!poll_once())
                return;
            std::unique_lock<std::mutex> lock(mutex);
            if (wake.wait_until(lock, start + Micros(state.poll_micros), [this] { return stopping; }))
                return;
        }
    }
};

Manager &manager() {
    static Manager instance;
    return instance;
}

} // namespace

Snapshot snapshot() {
    auto &m = manager();
    std::lock_guard<std::mutex> lock(m.mutex);
    return m.state;
}

void rescan() {
    manager().scan();
}

void set_mode(int mode) {
    mode = mode < 0 ? kModeAuto : (mode != 0 ? kModeOn : kModeOff);
    auto &m = manager();
    m.stop();
    auto next = snapshot();
    next.auto_mode = mode == kModeAuto;
    next.enabled = next.auto_mode ? !m.devices.empty() : mode == kModeOn;
    m.configure(std::move(next), false);
    raphnet_cfg_set_int("Raphnet.Enabled", mode);
    raphnet_cfg_save();
}

void set_enabled(bool enabled) {
    set_mode(enabled ? kModeOn : kModeOff);
}

int mode() {
    const auto s = snapshot();
    return s.auto_mode ? kModeAuto : (s.enabled ? kModeOn : kModeOff);
}

void set_mapping(int port, Mapping mapping) {
    if (port < 0 || port >= 4)
        return;
    auto &m = manager();
    m.stop();
    auto next = snapshot();
    auto index = static_cast<size_t>(port);
    next.ports[index] = mapping;
    m.configure(std::move(next), false);
    raphnet_cfg_set_int((key(index) + ".Adapter").c_str(), mapping.adapter);
    raphnet_cfg_set_int((key(index) + ".Channel").c_str(), mapping.channel);
    raphnet_cfg_save();
}

void set_poll_micros(int micros) {
    micros = clamp_period(micros);
    auto &m = manager();
    {
        std::lock_guard<std::mutex> lock(m.mutex);
        m.state.poll_micros = micros;
    }
    raphnet_cfg_set_int("Raphnet.PollMicros", micros);
    raphnet_cfg_save();
}

#ifndef RAPHNET_WITH_SDL_HID
void scan_for_test(const std::vector<TestAdapter> &adapters, bool threaded) {
    auto &m = manager();
    m.release();
    m.synchronous = !threaded;
    for (const auto &a : adapters) {
        if (const auto *p = lookup(a.pid))
            m.devices.push_back({*p, "Test adapter", a.transport});
    }
    m.configure_scan();
}

void poll_once_for_test() {
    auto &m = manager();
    if (m.synchronous)
        m.poll_once();
}
#endif

} // namespace raphnet

extern "C" void port_raphnet_init(void) {
    raphnet::rescan();
}

extern "C" void port_raphnet_shutdown(void) {
    raphnet::manager().shutdown();
}

extern "C" int port_raphnet_override(int port, unsigned short *button,
                                     signed char *stick_x, signed char *stick_y) {
    auto &m = raphnet::manager();
    std::lock_guard<std::mutex> lock(m.mutex);
    if (!m.state.mapped(port))
        return 0;
    const auto pad = m.state.pad(port);
    if (m.state.auto_mode && !pad.ok)
        return 0; // Auto: no answer from this adapter channel, so the port's SDL pad plays
    *button = pad.button;
    *stick_x = pad.stick_x;
    *stick_y = pad.stick_y;
    return 1;
}

extern "C" int port_raphnet_port_connected(int port) {
    auto &m = raphnet::manager();
    std::lock_guard<std::mutex> lock(m.mutex);
    return m.state.pad(port).ok;
}
