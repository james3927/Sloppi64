#pragma once
// For test_sloppi_client.cpp: no settings are stored, so everything has its default.
#include <stdint.h>
inline const char *CVarGetString(const char *, const char *fallback) { return fallback; }
inline int32_t CVarGetInteger(const char *, int32_t fallback) { return fallback; }
