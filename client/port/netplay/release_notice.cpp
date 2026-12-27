#ifdef SLOPPI_CURL // the Linux version with the online service: it brings OpenSSL

#include "release_notice.h"

#include <nlohmann/json.hpp>
#include <openssl/bn.h>
#include <openssl/core_names.h>
#include <openssl/ecdsa.h>
#include <openssl/evp.h>
#include <openssl/param_build.h>

#include <exception>
#include <memory>

namespace sloppi::notice {
namespace {

using nlohmann::json;

constexpr const char *kDomain = "Sloppi64 update 1\n"; /* signed in front of the text, so the key signs nothing else */
constexpr size_t kMaxVersion = 24, kMaxNotes = 600, kMaxFile = 4 * 1024 * 1024;
constexpr int kMaxNoteLines = 10;

template <class T, void (*Free)(T *)> struct Freed {
    void operator()(T *p) const { Free(p); }
};
template <class T, void (*Free)(T *)> using Owned = std::unique_ptr<T, Freed<T, Free>>;

bool Unhex(const std::string &text, size_t bytes, std::vector<unsigned char> *out) {
    if (text.size() != bytes * 2) return false;
    out->clear();
    for (size_t i = 0; i < text.size(); i += 2) {
        int value = 0;
        for (const char c : {text[i], text[i + 1]}) {
            const int digit = c >= '0' && c <= '9' ? c - '0' : c >= 'a' && c <= 'f' ? c - 'a' + 10 : -1;
            if (digit < 0) return false;
            value = value * 16 + digit;
        }
        out->push_back((unsigned char)value);
    }
    return true;
}

Owned<EVP_PKEY, EVP_PKEY_free> Key(const std::string &hex) {
    std::vector<unsigned char> point;
    if (!Unhex(hex, 64, &point)) return nullptr;
    point.insert(point.begin(), 0x04); /* both halves, not compressed */
    Owned<OSSL_PARAM_BLD, OSSL_PARAM_BLD_free> build(OSSL_PARAM_BLD_new());
    if (!build || !OSSL_PARAM_BLD_push_utf8_string(build.get(), OSSL_PKEY_PARAM_GROUP_NAME, "prime256v1", 0) ||
        !OSSL_PARAM_BLD_push_octet_string(build.get(), OSSL_PKEY_PARAM_PUB_KEY, point.data(), point.size())) return nullptr;
    Owned<OSSL_PARAM, OSSL_PARAM_free> params(OSSL_PARAM_BLD_to_param(build.get()));
    Owned<EVP_PKEY_CTX, EVP_PKEY_CTX_free> ctx(EVP_PKEY_CTX_new_from_name(nullptr, "EC", nullptr));
    EVP_PKEY *key = nullptr;
    if (!params || !ctx || EVP_PKEY_fromdata_init(ctx.get()) != 1 ||
        EVP_PKEY_fromdata(ctx.get(), &key, EVP_PKEY_PUBLIC_KEY, params.get()) != 1) return nullptr;
    return Owned<EVP_PKEY, EVP_PKEY_free>(key);
}

/* The file has r and s side by side; OpenSSL wants them in its own wrapping. */
std::vector<unsigned char> Wrapped(const std::vector<unsigned char> &raw) {
    Owned<ECDSA_SIG, ECDSA_SIG_free> sig(ECDSA_SIG_new());
    BIGNUM *r = BN_bin2bn(raw.data(), 32, nullptr), *s = BN_bin2bn(raw.data() + 32, 32, nullptr);
    if (!sig || !r || !s || ECDSA_SIG_set0(sig.get(), r, s) != 1) {
        BN_free(r);
        BN_free(s);
        return {};
    }
    const int size = i2d_ECDSA_SIG(sig.get(), nullptr);
    if (size <= 0) return {};
    std::vector<unsigned char> out((size_t)size);
    unsigned char *at = out.data();
    i2d_ECDSA_SIG(sig.get(), &at);
    return out;
}

bool Signed(const std::string &payload, const std::string &signature, const std::vector<std::string> &keys) {
    std::vector<unsigned char> raw;
    if (!Unhex(signature, 64, &raw)) return false;
    const std::vector<unsigned char> sig = Wrapped(raw);
    if (sig.empty()) return false;
    const std::string text = kDomain + payload;
    for (const std::string &hex : keys) {
        const auto key = Key(hex);
        Owned<EVP_MD_CTX, EVP_MD_CTX_free> ctx(EVP_MD_CTX_new());
        if (key && ctx && EVP_DigestVerifyInit(ctx.get(), nullptr, EVP_sha256(), nullptr, key.get()) == 1 &&
            EVP_DigestVerify(ctx.get(), sig.data(), sig.size(), (const unsigned char *)text.data(), text.size()) == 1) return true;
    }
    return false;
}

/* Printable ASCII and, for the notes, line breaks. Anything else is dropped. */
std::string Plain(const std::string &text, size_t max, int lines) {
    std::string out;
    for (const char c : text) {
        if (out.size() >= max) return out + "...";
        if (c == '\n') {
            if (--lines <= 0) return out;
            out += c;
        } else if (c >= 0x20 && c < 0x7F) {
            out += c;
        }
    }
    return out;
}

} // namespace

bool Read(const std::string &envelope, const std::vector<std::string> &keys, Release *out) {
    if (envelope.size() > kMaxFile) return false; /* before anything reads it: nobody has signed it yet */
    try {
        const json outer = json::parse(envelope);
        const std::string payload = outer.at("payload").get<std::string>();
        if (!Signed(payload, outer.at("signature").get<std::string>(), keys)) return false;
        const json j = json::parse(payload);
        const json &number = j.at("release");
        if (!number.is_number_unsigned() || number.get<uint64_t>() == 0 || number.get<uint64_t>() > 1000000) return false;
        Release r{number.get<uint64_t>(), Plain(j.at("version").get<std::string>(), kMaxVersion, 1),
                  Plain(j.at("notes").get<std::string>(), kMaxNotes, kMaxNoteLines)};
        if (r.version.empty()) return false;
        *out = r;
        return true;
    } catch (const std::exception &) { /* damaged, not our file, or no memory for it */
        return false;
    }
}

} // namespace sloppi::notice

#endif // SLOPPI_CURL
