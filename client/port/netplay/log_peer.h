#pragma once

#include <array>
#include <cctype>
#include <cstdint>
#include <string>

namespace log_peer_detail {

inline std::string Trim(const std::string &s) {
    size_t start = 0;
    while (start < s.size() && std::isspace(static_cast<unsigned char>(s[start]))) ++start;
    size_t end = s.size();
    while (end > start && std::isspace(static_cast<unsigned char>(s[end - 1]))) --end;
    return s.substr(start, end - start);
}

inline bool IsDigits(const std::string &s) {
    if (s.empty()) return false;
    for (unsigned char c : s) {
        if (!std::isdigit(c)) return false;
    }
    return true;
}

inline bool ParseIPv4(const std::string &s, std::array<uint8_t, 4> &out) {
    size_t pos = 0;
    for (int part = 0; part < 4; ++part) {
        if (pos >= s.size()) return false;
        const size_t dot = s.find('.', pos);
        if (part < 3 && dot == std::string::npos) return false;
        if (part == 3 && dot != std::string::npos) return false;
        const size_t len = (dot == std::string::npos) ? (s.size() - pos) : (dot - pos);
        if (len == 0 || len > 3) return false;
        if (len > 1 && s[pos] == '0') return false;
        int val = 0;
        for (size_t i = 0; i < len; ++i) {
            const unsigned char c = static_cast<unsigned char>(s[pos + i]);
            if (!std::isdigit(c)) return false;
            val = val * 10 + (c - '0');
        }
        if (val > 255) return false;
        out[part] = static_cast<uint8_t>(val);
        pos = (dot == std::string::npos) ? s.size() : (dot + 1);
    }
    return true;
}

inline bool ParseIPv6Side(const std::string &side, bool allow_ipv4_tail, uint16_t *groups, int &count,
                          int max_groups) {
    count = 0;
    if (side.empty()) return true;
    size_t pos = 0;
    while (true) {
        const size_t colon = side.find(':', pos);
        const bool is_last = (colon == std::string::npos);
        const std::string seg = is_last ? side.substr(pos) : side.substr(pos, colon - pos);
        if (seg.empty()) return false;
        if (is_last && allow_ipv4_tail && seg.find('.') != std::string::npos) {
            std::array<uint8_t, 4> v4{};
            if (!ParseIPv4(seg, v4) || count + 2 > max_groups) return false;
            groups[count++] = static_cast<uint16_t>((static_cast<uint16_t>(v4[0]) << 8) | v4[1]);
            groups[count++] = static_cast<uint16_t>((static_cast<uint16_t>(v4[2]) << 8) | v4[3]);
        } else {
            if (seg.size() > 4 || count + 1 > max_groups) return false;
            uint16_t val = 0;
            for (unsigned char c : seg) {
                if (!std::isxdigit(c)) return false;
                val <<= 4;
                if (c >= '0' && c <= '9') val |= static_cast<uint16_t>(c - '0');
                else if (c >= 'a' && c <= 'f') val |= static_cast<uint16_t>(c - 'a' + 10);
                else val |= static_cast<uint16_t>(c - 'A' + 10);
            }
            groups[count++] = val;
        }
        if (is_last) break;
        pos = colon + 1;
    }
    return true;
}

inline bool ParseIPv6(const std::string &input, std::array<uint8_t, 16> &out) {
    std::string s = input;
    const size_t pct = s.find('%');
    if (pct != std::string::npos) {
        if (pct + 1 >= s.size()) return false;
        for (size_t i = pct + 1; i < s.size(); ++i) {
            const unsigned char c = static_cast<unsigned char>(s[i]);
            if (std::isspace(c) || c == ':' || c == '[' || c == ']') return false;
        }
        s = s.substr(0, pct);
    }
    if (s.size() < 2) return false;

    uint16_t groups[8] = {};
    const size_t dbl = s.find("::");
    if (dbl == std::string::npos) {
        int count = 0;
        if (!ParseIPv6Side(s, true, groups, count, 8) || count != 8) return false;
    } else {
        if (s.find("::", dbl + 2) != std::string::npos) return false;
        uint16_t head[8] = {};
        uint16_t tail[8] = {};
        int head_count = 0;
        int tail_count = 0;
        if (!ParseIPv6Side(s.substr(0, dbl), false, head, head_count, 8)) return false;
        if (!ParseIPv6Side(s.substr(dbl + 2), true, tail, tail_count, 8 - head_count)) return false;
        if (head_count + tail_count >= 8) return false;
        for (int i = 0; i < head_count; ++i) groups[i] = head[i];
        const int tail_start = 8 - tail_count;
        for (int i = 0; i < tail_count; ++i) groups[tail_start + i] = tail[i];
    }

    for (int i = 0; i < 8; ++i) {
        out[i * 2] = static_cast<uint8_t>((groups[i] >> 8) & 0xff);
        out[i * 2 + 1] = static_cast<uint8_t>(groups[i] & 0xff);
    }
    return true;
}

inline const char *ClassifyIPv4(const std::array<uint8_t, 4> &ip) {
    if (ip[0] == 0) return "none";
    if (ip[0] == 127) return "loopback";
    if (ip[0] == 10) return "LAN";
    if (ip[0] == 172 && ip[1] >= 16 && ip[1] <= 31) return "LAN";
    if (ip[0] == 192 && ip[1] == 168) return "LAN";
    if (ip[0] == 169 && ip[1] == 254) return "LAN";
    return "internet";
}

inline const char *ClassifyIPv6(const std::array<uint8_t, 16> &ip) {
    bool all_zero = true;
    for (uint8_t b : ip) {
        if (b != 0) {
            all_zero = false;
            break;
        }
    }
    if (all_zero) return "none";

    bool is_loopback = true;
    for (size_t i = 0; i < 15; ++i) {
        if (ip[i] != 0) {
            is_loopback = false;
            break;
        }
    }
    if (is_loopback && ip[15] == 1) return "loopback";

    bool is_v4_mapped = true;
    for (size_t i = 0; i < 10; ++i) {
        if (ip[i] != 0) {
            is_v4_mapped = false;
            break;
        }
    }
    if (is_v4_mapped && ip[10] == 0xff && ip[11] == 0xff) {
        const std::array<uint8_t, 4> v4 = { ip[12], ip[13], ip[14], ip[15] };
        return ClassifyIPv4(v4);
    }

    if ((ip[0] & 0xfe) == 0xfc) return "LAN";
    if (ip[0] == 0xfe && (ip[1] & 0xc0) == 0x80) return "LAN";
    if (ip[0] == 0xfe && (ip[1] & 0xc0) == 0xc0) return "LAN";
    return "internet";
}

inline std::string ClassifySingle(const std::string &raw) {
    std::string item = Trim(raw);
    std::string prefix;
    if (item.size() >= 3 && item[0] == 'P' && std::isdigit(static_cast<unsigned char>(item[1]))) {
        size_t eq = 2;
        while (eq < item.size() && std::isdigit(static_cast<unsigned char>(item[eq]))) ++eq;
        if (eq < item.size() && item[eq] == '=') {
            prefix = item.substr(0, eq + 1);
            item = Trim(item.substr(eq + 1));
        }
    }
    if (item.empty()) return prefix + "none";
    // "sloppi:<seat>" stands for a player behind the Sloppi64 adapter. It holds no address, and the online tests read it.
    if (item.rfind("sloppi:", 0) == 0 && IsDigits(item.substr(7))) return prefix + item;

    if (item[0] == '[') {
        const size_t close = item.find(']');
        if (close == std::string::npos) return prefix + "name";
        const std::string inside = item.substr(1, close - 1);
        const std::string rest = item.substr(close + 1);
        std::string port;
        if (!rest.empty()) {
            if (rest[0] != ':' || !IsDigits(rest.substr(1))) return prefix + "name";
            port = rest;
        }
        std::array<uint8_t, 16> v6{};
        if (ParseIPv6(inside, v6)) {
            const std::string kind = ClassifyIPv6(v6);
            return kind == "none" ? (prefix + "none") : (prefix + kind + port);
        }
        return prefix + "name" + port;
    }

    const size_t first_colon = item.find(':');
    const size_t last_colon = item.rfind(':');
    if (first_colon != std::string::npos && first_colon != last_colon) {
        std::array<uint8_t, 16> v6{};
        if (ParseIPv6(item, v6)) return prefix + ClassifyIPv6(v6);
        return prefix + "name";
    }

    std::string host = item;
    std::string port;
    if (first_colon != std::string::npos) {
        const std::string maybe_port = item.substr(first_colon + 1);
        if (!IsDigits(maybe_port)) return prefix + "name";
        host = item.substr(0, first_colon);
        port = ":" + maybe_port;
    }
    if (host.empty()) return prefix + "none";

    std::array<uint8_t, 4> v4{};
    if (ParseIPv4(host, v4)) {
        const std::string kind = ClassifyIPv4(v4);
        return kind == "none" ? (prefix + "none") : (prefix + kind + port);
    }
    return prefix + "name" + port;
}

} // namespace log_peer_detail

inline std::string LogPeer(const std::string &text) {
    if (log_peer_detail::Trim(text).empty()) return "none";
    if (text.find(',') == std::string::npos) return log_peer_detail::ClassifySingle(text);

    std::string out;
    size_t pos = 0;
    while (true) {
        const size_t comma = text.find(',', pos);
        const std::string part = (comma == std::string::npos) ? text.substr(pos) : text.substr(pos, comma - pos);
        if (!out.empty()) out += ", ";
        out += log_peer_detail::ClassifySingle(part);
        if (comma == std::string::npos) break;
        pos = comma + 1;
    }
    return out;
}

inline std::string LogPeer(const char *text) {
    return text != nullptr ? LogPeer(std::string(text)) : std::string("none");
}
