#include "sloppi_secret.h"

#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#include <dpapi.h>
#include <wincrypt.h>
#include <vector>
#pragma comment(lib, "crypt32.lib")
#pragma comment(lib, "advapi32.lib")

namespace sloppi {

std::string SealSecret(const std::string &secret) {
    if (secret.empty()) return {};
    DATA_BLOB in{(DWORD)secret.size(), (BYTE *)secret.data()}, out{};
    if (!CryptProtectData(&in, L"Sloppi64 sign-in", nullptr, nullptr, nullptr, CRYPTPROTECT_UI_FORBIDDEN, &out)) return {};
    std::string text;
    DWORD size = 0;
    if (CryptBinaryToStringA(out.pbData, out.cbData, CRYPT_STRING_BASE64 | CRYPT_STRING_NOCRLF, nullptr, &size)) {
        text.resize(size);
        if (CryptBinaryToStringA(out.pbData, out.cbData, CRYPT_STRING_BASE64 | CRYPT_STRING_NOCRLF, text.data(), &size)) text.resize(size);
        else text.clear();
    }
    LocalFree(out.pbData);
    return text;
}

std::string OpenSecret(const std::string &sealed) {
    DWORD size = 0;
    if (sealed.empty() || !CryptStringToBinaryA(sealed.data(), (DWORD)sealed.size(), CRYPT_STRING_BASE64, nullptr, &size, nullptr, nullptr)) return {};
    std::string bytes(size, '\0');
    if (!CryptStringToBinaryA(sealed.data(), (DWORD)sealed.size(), CRYPT_STRING_BASE64, (BYTE *)bytes.data(), &size, nullptr, nullptr)) return {};
    DATA_BLOB in{size, (BYTE *)bytes.data()}, out{};
    if (!CryptUnprotectData(&in, nullptr, nullptr, nullptr, nullptr, CRYPTPROTECT_UI_FORBIDDEN, &out)) return {};
    std::string secret((const char *)out.pbData, out.cbData);
    SecureZeroMemory(out.pbData, out.cbData);
    LocalFree(out.pbData);
    return secret;
}


bool NoteRefusals(const char *key, const std::string &note, const char *name) {
    HKEY open = nullptr;
    const LSTATUS found = note.empty() ? RegOpenKeyExA(HKEY_CURRENT_USER, key, 0, KEY_SET_VALUE | KEY_QUERY_VALUE, &open)
                                       : RegCreateKeyExA(HKEY_CURRENT_USER, key, 0, nullptr, 0, KEY_SET_VALUE | KEY_QUERY_VALUE, nullptr, &open, nullptr);
    if (found != ERROR_SUCCESS) return note.empty() && found == ERROR_FILE_NOT_FOUND;
    const LSTATUS done = note.empty() ? RegDeleteValueA(open, name)
                                      : RegSetValueExA(open, name, 0, REG_BINARY, (const BYTE *)note.data(), (DWORD)note.size());
    const bool ok = (done == ERROR_SUCCESS || (note.empty() && done == ERROR_FILE_NOT_FOUND)) &&
                    RegFlushKey(open) == ERROR_SUCCESS; // on the disk now, like the settings file
    RegCloseKey(open);
    return ok;
}

bool NotedRefusals(const char *key, std::string *note, const char *name) {
    note->clear();
    for (int i = 0; i < 10; ++i) {
        DWORD size = 0;
        LSTATUS found = RegGetValueA(HKEY_CURRENT_USER, key, name, RRF_RT_REG_BINARY, nullptr, nullptr, &size);
        if (found == ERROR_FILE_NOT_FOUND) return true;
        if (found != ERROR_SUCCESS) return false;
        std::string text(size, '\0');
        found = RegGetValueA(HKEY_CURRENT_USER, key, name, RRF_RT_REG_BINARY, nullptr, text.data(), &size);
        if (found == ERROR_MORE_DATA || found == ERROR_FILE_NOT_FOUND) continue; // it changed in between
        if (found != ERROR_SUCCESS) return false;
        text.resize(size);
        *note = std::move(text);
        return !note->empty(); // an empty one is not ours
    }
    return false;
}

void ForgetNotes(const char *key, const std::string &start, const std::string &keep) {
    HKEY open = nullptr;
    if (RegOpenKeyExA(HKEY_CURRENT_USER, key, 0, KEY_SET_VALUE | KEY_QUERY_VALUE, &open) != ERROR_SUCCESS) return;
    std::vector<std::string> old;
    char name[256];
    for (DWORD i = 0; i < 10000; ++i) {
        DWORD size = sizeof(name);
        const LSTATUS got = RegEnumValueA(open, i, name, &size, nullptr, nullptr, nullptr, nullptr);
        if (got == ERROR_MORE_DATA) continue; // one with a longer name is not ours
        if (got != ERROR_SUCCESS) break;
        const std::string found(name, size);
        if (!found.compare(0, start.size(), start) && found != keep) old.push_back(found);
    }
    for (const auto &one : old) RegDeleteValueA(open, one.c_str());
    if (!old.empty()) RegFlushKey(open);
    RegCloseKey(open);
}

} // namespace sloppi
#elif defined(SLOPPI_CURL)
// Linux. No secret of the system protects the sign-in here: it stands in the settings file, which only the player can read (0600), and says
// itself that it is not encrypted. The notes are small files of their own in the player's state folder.
#include <cerrno>
#include <cstdlib>
#include <filesystem>
#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>

