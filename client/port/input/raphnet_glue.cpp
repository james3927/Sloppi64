/**
 * raphnet_glue.cpp - binds the raphnet raw input module (raphnet_raw.cpp) to the port: its settings live in CVars
 * "gRaphnet.*" (saved with the other port settings) and it is initialised from port.cpp.
 */
#include <string>

#include <libultraship/bridge/consolevariablebridge.h>

extern "C" int raphnet_cfg_get_int(const char *key, int def) {
    return CVarGetInteger(("g" + std::string(key)).c_str(), def);
}

extern "C" void raphnet_cfg_set_int(const char *key, int v) {
    CVarSetInteger(("g" + std::string(key)).c_str(), v);
}

extern "C" void port_log(const char *fmt, ...);

extern "C" void raphnet_log(const char *line) {
    port_log("%s", line);
}

extern "C" void raphnet_cfg_save(void) {
    CVarSave();
}
