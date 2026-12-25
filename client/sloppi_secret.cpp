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
#else
// Only the Windows build has the online service.
namespace sloppi {
std::string SealSecret(const std::string &) { return {}; }
std::string OpenSecret(const std::string &) { return {}; }
bool NoteRefusals(const char *, const std::string &, const char *) { return false; }
bool NotedRefusals(const char *, std::string *note, const char *) { return note->clear(), true; }
void ForgetNotes(const char *, const std::string &, const std::string &) {}
} // namespace sloppi
#endif