namespace sloppi {
namespace {

const std::string kPlain = "not-encrypted:";

// $XDG_STATE_HOME/Sloppi64, or ~/.local/state/Sloppi64. Empty if there is no such place.
std::filesystem::path NotesFolder(bool make) {
    const char *state = std::getenv("XDG_STATE_HOME"), *home = std::getenv("HOME");
    std::filesystem::path base = state && state[0] == '/' ? std::filesystem::path(state)
                                 : home && home[0] == '/' ? std::filesystem::path(home) / ".local/state"
                                                          : std::filesystem::path();
    if (base.empty()) return {};
    if (make) {
        std::error_code ec;
        std::filesystem::create_directories(base, ec);
        mkdir((base / "Sloppi64").c_str(), 0700); // it can be there already
    }
    return base / "Sloppi64";
}

// Names are made in sloppi_client.cpp from words, blanks and hashes. Anything else is not ours.
bool GoodName(const std::string &name) {
    return !name.empty() && name.size() < 200 && name.find('/') == std::string::npos && name[0] != '.' && name.find('\0') == std::string::npos;
}

bool OnDisk(const std::filesystem::path &folder) { // what was renamed or removed in it
    const int file = open(folder.c_str(), O_RDONLY | O_DIRECTORY | O_CLOEXEC);
    if (file < 0) return false;
    const bool ok = fsync(file) == 0 || errno == EINVAL; // EINVAL: this file system has no such thing
    close(file);
    return ok;
}

} // namespace

std::string SealSecret(const std::string &secret) { return secret.empty() ? std::string() : kPlain + secret; }

std::string OpenSecret(const std::string &sealed) {
    return sealed.compare(0, kPlain.size(), kPlain) ? std::string() : sealed.substr(kPlain.size());
}

bool NoteRefusals(const char *, const std::string &note, const char *name) {
    if (!GoodName(name)) return false;
    const std::filesystem::path folder = NotesFolder(!note.empty());
    if (folder.empty()) return false;
    if (note.empty()) {
        if (unlink((folder / name).c_str()) != 0) return errno == ENOENT;
        return OnDisk(folder);
    }
    const std::filesystem::path fresh = folder / (std::string(".new ") + name);
    const int file = open(fresh.c_str(), O_WRONLY | O_CREAT | O_TRUNC | O_CLOEXEC, 0600);
    if (file < 0) return false;
    size_t done = 0;
    while (done < note.size()) {
        const ssize_t wrote = write(file, note.data() + done, note.size() - done);
        if (wrote < 0 && errno == EINTR) continue;
        if (wrote <= 0) break;
        done += (size_t)wrote;
    }
    bool ok = done == note.size() && fsync(file) == 0;
    ok = close(file) == 0 && ok;
    if (!ok || rename(fresh.c_str(), (folder / name).c_str()) != 0) {
        unlink(fresh.c_str());
        return false;
    }
    return OnDisk(folder);
}

bool NotedRefusals(const char *, std::string *note, const char *name) {
    note->clear();
    const std::filesystem::path folder = NotesFolder(false);
    if (folder.empty() || !GoodName(name)) return false;
    const int file = open((folder / name).c_str(), O_RDONLY | O_CLOEXEC);
    if (file < 0) return errno == ENOENT;
    char part[4096];
    ssize_t got;
    while ((got = read(file, part, sizeof(part))) > 0 || (got < 0 && errno == EINTR)) {
        if (got > 0) note->append(part, (size_t)got);
    }
    close(file);
    if (got < 0) note->clear();
    return got == 0 && !note->empty(); // an empty one is not ours
}

void ForgetNotes(const char *, const std::string &start, const std::string &keep) {
    const std::filesystem::path folder = NotesFolder(false);
    if (folder.empty()) return;
    bool any = false;
    std::error_code ec;
    for (std::filesystem::directory_iterator one(folder, ec), end; !ec && one != end; one.increment(ec)) {
        const std::string name = one->path().filename().string();
        if (!name.compare(0, start.size(), start) && name != keep) any = unlink(one->path().c_str()) == 0 || any;
    }
    if (any) OnDisk(folder);
}

} // namespace sloppi
#else
// Without the online service.
namespace sloppi {
std::string SealSecret(const std::string &) { return {}; }
std::string OpenSecret(const std::string &) { return {}; }
bool NoteRefusals(const char *, const std::string &, const char *) { return false; }
bool NotedRefusals(const char *, std::string *note, const char *) { return note->clear(), true; }
void ForgetNotes(const char *, const std::string &, const std::string &) {}
} // namespace sloppi
#endif
