// Independent implementation from raphnet protocol documentation.
#pragma once

#ifdef __cplusplus
extern "C" {
#endif

// Provided by the port.
int raphnet_cfg_get_int(const char *key, int def);
void raphnet_cfg_set_int(const char *key, int v);
void raphnet_cfg_save(void);
void raphnet_log(const char *line); // one line to the game log

void port_raphnet_init(void);
void port_raphnet_shutdown(void);
// Game ports are zero-based. A mapped port keeps ownership even if its pad goes away.
int port_raphnet_override(int port, unsigned short *button, signed char *stick_x, signed char *stick_y);
int port_raphnet_port_connected(int port);
void port_raphnet_draw_settings(void);

#ifdef __cplusplus
} // extern "C"

#include <array>
#include <stddef.h>
#include <stdint.h>
#include <memory>
#include <string>
#include <vector>

struct RaphnetTransport {
    virtual ~RaphnetTransport() = default;
    // Byte counts include the report ID. A negative result indicates failure.
    virtual int send_feature(const uint8_t *data, size_t size) = 0;
    virtual int get_feature(uint8_t *data, size_t size) = 0;
};

namespace raphnet {

constexpr uint16_t vendor = 0x289B;
struct Product {
    uint16_t pid;
    int interface_number;
    int channels;
    bool block_io;
};
const Product *lookup(uint16_t pid);

struct Pad {
    bool ok = false;
    uint16_t button = 0;
    int8_t stick_x = 0, stick_y = 0;
};

// These functions deal only in payloads, excluding the HID report ID.
// Parsers return false for malformed frames. A missing pad has ok == false.
using BlockRequest = std::array<uint8_t, 63>;
using RawRequest = std::array<uint8_t, 40>;
bool build_block(BlockRequest &out, const uint8_t *channels, size_t count);
bool parse_block(const uint8_t *reply, size_t size, Pad *pads, size_t count);
RawRequest build_raw(uint8_t channel);
bool parse_raw(const uint8_t *reply, size_t size, Pad &pad);

struct Mapping {
    int adapter = -1;
    int channel = 0;
};
struct Adapter {
    Product product;
    std::string name, version;
    bool answering = false;
    std::array<Pad, 2> pads{};
};
struct Snapshot {
    bool enabled = false;
    bool auto_mode = false; // Auto (the default) = on when an adapter is found; unanswering pads fall back to SDL
    int poll_micros = 1000;
    std::array<Mapping, 4> ports{};
    std::vector<Adapter> adapters;
    int polls_per_sec = 0;
    int round_trip_micros = 0;
    uint64_t errors = 0;

    bool mapped(int port) const;
    Pad pad(int port) const;
};

// Lifecycle and settings calls run on the UI thread. The game may read concurrently.
Snapshot snapshot();
void rescan();
void set_enabled(bool enabled);
// Raphnet.Enabled: -1 Auto (the default: raw input when an adapter is found), 0 Off, 1 On.
constexpr int kModeAuto = -1, kModeOff = 0, kModeOn = 1;
void set_mode(int mode);
int mode();
void set_mapping(int port, Mapping mapping);
void set_poll_micros(int micros);

#ifndef RAPHNET_WITH_SDL_HID
struct TestAdapter {
    uint16_t pid;
    std::shared_ptr<RaphnetTransport> transport;
};
void scan_for_test(const std::vector<TestAdapter> &adapters, bool threaded = false);
void poll_once_for_test();
#endif

} // namespace raphnet
#endif
