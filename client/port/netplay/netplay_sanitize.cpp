#include "netplay_sanitize.h"
#include "match_start.h"

#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>

#ifdef _WIN32
#include <windows.h>
#endif

namespace netplay::sanitize {
namespace {
constexpr std::string_view kPath = "<path>", kName = "<name>", kAddress = "<address>", kEmail = "<email>", kLine = "<line removed>";
constexpr size_t kLongestLine = 4096;

bool Digit(char c) { return c >= '0' && c <= '9'; }
bool Letter(char c) { return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z'); }
bool Hex(char c) { return Digit(c) || (c >= 'a' && c <= 'f') || (c >= 'A' && c <= 'F'); }
// Bytes over 0x7F belong to letters outside ASCII, in UTF-8 and in the Windows code pages.
bool Word(char c) { return Digit(c) || Letter(c) || static_cast<unsigned char>(c) >= 0x80; }
bool Slash(char c) { return c == '\\' || c == '/'; }

std::string Fold(std::string_view text) {
    std::string out(text);
    for (char &c : out)
        if (c >= 'A' && c <= 'Z') c += 'a' - 'A';
    return out;
}

bool Has(std::string_view text, std::string_view part) { return text.find(part) != std::string_view::npos; }

size_t Letters(std::string_view utf8) {
    return std::count_if(utf8.begin(), utf8.end(), [](char c) { return (static_cast<unsigned char>(c) & 0xC0) != 0x80; });
}

int HexValue(char c) { return Digit(c) ? c - '0' : (c | 32) - 'a' + 10; }

void AddUtf8(std::string &out, unsigned cp) {
    if (cp < 0x80) {
        out += static_cast<char>(cp);
    } else if (cp < 0x800) {
        out += static_cast<char>(0xC0 | cp >> 6);
        out += static_cast<char>(0x80 | (cp & 0x3F));
    } else {
        out += static_cast<char>(0xE0 | cp >> 12);
        out += static_cast<char>(0x80 | (cp >> 6 & 0x3F));
        out += static_cast<char>(0x80 | (cp & 0x3F));
    }
}

// Undoes one round of %xx, \xNN, \uNNNN, &#NN;, \/, \" and \\ so that an encoded value is seen as well.
std::string Decode(std::string_view text) {
    auto number = [&](size_t at, size_t digits) { // -1 when they are not all hex digits
        int value = 0;
        for (size_t k = 0; k < digits; ++k) {
            if (at + k >= text.size() || !Hex(text[at + k])) return -1;
            value = value * 16 + HexValue(text[at + k]);
        }
        return value;
    };
    std::string out;
    for (size_t i = 0; i < text.size(); ++i) {
        const char c = text[i], next = i + 1 < text.size() ? text[i + 1] : '\0';
        int value = -1;
        if (c == '%' && (value = number(i + 1, 2)) >= 0) {
            out += static_cast<char>(value);
            i += 2;
        } else if (c == '\\' && (next == 'x' || next == 'X') && (value = number(i + 2, 2)) >= 0) {
            out += static_cast<char>(value);
            i += 3;
        } else if (c == '\\' && (next == 'u' || next == 'U') && (value = number(i + 2, 4)) >= 0) {
            AddUtf8(out, value);
            i += 5;
        } else if (c == '&' && next == '#') {
            const bool hex = i + 2 < text.size() && (text[i + 2] | 32) == 'x';
            size_t at = i + 2 + hex;
            unsigned long code = 0;
            const size_t start = at;
            while (at < text.size() && at < start + 6 && (hex ? Hex(text[at]) : Digit(text[at]))) code = code * (hex ? 16 : 10) + HexValue(text[at++]);
            if (at == start || code > 0xFFFF) {
                out += c;
                continue;
            }
            AddUtf8(out, code);
            i = at < text.size() && text[at] == ';' ? at : at - 1;
        } else if (text[i] == '\\' && i + 1 < text.size() && (Slash(text[i + 1]) || text[i + 1] == '"')) {
            out += text[++i];
        } else {
            out += text[i];
        }
    }
    return out;
}

// One spelling of a private name, folded, as it can appear in the log.
struct Spelling {
    std::string text;
    bool whole; // a short name counts only as a whole word: "Al" must not change "Also"
};

void AddSpelling(std::vector<Spelling> &out, const std::string &text, bool whole) {
    if (!text.empty()) out.push_back({Fold(text), whole});
}

std::u16string Utf16(std::string_view s) {
    std::u16string out;
    for (size_t i = 0; i < s.size();) {
        const unsigned char c = s[i];
        const int n = c < 0x80 ? 1 : c < 0xE0 ? 2 : c < 0xF0 ? 3 : 4;
        uint32_t cp = n == 1 ? c : c & (0x7F >> n);
        for (int k = 1; k < n && i + k < s.size(); ++k) cp = cp << 6 | (s[i + k] & 0x3F);
        i += n;
        if (cp >= 0x10000) {
            out += static_cast<char16_t>(0xD7C0 + (cp >> 10));
            out += static_cast<char16_t>(0xDC00 + (cp & 0x3FF));
        } else {
            out += static_cast<char16_t>(cp);
        }
    }
    return out;
}

// \u00e9 for everything outside ASCII, as JSON writers do.
std::string JsonEscaped(std::string_view utf8) {
    std::string out;
    for (char16_t u : Utf16(utf8)) {
        if (u < 0x80) {
            out += static_cast<char>(u);
        } else {
            char part[8];
            std::snprintf(part, sizeof(part), "\\u%04x", static_cast<unsigned>(u));
            out += part;
        }
    }
    return out;
}

std::string PercentEncoded(std::string_view utf8) {
    std::string out;
    for (char c : utf8) {
        if (Digit(c) || Letter(c) || std::strchr("-_.~", c)) {
            out += c;
        } else {
            char part[4];
            std::snprintf(part, sizeof(part), "%%%02x", static_cast<unsigned char>(c));
            out += part;
        }
    }
    return out;
}

#ifdef _WIN32
std::wstring Wide(const std::string &utf8) {
    std::wstring out(MultiByteToWideChar(CP_UTF8, 0, utf8.data(), (int)utf8.size(), nullptr, 0), L'\0');
    if (!out.empty()) MultiByteToWideChar(CP_UTF8, 0, utf8.data(), (int)utf8.size(), out.data(), (int)out.size());
    return out;
}

std::string Narrow(const std::wstring &wide, unsigned page) {
    std::string out(WideCharToMultiByte(page, 0, wide.data(), (int)wide.size(), nullptr, 0, nullptr, nullptr), '\0');
    if (!out.empty()) WideCharToMultiByte(page, 0, wide.data(), (int)wide.size(), out.data(), (int)out.size(), nullptr, nullptr);
    return out;
}
#endif

// Upper and lower case of the letters Fold does not know, and the bytes the C runtime's log functions write on Windows.
std::vector<std::string> CaseAndCodePage(const std::string &utf8) {
    std::vector<std::string> out{utf8};
#ifdef _WIN32
    if (std::any_of(utf8.begin(), utf8.end(), [](char c) { return static_cast<unsigned char>(c) >= 0x80; })) {
        std::wstring lower = Wide(utf8), upper = lower;
        if (!lower.empty()) {
            CharLowerBuffW(lower.data(), (DWORD)lower.size());
            CharUpperBuffW(upper.data(), (DWORD)upper.size());
        }
        for (const std::wstring &w : {Wide(utf8), lower, upper}) {
            out.push_back(Narrow(w, CP_UTF8));
            out.push_back(Narrow(w, CP_ACP));
        }
    }
#endif
    return out;
}

struct Prepared {
    std::vector<Spelling> names;
    std::vector<std::string> paths, tokens;
};

Prepared Prepare(const Private &secrets) {
    Prepared out;
    for (const auto &name : secrets.names) {
        const bool whole = Letters(name) <= 3;
        for (const auto &form : CaseAndCodePage(name)) AddSpelling(out.names, form, whole);
        for (const auto &form : CaseAndCodePage(name)) {
            if (Letters(form) != Letters(name)) continue; // a code page's bytes are not UTF-8
            AddSpelling(out.names, JsonEscaped(form), whole);
            AddSpelling(out.names, PercentEncoded(form), whole);
        }
    }
    // The longest first, so that one name inside another leaves nothing behind.
    std::sort(out.names.begin(), out.names.end(), [](const Spelling &a, const Spelling &b) { return a.text.size() > b.text.size(); });
    for (const auto &path : secrets.paths)
        for (const auto &form : CaseAndCodePage(path)) out.paths.push_back(Fold(form));
    for (const auto &token : secrets.tokens)
        if (!token.empty()) out.tokens.push_back(token);
    return out;
}

// A folded line that names a kind of credential. Its value may be anywhere on it, so the whole line goes.
bool NamesCredential(const std::string &folded) {
    std::string tight; // without the spaces, quotes and backslashes that can stand between a name, its = or : and its value
    for (char c : folded)
        if (!std::strchr(" \t\"'`\\", c) || !c) tight += c == ':' ? '=' : c;
    for (const char *name : {"pass=", "pw=", "session=", "sid=", "auth=", "jwt=", "otp=", "pin=", "sig=", "signature=", "ticket=", "credentials="})
        if (Has(tight, name)) return true;
    for (const char *word : {"token", "bearer", "authorization", "passw", "passphrase", "pwd", "secret", "recovery", "cookie",
                             "credential", "session_id", "session-id", "sessionid", "session id", "session=", "session\"", "api_key",
                             "api-key", "apikey", "private_key", "private key", "slot_key", "device_code", "user_code", "sign-in code:",
                             "invite_code", "-----begin"})
        if (Has(folded, word)) return true;
    for (size_t at = folded.find("://"); at != std::string::npos; at = folded.find("://", at + 3)) { // a name and password inside a web address
        const size_t end = folded.find_first_of("/ \"'", at + 3), sign = folded.find('@', at + 3);
        if (sign != std::string::npos && (end == std::string::npos || sign < end)) return true;
    }
    for (size_t at = folded.find_first_of("?&"); at != std::string::npos; at = folded.find_first_of("?&", at + 1))
        for (const char *key : {"code=", "key=", "sig=", "signature=", "state=", "auth=", "sid=", "jwt=", "pass=", "pw=", "ticket="})
            if (folded.compare(at + 1, std::strlen(key), key) == 0) return true;
    return false;
}

// A long run of mixed letters and digits looks like a key. Hashes and match ids have one case, so they stay.
bool LooksLikeKey(std::string_view line) {
    size_t run = 0;
    bool lower = false, upper = false, digit = false;
    for (char c : line) {
        if (Digit(c) || Letter(c) || c == '-' || c == '_') {
            ++run;
            digit |= Digit(c);
            lower |= c >= 'a' && c <= 'z';
            upper |= c >= 'A' && c <= 'Z';
            if (run >= 32 && lower && upper && digit) return true;
        } else {
            run = 0;
            lower = upper = digit = false;
        }
    }
    return Has(line, "eyJ") && std::count(line.begin(), line.end(), '.') >= 2; // a JSON web token
}

bool HoldsToken(std::string_view line, const Prepared &secrets) {
    constexpr size_t part = 8;
    for (const auto &token : secrets.tokens) {
        if (Has(line, token)) return true;
        // A log line can end, or begin, in the middle of a token.
        if (token.size() >= 2 * part && (Has(line, std::string_view(token).substr(0, part)) ||
                                         Has(line, std::string_view(token).substr(token.size() - part))))
            return true;
    }
    return false;
}

size_t Slashes(std::string_view s, size_t at) {
    size_t n = 0;
    while (at + n < s.size() && Slash(s[at + n])) ++n;
    return n;
}

// Whether the folded text at `at` is this folder, with any mix and number of slashes between its parts.
bool IsFolder(std::string_view text, size_t at, std::string_view folder) {
    size_t i = 0;
    while (i < folder.size()) {
        const size_t want = Slashes(folder, i);
        if (want) {
            const size_t got = Slashes(text, at);
            if (!got) return i + want == folder.size();
            i += want;
            at += got;
        } else if (at < text.size() && text[at] == folder[i]) {
            ++at;
            ++i;
        } else {
            return false;
        }
    }
    return true;
}

bool PathStarts(std::string_view folded, size_t at, const Prepared &secrets) {
    const char c = folded[at];
    const bool edge = at == 0 || !Word(folded[at - 1]);
    if (edge && c >= 'a' && c <= 'z') { // C:\ and C:/, also as C%3A%5C
        if (folded.size() > at + 2 && folded[at + 1] == ':' && Slash(folded[at + 2])) return true;
        if (folded.compare(at + 1, 6, "%3a%5c") == 0 || folded.compare(at + 1, 6, "%3a%2f") == 0) return true;
    }
    if (c == '\\' && at + 2 < folded.size() && folded[at + 1] == '\\' && (at == 0 || folded[at - 1] != '\\')) return true; // \\server
    if (c == '/' && edge && at + 2 < folded.size() && folded[at + 1] == '/' && Word(folded[at + 2]) && (at == 0 || folded[at - 1] != ':')) return true; // //server
    if (c == '/' && edge)
        for (const char *root : {"/home/", "/users/", "/root/", "/mnt/", "/media/", "/c/"})
            if (folded.compare(at, std::strlen(root), root) == 0) return true;
    for (const auto &path : secrets.paths)
        if (path.size() >= 3 && IsFolder(folded, at, path)) return true;
    return false;
}

// "Sloppi64.exe" at the end of a path says which program or file it was, and nothing about the player.
size_t FileName(std::string_view folded) {
    size_t n = 0;
    while (n < folded.size() && (Digit(folded[n]) || Letter(folded[n]) || std::strchr("._-+", folded[n]))) ++n;
    const size_t dot = folded.substr(0, n).rfind('.');
    if (dot == std::string_view::npos || dot == 0) return 0;
    const auto type = folded.substr(dot + 1, n - dot - 1);
    for (const char *known : {"exe", "dll", "o2r", "otr", "log", "txt", "json", "cfg", "ini", "bin", "slrp", "krec", "cpp", "hpp", "inc",
                              "c", "h", "sav", "cache", "yml", "yaml", "png", "zip", "z64"})
        if (type == known) return n;
    return 0;
}

size_t Placeholder(std::string_view text) {
    for (std::string_view p : {kPath, kName, kAddress, kEmail, kLine})
        if (text.substr(0, p.size()) == p) return p.size();
    return 0;
}

// The length of 192.0.2.1 at `at`. What stands before it does not matter, unless it is part of the same number.
size_t Address4(std::string_view s, size_t at) {
    if (at && Digit(s[at - 1])) return 0;
    size_t i = at;
    for (int part = 0; part < 4; ++part) {
        size_t n = 0;
        while (n < 3 && i + n < s.size() && Digit(s[i + n])) ++n;
        if (!n || std::atoi(std::string(s.substr(i, n)).c_str()) > 255) return 0;
        i += n;
        if (part < 3) {
            if (i >= s.size() || s[i] != '.') return 0;
            ++i;
        }
    }
    return i == s.size() || !Digit(s[i]) ? i - at : 0;
}

size_t Address(std::string_view s, size_t at) {
    if (const size_t n = Address4(s, at)) return n;
    if (at && (Hex(s[at - 1]) || (s[at - 1] == ':' && (at == 1 || !Word(s[at - 2]) || Hex(s[at - 2]))))) return 0; // inside a run already looked at
    size_t n = 0, colons = 0, dashes = 0; // 2001:db8::1 and 00:00:5e:00:53:01
    bool twice = false;
    while (at + n < s.size() && (Hex(s[at + n]) || s[at + n] == ':' || s[at + n] == '-')) {
        colons += s[at + n] == ':';
        dashes += s[at + n] == '-';
        twice |= n && s[at + n] == ':' && s[at + n - 1] == ':';
        ++n;
    }
    if (at + n < s.size() && Word(s[at + n]) && colons < 3) return 0; // std::string
    if (n == 17 && (colons == 5 || dashes == 5)) return n;
    if (dashes || n <= 3 || colons < 2 || !(twice || colons >= 6)) return 0;
    if (at + n < s.size() && s[at + n] == '.') { // ::ffff:192.0.2.1
        const size_t last = s.rfind(':', at + n - 1) + 1;
        if (const size_t v4 = Address4(s, last)) n = last + v4 - at;
    }
    if (at + n < s.size() && s[at + n] == '%') // fe80::1%eth0
        for (++n; at + n < s.size() && Word(s[at + n]);) ++n;
    return n;
}

size_t Email(std::string_view s, size_t at) {
    auto local = [](char c) { return Word(c) || std::strchr("._%+-", c); };
    if (at && local(s[at - 1])) return 0;
    size_t i = at;
    while (i < s.size() && local(s[i])) ++i;
    if (i == at || i >= s.size() || s[i] != '@') return 0;
    const size_t host = ++i;
    size_t dot = 0;
    for (; i < s.size() && (Word(s[i]) || s[i] == '-' || s[i] == '.'); ++i)
        if (s[i] == '.' && i + 1 < s.size() && Letter(s[i + 1])) dot = i;
    return dot > host ? i - at : 0;
}

size_t Name(std::string_view folded, size_t at, const Prepared &secrets) {
    for (const auto &name : secrets.names) {
        const size_t end = at + name.text.size();
        if (folded.compare(at, name.text.size(), name.text) != 0) continue;
        if (name.whole && ((at && Word(folded[at - 1])) || (end < folded.size() && Word(folded[end])))) continue;
        return name.text.size();
    }
    return 0;
}

// Reads the original once from left to right, so a replacement is never looked at again.
void CleanWords(std::string_view text, std::string &out, const Prepared &secrets) {
    const std::string folded = Fold(text);
    for (size_t at = 0; at < text.size();) {
        size_t n = Placeholder(text.substr(at));
        if (n) {
            out += text.substr(at, n);
        } else if ((n = Email(text, at))) {
            out += kEmail;
        } else if ((n = Name(folded, at, secrets))) {
            out += kName;
        } else if ((n = Address(text, at))) {
            out += kAddress;
        } else {
            out += text[at];
            n = 1;
        }
        at += n;
    }
}

void CleanLine(std::string_view line, std::string &out, const Prepared &secrets) {
    const std::string folded = Fold(line);
    size_t start = 0;
    while (start < line.size() && !PathStarts(folded, start, secrets)) ++start;
    CleanWords(line.substr(0, start), out, secrets);
    if (start == line.size()) return;
    // Folder names can hold spaces and quotes, so nothing shows where a path ends. Only what follows the line's last slash
    // can be kept, and only if it is plainly a file.
    out += kPath;
    size_t last = start;
    for (size_t i = start; i < line.size(); ++i) {
        if (Slash(line[i])) last = i + 1;
        if (folded.compare(i, 3, "%5c") == 0 || folded.compare(i, 3, "%2f") == 0) last = i + 3;
    }
    if (last > start && FileName(std::string_view(folded).substr(last))) CleanWords(line.substr(last), out, secrets);
}

bool HoldsCredential(std::string_view line, const Prepared &secrets) {
    return NamesCredential(Fold(line)) || LooksLikeKey(line) || HoldsToken(line, secrets);
}

// Whether decoding a cleaned line shows something that cleaning would have removed. Encodings can be nested.
bool HidesPrivate(std::string line, const Prepared &secrets) {
    for (int round = 0; round < 6; ++round) {
        std::string plain = Decode(line);
        if (plain == line) return false;
        if (plain.find_first_of(std::string_view("\0\r\n", 3)) != std::string::npos || HoldsCredential(plain, secrets)) return true;
        std::string cleaned;
        CleanLine(plain, cleaned, secrets);
        if (cleaned != plain) return true;
        line = std::move(plain);
    }
    return true; // still encoded: not worth keeping
}

std::string CleanWith(std::string_view text, const Prepared &secrets) {
    std::string out;
    out.reserve(text.size());
    bool valueNext = false; // "Authorization:" can have its value on the next line
    bool key = false;       // between -----BEGIN and -----END
    for (size_t at = 0; at < text.size();) {
        size_t end = text.find('\n', at);
        const bool finished = end != std::string_view::npos;
        if (!finished) end = text.size();
        std::string_view line = text.substr(at, end - at);
        if (!line.empty() && line.back() == '\r') line.remove_suffix(1);
        const std::string folded = Fold(line);
        bool drop = valueNext && !line.empty() && line != kLine;
        if (line.empty() && valueNext) {
            drop = false;
        } else {
            valueNext = false;
        }
        if (Has(folded, "-----begin")) key = true;
        drop = drop || key;
        if (Has(folded, "-----end")) key = false;
        if (NamesCredential(folded) || NamesCredential(Fold(Decode(line)))) {
            const size_t tail = line.find_last_not_of(" \t\"'");
            valueNext = tail != std::string_view::npos && (line[tail] == ':' || line[tail] == '=');
            drop = true;
        }
        drop = drop || line.size() > kLongestLine || line.find('\0') != std::string_view::npos || HoldsCredential(line, secrets);
        std::string cleaned;
        if (!drop) CleanLine(line, cleaned, secrets);
        drop = drop || HidesPrivate(cleaned, secrets);
        if (drop) {
            out += kLine;
        } else {
            out += cleaned;
        }
        if (finished) out += '\n';
        at = end + 1;
    }
    return out;
}

// The lines an upload may hold. Between the fixed words there are only values that say nothing about a person:
//   #  a number          -12.5
//   %  a hash            up to 16 hex digits
//   @  a match id        0b0f4c1e-1111-4222-8333-944445555666, and .g2 for a rematch
//   {a|b}  one of these words
// A line with a name, an address, a path or any other text has no place here. Every format here is written by the game's netcode
// (netplay_gekko.cpp, rmgk_core_shim.cpp, sloppi_client.cpp, sloppi_adapter.cpp and the patches to the game's own files).
constexpr const char *kFormats[] = {
    "SSB64 NetGekko: H # in=% full=% rng=% bat=% ft=% it=% wp=% gr=% om=% inp=% jt=% cam=% var=% tr=# tp=# gs=#",
    "SSB64 NetGekko: VS session start local_player=# tick=#",
    "SSB64 NetGekko: the games differ in the menus",
    "SSB64 NetGekko: the games differ since tick # (from the start)",
    "SSB64 NetGekko: the games differ since tick # (not from the start)",
    "SSB64 NetGekko: start stage=# rules=# time=# stocks=# teams=# ratio=# items=%/% rate=# modes=#/#/#/# seed=%",
    "SSB64 NetGekko: start P# fighter=# costume=# shade=# team=# level=# handicap=# stocks=# damage=#",
    "SSB64 NetGekko: VS session stop tick=# stalls=# disconnected=#",
    "SSB64 NetGekko: online session start local_player=# ranked=#",
    "SSB64 NetGekko: online session end reason=# tick=# games=#",
    "SSB64 NetGekko: online menu phase tick=# games=#",
    "SSB64 NetGekko: online game # stage=# p0=#/# p1=#/#",
    "SSB64 NetGekko: starting netplay match stage=# players=# stocks=# time=#",
    "SSB64 NetGekko: match config applied stage=# seed=# p0=#/# p1=#/# stocks=# time=#",
    "SSB64 NetGekko: metadata refused: stage #, item rate #, time limit #",
    "SSB64 NetGekko: metadata refused: P# fighter # costume # shade # team # level # handicap #",
    "SSB64 NetGekko: GekkoNet frame 0 = tick #",
    "SSB64 NetGekko: GekkoNet frame 0 = tick # (rmgk core)",
    "SSB64 NetGekko: rollback mode R=# core={rmgk|legacy}",
    "SSB64 NetGekko: rollback window changes=#",
    "SSB64 NetGekko: rmgk held ticks=#",
    "SSB64 NetGekko: runahead frames=# ticks=# skipped=#",
    "SSB64 NetGekko: prediction window # at tick # (gs=#)",
    "SSB64 NetGekko: prediction held at 0 in GO (thread process alive, # calls)",
    "SSB64 NetGekko: waiting for opponent input (tick #, # stalled frames)",
    "SSB64 NetGekko: opponent disconnected at tick #; ending the match",
    "SSB64 NetGekko: host frame ms (avg of #): boundary # controller-read # gekko+rollback # sim # draw+wait #",
    "SSB64 NetGekko: task asked to break its loop during a resimulation at tick #",
    "SSB64 NetGekko: task asked to break its loop during runahead at tick #",
    "SSB64 NetGekko: session start FAILED; playing locally",
    "SSB64 Netplay: DESYNC at frame # (local % remote %)",
    "SSB64 Netplay: DESYNC at frame # (local % remote %) core=rmgk",
    "SSB64 Netplay: tick # full=% ping=#ms avg=#ms jitter=# ahead=#",
    "SSB64 Netplay: tick # full=% ping=#ms avg=#ms jitter=# ahead=# delay=# core=rmgk",
    "SSB64 Netplay: rollback tick # rollbacks=# resim_ticks=# refused_saves=# saves=# loads=# save_avg=#ms gekko_rollbacks=# gekko_avg=# "
    "gekko_max=# stalls=# desyncs=# ping=#ms sim_sent=# sim_dropped=# wall_ms=#",
    "SSB64 Netplay: rollback tick # rollbacks=# resim_ticks=# refused_saves=# saves=# loads=# save_avg=#ms gekko_rollbacks=# gekko_avg=# "
    "gekko_max=# stalls=# desyncs=# ping=#ms sim_sent=# sim_dropped=# wall_ms=# core=rmgk delay=# wait_ms=#",
    "SSB64 Netplay: session end rollbacks=# avg=# max=# stalls=# desyncs=# sim_sent=# sim_dropped=#",
    "SSB64 Netplay: session end rollbacks=# avg=# max=# stalls=# desyncs=# sim_sent=# sim_dropped=# core=rmgk delay=# wait_ms=#",
    "SSB64 Netplay: battle end stocks #-# damage #-#",
    "SSB64 Netplay: battle end stocks #-#-# damage #-#-#",
    "SSB64 Netplay: battle end stocks #-#-#-# damage #-#-#-#",
    "SSB64 Netplay: Remix toggles hash % (host %) {match|MISMATCH}",
    "SSB64 Netplay: toggle count differs (# here, # from host)",
    "SSB64 Netplay: lobby start: player # of #, UDP #, delay #, rollback #",
    "SSB64 Netplay: online CSS: player # of #, delay #, rollback #, ranked #",
    "SSB64 Netplay: online session ended (reason #)",
    "SSB64 Netplay: no online CSS session; starting the battle directly",
    "SSB64 Netplay: auto delay: avg ping #ms, window #, delay # -> #",
    "SSB64 Netplay: player # connected",
    "SSB64 Netplay: player # disconnected",
    "SSB64 Netplay: player # disconnected (rmgk core)",
    "SSB64 Netplay: session started",
    "SSB64 Netplay: session started (rmgk core)",
    "SSB64 Netplay: RMG-K core session start FAILED",
    "SSB64 Netplay: a player's game has not answered for # s at the start; treating it as a disconnect",
    "SSB64 Netplay: this player ended the wait for the other player",
    "SSB64 Netplay: nothing from the other player for # s while held; treating it as a disconnect",
    "SSB64 Netplay: spectate upload armed (# players, config # bytes, settings %)",
    "SSB64 Netplay: spectate upload done (# ticks)",
    "SSB64 Netplay: build id stamp=% rmgk=% exact=%",
    "SSB64 RMGK core: session up: seat # of #, delay #, prediction #",
    "SSB64 RMGK core: auto delay # -> # (worst avg ping # ms)",
    "SSB64 RMGK core: longest silence from a player # ms",
    "SSB64 RMGK core: delay 0 -> 1 (leaving gameplay)",
    "SSB64 RMGK core: waiting for another player at tick #",
    "SSB64 RMGK core: the wait ended after # ms at tick #",
    "SSB64 Sloppi: launching battle match=@ slot=# relayed=#",
    "SSB64 Sloppi: UDP relay fallback slot=#",
    "SSB64 Sloppi: UDP rendezvous timed out (12s)",
    "SSB64 Sloppi: direct UDP hole punch CONNECTED slot=#",
    "SSB64 Sloppi: direct UDP after all slot=#",
    "SSB64 Sloppi: direct to a port the server did not name slot=#",
    "SSB64 Sloppi: no replay for this match: its start could not be saved",
    "SSB64 Sloppi: spectate stream refused (version #, this game reads #)",
    "SSB64 Sloppi: the live match had ended before this upload",
    "SSB64: slow frame # took # ms (game logic # ms, render+present # ms: dl walk # ms, end frame # ms)",
    "(# lines left out)", // what KnownLines itself writes
};

// The length of the value of one kind at the start of `s`, or 0.
size_t Value(char kind, std::string_view s) {
    size_t n = 0;
    if (kind == '#') {
        if (!s.empty() && s[0] == '-') ++n;
        const size_t first = n;
        while (n < s.size() && Digit(s[n])) ++n;
        if (n == first || n - first > 13) return 0;
        if (n + 1 < s.size() && s[n] == '.' && Digit(s[n + 1])) {
            const size_t point = n++;
            while (n < s.size() && Digit(s[n])) ++n;
            if (n - point > 7) return 0;
        }
        return n;
    }
    if (kind == '%') {
        while (n < s.size() && Hex(s[n])) ++n;
        return n <= 16 ? n : 0;
    }
    for (; n < 36; ++n)
        if (n >= s.size() || (n == 8 || n == 13 || n == 18 || n == 23 ? s[n] != '-' : !Hex(s[n]))) return 0;
    if (s.substr(n, 2) == ".g") {
        size_t end = n + 2;
        while (end < s.size() && Digit(s[end])) ++end;
        if (end > n + 2 && end <= n + 6) n = end;
    }
    return n;
}

bool Matches(std::string_view line, std::string_view format) {
    size_t at = 0;
    for (size_t f = 0; f < format.size(); ++f) {
        const char c = format[f];
        size_t n = 0;
        if (c == '#' || c == '%' || c == '@') {
            n = Value(c, line.substr((std::min)(at, line.size())));
        } else if (c == '{') {
            const size_t end = format.find('}', f);
            for (size_t word = f + 1; word < end && !n;) {
                const size_t stop = (std::min)(format.find('|', word), end);
                const auto choice = format.substr(word, stop - word);
                if (line.substr((std::min)(at, line.size()), choice.size()) == choice) n = choice.size();
                word = stop + 1;
            }
            f = end;
        } else {
            n = at < line.size() && line[at] == c;
        }
        if (!n) return false;
        at += n;
    }
    return at == line.size();
}

bool Known(std::string_view line) {
    return std::any_of(std::begin(kFormats), std::end(kFormats), [&](const char *format) { return Matches(line, format); });
}

// The match settings in a replay, as match_start_capture writes them (netplay_gekko.cpp): numbers and switches only. Each part has a
// fixed length or its length in front of it, and nothing may follow the last one. Big-endian, unlike the rest of the file.
bool IsMatchConfig(const std::vector<uint8_t> &c, uint32_t build, size_t players) {
    size_t at = 0;
    bool ok = true;
    auto number = [&](int bytes) {
        uint32_t value = 0;
        for (; bytes; --bytes, ++at) {
            ok = ok && at < c.size();
            value = (value << 8) | (ok ? c[at] : 0u);
        }
        return value;
    };
    constexpr uint32_t magic = 0x504E5253, type = 2, metadata = 11 * 4 + 8 + 4 * 7 + 4; // SYNETPEER_METADATA_BYTES
    if (number(4) != magic || number(1) != type) return false;
    number(1); // version
    if (number(4) != build || number(2) != 0 || number(2) != metadata) return false; // the 0 is delay and rollback
    at += metadata;
    for (size_t i = 0; i < players; ++i) ok = ok && number(1) <= 1; // tap jump
    at += number(1);                                                // shared settings
    at += 2 * size_t(number(2)) + 8;                                // Remix toggles and their hash
    return ok && at == c.size();
}

// The program itself wrote this file: SLRP version 2, exactly as long as its header says (match_start.h).
bool IsReplay(std::string_view data) {
    const auto *bytes = reinterpret_cast<const uint8_t *>(data.data());
    MatchStart start;
    MatchState state;
    const size_t head = match_start_read("SLRP", kReplayVersion, bytes, data.size(), start);
    if (!head || start.players < 2 || data.size() - head < 4) return false;
    if (!match_state_read(&state, start.state.data(), uint32_t(start.state.size())) || !IsMatchConfig(start.config, start.build, size_t(start.players)))
        return false;
    uint32_t frames = 0;
    for (int i = 0; i < 4; ++i) frames |= uint32_t(bytes[head + i]) << (8 * i);
    return data.size() - head - 4 == size_t(frames) * 4 * size_t(start.players);
}

} // namespace

std::vector<std::string> KnownFormats() { return {std::begin(kFormats), std::end(kFormats)}; }

std::string KnownLines(std::string_view text) {
    std::string out;
    size_t left = 0;
    bool any = false;
    auto count = [&] {
        if (left) out += "(" + std::to_string(left) + " lines left out)\n";
        left = 0;
    };
    while (!text.empty()) {
        const size_t end = text.find('\n');
        std::string_view line = text.substr(0, end);
        text.remove_prefix(end == std::string_view::npos ? text.size() : end + 1);
        if (!line.empty() && line.back() == '\r') line.remove_suffix(1);
        if (!Known(line)) {
            ++left;
            continue;
        }
        count();
        any = any || line[0] != '(';
        out += line;
        out += '\n';
    }
    count();
    return any ? out : std::string();
}

std::string ForUpload(std::string_view text, const Private &secrets) { return KnownLines(Clean(text, secrets)); }

void Private::AddEnvironment(std::string_view key, const std::string &value) {
    if (value.empty()) return;
    const bool home = key == "USERPROFILE" || key == "HOME";
    if (home || key == "APPDATA" || key == "LOCALAPPDATA") paths.push_back(value);
    if (key == "USERNAME" || key == "USER" || key == "COMPUTERNAME") names.push_back(value);
    if (home) { // the folder is usually, but not always, called what the user is called
        const size_t end = value.find_last_not_of("\\/");
        if (end == std::string::npos) return;
        const size_t start = value.find_last_of("\\/", end);
        const std::string folder = value.substr(start == std::string::npos ? 0 : start + 1, end - (start == std::string::npos ? 0 : start + 1) + 1);
        if (folder.find(':') == std::string::npos) names.push_back(folder);
    }
}

Private FromEnvironment() {
    Private out;
    for (const char *key : {"USERPROFILE", "USERNAME", "COMPUTERNAME", "APPDATA", "LOCALAPPDATA", "HOME", "USER"}) {
#ifdef _WIN32
        // The narrow getenv loses letters that are not in the PC's code page.
        std::wstring value(32768, L'\0');
        value.resize(GetEnvironmentVariableW(Wide(key).c_str(), value.data(), (DWORD)value.size()));
        out.AddEnvironment(key, Narrow(value, CP_UTF8));
#endif
        if (const char *narrow = std::getenv(key)) out.AddEnvironment(key, narrow);
    }
    return out;
}

std::string Clean(std::string_view text, const Private &secrets) { return CleanWith(text, Prepare(secrets)); }

std::string CleanTail(std::string_view raw, bool cut, size_t limit, const Private &secrets) {
    if (cut) {
        const size_t first = raw.find('\n');
        raw.remove_prefix(first == std::string_view::npos ? raw.size() : first + 1);
    }
    raw = raw.substr(0, raw.rfind('\n') + 1); // npos + 1 is 0: no finished line
    std::string out = ForUpload(raw, secrets);
    if (out.size() > limit) out.erase(0, out.find('\n', out.size() - limit - 1) + 1);
    return out;
}

Sent SendUpload(const std::string &kind, const std::string &match_id, const std::string &raw, const Private &secrets,
                const std::function<bool()> &consent,
                const std::function<void(const std::string &, const std::string &)> &post) {
    if (!consent()) return Sent::NoConsent;
    const bool text = kind == "debug" || kind == "logtail";
    if (!text && kind != "replay") return Sent::Refused;
    if (match_id.find_first_not_of("0123456789abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ-_.") != std::string::npos) return Sent::Refused;
    if (raw.empty()) return Sent::Nothing;
    if (!text && !IsReplay(raw)) return Sent::Refused;
    const std::string content = text ? ForUpload(raw, secrets) : raw;
    if (content.empty()) return Sent::Nothing; // not one line the game is known to write
    if (text && ForUpload(content, secrets) != content) return Sent::Refused; // something is left that the rules would still remove

    std::string boundary = "----SloppiUploadBoundary7400";
    while (Has(content, boundary)) boundary += 'x';
    std::string body;
    if (!match_id.empty())
        body += "--" + boundary + "\r\nContent-Disposition: form-data; name=\"match_id\"\r\n\r\n" + match_id + "\r\n";
    body += "--" + boundary + "\r\nContent-Disposition: form-data; name=\"file\"; filename=\"" + kind +
            ".bin\"\r\nContent-Type: application/octet-stream\r\n\r\n" + content + "\r\n--" + boundary + "--\r\n";
    if (!consent()) return Sent::NoConsent;
    post("multipart/form-data; boundary=" + boundary, body);
    return Sent::Yes;
}

} // namespace netplay::sanitize
