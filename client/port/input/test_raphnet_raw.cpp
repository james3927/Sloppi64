// Independent implementation from raphnet protocol documentation.
#include "raphnet_raw.h"

#include <algorithm>
#include <cassert>
#include <chrono>
#include <cstdio>
#include <map>
#include <thread>

using namespace raphnet;

static std::map<std::string, int> config;
static int saves;

extern "C" int raphnet_cfg_get_int(const char *key, int def) {
    auto it = config.find(key);
    return it == config.end() ? def : it->second;
}
extern "C" void raphnet_cfg_set_int(const char *key, int v) {
    config[key] = v;
}
extern "C" void raphnet_cfg_save(void) { ++saves; }
static std::string last_log;
extern "C" void raphnet_log(const char *line) { last_log = line; }

using Bytes = std::vector<uint8_t>;

static void test_protocol() {
    const uint8_t channels[] = {1, 0};
    BlockRequest request{};
    assert(build_block(request, channels, 1));
    assert(Bytes(request.begin(), request.begin() + 5) == Bytes({0x81, 1, 1, 4, 1}));
    assert(std::all_of(request.begin() + 5, request.end(), [](uint8_t b) { return b == 0xFF; }));
    assert(build_block(request, channels, 2));
    assert(Bytes(request.begin(), request.begin() + 9) == Bytes({0x81, 1, 1, 4, 1, 0, 1, 4, 1}));
    assert(std::all_of(request.begin() + 9, request.end(), [](uint8_t b) { return b == 0xFF; }));
    const uint8_t end = 0xFF;
    assert(!build_block(request, &end, 1));
    assert(!build_block(request, channels, 0));
    assert(!build_block(request, channels, 13));

    uint8_t block[] = {0x81, 4, 0xF9, 0xF4, 0x80, 0x7F, 4, 0x42, 0x82, 0xFE, 0xA0};
    Pad pads[2];
    assert(parse_block(block, sizeof(block), pads, 2));
    assert(pads[0].ok && pads[0].button == 0xF934 && pads[0].stick_x == -128 && pads[0].stick_y == 127);
    const uint8_t failures[] = {0x80, 0x84, 0x40, 0x42, 0x44, 3, 0};
    for (uint8_t failed : failures) {
        block[1] = failed;
        assert(parse_block(block, sizeof(block), pads, 2));
        assert(!pads[0].ok && pads[0].button == 0 && pads[0].stick_x == 0);
        assert(pads[1].ok && pads[1].button == 0x4202 && pads[1].stick_x == -2 && pads[1].stick_y == -96);
    }
    assert(!parse_block(block, sizeof(block) - 1, pads, 2) && !pads[1].ok);
    block[1] = 4;
    block[6] = 0x80;
    assert(parse_block(block, 7, pads, 2) && pads[0].ok && !pads[1].ok);
    assert(!parse_block(block, 6, pads, 2));
    block[0] = 0x80;
    assert(!parse_block(block, sizeof(block), pads, 2));

    assert(build_raw(1) == RawRequest({0x80, 1, 1, 1}));
    uint8_t raw[] = {0x80, 99, 4, 0xFF, 0xFF, 1, 0xFF};
    Pad p;
    assert(parse_raw(raw, sizeof(raw), p));
    assert(p.ok && p.button == 0xFF3F && p.stick_x == 1 && p.stick_y == -1);
    assert(!parse_raw(raw, 6, p) && !p.ok);
    raw[2] = 0;
    assert(parse_raw(raw, 3, p) && !p.ok);
    raw[0] = 0x81;
    assert(!parse_raw(raw, sizeof(raw), p));

    assert(vendor == 0x289B && !lookup(0) && !lookup(0x0062));
    auto check = [](std::initializer_list<uint16_t> list, int iface, int count, bool block_io) {
        for (auto pid : list) {
            auto *model = lookup(pid);
            assert(model && model->pid == pid && model->interface_number == iface);
            assert(model->channels == count && model->block_io == block_io);
        }
    };
    check({0x17, 0x1D, 0x20, 0x21}, 0, 1, false);
    check({0x22, 0x30, 0x31}, 0, 2, false);
    check({0x32, 0x33, 0x34, 0x38, 0x39, 0x3A, 0x60, 0x61, 0x67}, 0, 1, true);
    check({0x35, 0x36, 0x37}, 0, 2, true);
    check({0x3B, 0x3C, 0x3D, 0x63, 0x64}, 2, 2, true);
}

