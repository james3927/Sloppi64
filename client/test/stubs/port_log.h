#pragma once
// For test_sloppi_client.cpp and test_recording.cpp, which have a log of their own.
#ifdef __cplusplus
extern "C" {
#endif
void port_log(const char *format, ...);
void port_log_flush(void);
int port_log_get_fd(void);
#ifdef __cplusplus
}
#endif
