/*
 * net_http.h - Linux libcurl HTTP client matching sloppi_client.cpp's HttpRequest.
 *
 * Ordinary HTTP/HTTPS requests only (no WebSocket). Certificates and host names
 * are always verified; `test_ca_cert_path` is for tests only and replaces the
 * system trust roots with the specified PEM file rather than disabling checks.
 *
 * Thread safety: HttpRequest() may be called concurrently from multiple threads.
 */
#ifndef PORT_NETPLAY_NET_HTTP_H
#define PORT_NETPLAY_NET_HTTP_H

#include <cstddef>
#include <functional>
#include <string>

struct HttpResp {
    int status = 0;
    std::string body;
    std::string error;
};

/* Gets the body of a 200 answer piece by piece, in place of HttpResp::body and without its size limit. False stops the request. */
using HttpSink = std::function<bool(const char *, size_t)>;

HttpResp HttpRequest(const std::string &base_url,
                     const std::string &method,
                     const std::string &path,
                     const std::string &bearer_token,
                     const std::string &content_type,
                     const std::string &body_bytes,
                     const std::string &permission = {},
                     const std::string &test_ca_cert_path = {},
                     const HttpSink &sink = {});

#endif