struct Fake final : RaphnetTransport {
    size_t size;
    std::vector<Bytes> sent;
    Bytes block{0x81, 4, 0x81, 0xC2, 0xF9, 68, 0x80, 1, 2, 3, 4};
    int busy = 0, reads = 0;
    bool unplugged = false;

    explicit Fake(size_t size = 64) : size(size) {}

    int send_feature(const uint8_t *data, size_t n) override {
        assert(n == size && data[0] == 0 && data[1] != 0xFF);
        sent.emplace_back(data, data + n);
        return unplugged ? -1 : static_cast<int>(n);
    }

    int get_feature(uint8_t *data, size_t n) override {
        assert(n == size && data[0] == 0);
        ++reads;
        if (busy > 0) {
            --busy;
            return 0;
        }
        const auto &request = sent.back();
        Bytes reply;
        switch (request[1]) {
        case 0x03: reply = {0x03}; break;
        case 0x04: reply = {0x04, '2', '.', '7', 0, 'x'}; break;
        case 0x81: reply = block; break;
        case 0x80:
            assert(request[3] == 1 && request[4] == 1);
            reply = {0x80, 0, 4, 0x20, request[2], 0x80, 0xFF};
            break;
        default: assert(false);
        }
        std::copy(reply.begin(), reply.end(), data + 1);
        return static_cast<int>(reply.size() + 1);
    }

    bool polling(bool suspended) const {
        return sent.back()[1] == 0x03 && sent.back()[2] == suspended;
    }
};

static void expect_port(int port, bool mapped, bool connected, int button = 0, int x = 0, int y = 0) {
    unsigned short b = 17;
    signed char sx = 17, sy = 17;
    assert(port_raphnet_port_connected(port) == connected);
    assert(port_raphnet_override(port, &b, &sx, &sy) == mapped);
    if (mapped)
        assert(b == button && sx == x && sy == y);
    else
        assert(b == 17 && sx == 17 && sy == 17);
}

static void test_manager() {
    config = {{"Raphnet.Enabled", 1}};
    auto f = std::make_shared<Fake>();
    scan_for_test({{0x35, f}});
    auto s = snapshot();
    assert(s.enabled && s.poll_micros == 1000 && s.adapters.size() == 1);
    assert(s.adapters[0].version == "2.7" && s.adapters[0].answering);
    assert(f->sent.size() == 2 && f->sent[0][1] == 3 && f->sent[0][2] == 1);
    assert(s.ports[0].adapter == 0 && s.ports[0].channel == 0);
    assert(s.ports[1].adapter == 0 && s.ports[1].channel == 1);
    expect_port(0, true, false);
    f->busy = 2;
    poll_once_for_test();
    assert(f->reads == 5 && f->sent.size() == 3);
    auto &wire = f->sent.back();
    assert(Bytes(wire.begin(), wire.begin() + 11) == Bytes({0, 0x81, 0, 1, 4, 1, 1, 1, 4, 1, 0xFF}));
    assert(snapshot().errors == 1);
    expect_port(0, true, true, 0x8102, -7, 68);
    expect_port(1, true, false);
    expect_port(2, false, false);
    expect_port(-1, false, false);
    expect_port(4, false, false);

    f->block[1] = 0x80;
    f->block[6] = 4;
    poll_once_for_test();
    expect_port(0, true, false);
    expect_port(1, true, true, 0x0102, 3, 4);
    set_mapping(0, {0, 1});
    poll_once_for_test();
    assert(f->sent.back()[2] == 1 && f->sent.back()[6] == 0xFF);
    assert(config.at("Raphnet.Port1.Channel") == 1);
    f->unplugged = true;
    poll_once_for_test();
    assert(!snapshot().adapters[0].answering && f->polling(false));
    expect_port(1, true, false);
    auto total = f->sent.size();
    poll_once_for_test();
    assert(f->sent.size() == total);
    f->unplugged = false;
    f->block[1] = 4;
    scan_for_test({{0x35, f}});
    poll_once_for_test();
    expect_port(0, true, true, 0x8102, -7, 68);
    expect_port(1, true, true, 0x8102, -7, 68);

    set_mapping(0, {});
    set_mapping(1, {});
    assert(f->polling(false) && config.at("Raphnet.Port2.Adapter") == -1);
    scan_for_test({{0x35, f}});
    expect_port(0, false, false);
    assert(f->polling(false));
    set_poll_micros(2);
    assert(snapshot().poll_micros == 250 && config.at("Raphnet.PollMicros") == 250);
    set_enabled(false);
    assert(saves == 5 && !config.at("Raphnet.Enabled"));
    port_raphnet_shutdown();
}

