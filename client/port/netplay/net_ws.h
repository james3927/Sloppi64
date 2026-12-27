#ifndef PORT_NETPLAY_NET_WS_H
#define PORT_NETPLAY_NET_WS_H

#include <memory>
#include <string>

class NetWs {
public:
    NetWs();
    ~NetWs(); // Close()
    NetWs(const NetWs &) = delete;
    NetWs &operator=(const NetWs &) = delete;

    // Blocks until the connection stands or has failed, 15 s at most. Close() from another thread does not end this wait.
    // `url`: ws://, wss://, http:// or https:// with path and query.
    bool Connect(const std::string &url, const char *user_agent, std::string &error, const std::string &test_ca_cert_path = {});
    // From any thread. Puts one text message in the queue. False if the connection is gone.
    bool SendText(const std::string &text);
    // Blocks until one whole text message is there (true) or the connection has ended, by either side (false).
    // Messages that came before the other side ended it are still given out. From one thread; it must return before ~NetWs.
    bool Receive(std::string &text);
    // From any thread, also while Receive waits, and more than once. Sends what is queued and a close frame, 2 s at most.
    void Close();

private:
    struct Impl;
    std::unique_ptr<Impl> impl_;
};

#endif
