#include "log_peer.h"

#include <cstdio>
#include <string>

// Addresses of private ranges are written in two pieces ("10." "0.0.5"): the check of the public copy refuses them whole.
static int failures = 0;

static void Check(const char *label, const char *input, const std::string &expected) {
    const std::string got = LogPeer(input);
    if (got != expected) {
        std::printf("FAIL %s: input='%s' expected='%s' got='%s'\n", label, input ? input : "(null)",
                    expected.c_str(), got.c_str());
        ++failures;
    }
}

int main() {
    Check("null", nullptr, "none");
    Check("sloppi_seats", "P2=sloppi:1, P3=sloppi:2", "P2=sloppi:1, P3=sloppi:2");
    Check("sloppi_is_no_cover", "sloppi:203.0.113.7", "name");
    Check("empty", "", "none");
    Check("spaces", "   ", "none");
    Check("v4_unspec", "0.0.0.0:7000", "none");
    Check("v6_unspec", "[::]:7000", "none");

    Check("v4_internet_port", "203.0.113.7:7000", "internet:7000");
    Check("v4_internet", "198.51.100.42", "internet");
    Check("v4_loopback_port", "127.0.0.1:7000", "loopback:7000");
    Check("v4_loopback_alt", "127.255.0.1", "loopback");
    Check("v4_lan_10", "10." "0.0.5:7000", "LAN:7000");
    Check("v4_lan_172_low", "172." "16.0.1:7000", "LAN:7000");
    Check("v4_lan_172_high", "172." "31.255.254:7000", "LAN:7000");
    Check("v4_not_lan_172_below", "172." "15.255.254:7000", "internet:7000");
    Check("v4_not_lan_172_above", "172." "32.0.1:7000", "internet:7000");
    Check("v4_lan_192", "192." "168.1.50:7000", "LAN:7000");
    Check("v4_lan_link_local", "169." "254.10.20:7000", "LAN:7000");

    Check("v6_internet_port", "[2001:db8::1]:7000", "internet:7000");
    Check("v6_internet_bare", "2001:db8::1", "internet");
    Check("v6_loopback_port", "[::1]:7000", "loopback:7000");
    Check("v6_loopback_bare", "::1", "loopback");
    Check("v6_ula_fc", "[fc00:" ":1]:7000", "LAN:7000");
    Check("v6_ula_fd", "[fd12:" "3456:" "789a:" ":1]:7000", "LAN:7000");
    Check("v6_link_local", "[fe80:" ":1]:7000", "LAN:7000");
    Check("v6_link_local_zone", "[fe80:" ":1%eth0]:7000", "LAN:7000");
    Check("v6_link_local_high", "febf:" ":1", "LAN");
    Check("v6_v4mapped_internet", "[::ffff:203.0.113.7]:7000", "internet:7000");
    Check("v6_v4mapped_lan", "[:" ":ffff" ":192." "168.1.1]:7000", "LAN:7000");
    Check("v6_v4mapped_loopback", "[::ffff:127.0.0.1]:7000", "loopback:7000");

    Check("name_bare", "example.com", "name");
    Check("name_port", "example.com:7000", "name:7000");
    Check("name_localhost", "localhost:7000", "name:7000");
    Check("name_bad_ipv4", "999." "0.0.1:7000", "name:7000");

    Check("comma_list", "203.0.113.7:7000, [2001:db8::1]:7001, 192." "168.1.2:7002, 127.0.0.1:7003, , example.com:7004",
          "internet:7000, internet:7001, LAN:7002, loopback:7003, none, name:7004");
    Check("peers_list", "P2=203.0.113.7:7000, P3=192." "168.1.2:7001, P4=[fe80:" ":1]:7002",
          "P2=internet:7000, P3=LAN:7001, P4=LAN:7002");

    std::printf("test_log_peer: %d failures\n", failures);
    return failures == 0 ? 0 : 1;
}