static void test_adapters() {
    config = {{"Raphnet.PollMicros", 5000}, {"Raphnet.Enabled", 0}}; // explicitly Off: no raw until set_enabled
    auto single = std::make_shared<Fake>();
    auto legacy = std::make_shared<Fake>(41);
    scan_for_test({{0x32, single}, {0x22, legacy}});
    assert(single->polling(false) && legacy->polling(false));
    expect_port(1, false, false);
    set_enabled(true);
    auto s = snapshot();
    assert(s.poll_micros == 4000 && s.ports[1].adapter == 1 && s.ports[1].channel == 0);
    poll_once_for_test();
    expect_port(0, true, true, 0x8102, -7, 68);
    expect_port(1, true, true, 0x2000, -128, -1);
    expect_port(2, true, true, 0x2001, -128, -1);
    expect_port(3, false, false);

    single->block[0] = 0x80; // Wrong echo drops only this adapter.
    poll_once_for_test();
    expect_port(0, true, false);
    expect_port(1, true, true, 0x2000, -128, -1);
    assert(!snapshot().adapters[0].answering && single->polling(false));
    port_raphnet_shutdown();
    assert(legacy->polling(false));
    expect_port(1, false, false);

    legacy->busy = 51;
    const int before = legacy->reads;
    scan_for_test({{0x17, legacy}});
    assert(legacy->reads - before == 52 && legacy->polling(false));
    assert(!snapshot().adapters[0].answering);
    port_raphnet_shutdown();
}

static void test_worker() {
    config = {{"Raphnet.Enabled", 1}};
    auto f = std::make_shared<Fake>();
    scan_for_test({{0x32, f}}, true);
    const auto deadline = std::chrono::steady_clock::now() + std::chrono::seconds(3);
    while (!snapshot().polls_per_sec && std::chrono::steady_clock::now() < deadline)
        std::this_thread::sleep_for(std::chrono::milliseconds(5));
    assert(snapshot().polls_per_sec > 0);
    expect_port(0, true, true, 0x8102, -7, 68);
    set_enabled(false);
    assert(f->polling(false));
    expect_port(0, false, false);
    set_enabled(true);
    port_raphnet_shutdown();
    assert(f->polling(false));
}

// Auto is the default. On with an adapter, off without one, and a pad the adapter can't read falls back to
// SDL (the override declines) instead of a neutral pad; an explicit On keeps the neutral pad.
static void test_auto() {
    config = {};
    scan_for_test({});
    auto s = snapshot();
    assert(s.auto_mode && !s.enabled && mode() == kModeAuto);
    assert(last_log.find("auto, 0 adapter(s) found: SDL") != std::string::npos);
    expect_port(0, false, false);

    auto f = std::make_shared<Fake>();
    scan_for_test({{0x35, f}});
    s = snapshot();
    assert(s.auto_mode && s.enabled && s.ports[0].adapter == 0);
    assert(last_log.find("auto, 1 adapter(s) found: raw") != std::string::npos);
    expect_port(0, false, false); // mapped, but no pad answered yet: SDL keeps the port
    poll_once_for_test();
    expect_port(0, true, true, 0x8102, -7, 68);
    f->unplugged = true;
    poll_once_for_test();
    expect_port(0, false, false); // the adapter went away: back to SDL

    f->unplugged = false;
    set_mode(kModeOn);
    assert(config.at("Raphnet.Enabled") == kModeOn && !snapshot().auto_mode);
    scan_for_test({{0x35, f}});
    expect_port(0, true, false); // explicit On: the port stays raw (neutral) until the pad answers
    set_mode(kModeAuto);
    assert(config.at("Raphnet.Enabled") == kModeAuto && snapshot().auto_mode && snapshot().enabled);
    set_mode(kModeOff);
    assert(!snapshot().enabled && mode() == kModeOff);
    port_raphnet_shutdown();
}

int main() {
    port_raphnet_init();
    expect_port(0, false, false);
    test_protocol();
    std::puts("BLOCK_IO, RAW_SI, pad decoding and PID table passed");
    test_manager();
    test_adapters();
    test_worker();
    test_auto();
    std::puts("Auto mode: on with an adapter, SDL fallback, explicit On/Off passed");
    std::puts("Mapping, retries, disconnect, rescan and worker shutdown passed");
    std::puts("ALL RAPHNET TESTS PASSED");
}
