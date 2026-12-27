/* remix_source.cpp - see remix_source.h. The builds without online play have no zip library and no network code: there it reads
 * the unpacked patch only. The replay page's engine gets finished game files and never asks, but the first-run window
 * is compiled into it too, so it has the three functions without anything behind them. */
#include "remix_source.h"

#ifdef __EMSCRIPTEN__
namespace remix_source {
bool CanDownload() { return false; }
std::string Load(const std::filesystem::path&, remix_patch::Bytes&) { return "This build makes no game files."; }
std::string Download(Source&) { return "This build makes no game files."; }
} // namespace remix_source
#else

#include <chrono>
#include <condition_variable>
#include <cstdlib>
#include <exception>
#include <functional>
#include <memory>
#include <mutex>
#include <thread>
#include <utility>

#ifdef SRD_NETPLAY
#include <zip.h>
#endif
#if defined(SRD_NETPLAY) && defined(SLOPPI_CURL)
#include "net_http.h"
#elif defined(SRD_NETPLAY) && defined(_WIN32)
namespace ssb64::enhancements { /* SloppiUpdater.cpp */
bool FetchFromGitHub(const wchar_t* path, unsigned waitMs, const std::function<bool(const char*, size_t)>& sink);
}
#endif

namespace remix_source {

using remix_patch::Bytes;

namespace {

[[maybe_unused]] constexpr const char* kZipPath = "/JSsixtyfour/smashremix/releases/download/2.0.1/smashremix2.0.1.zip";
[[maybe_unused]] constexpr const char* kInZip = "smashremix2.0.1/patches/smashremix2.0.1.xdelta";
constexpr size_t kPatchSize = 35204600;
constexpr const char* kPatchSha256 = "2e9a36ac89705327726c5693105db7240cad757ddf27cb44a62372987f5556da";

bool IsThePatch(const Bytes& d) { return d.size() == kPatchSize && remix_patch::Sha256(d) == kPatchSha256; }

/* The patch out of the zip; empty if it isn't in there or can't be unpacked. */
Bytes Unzip(const Bytes& zip) {
    Bytes out;
#ifdef SRD_NETPLAY
    zip_error_t error;
    zip_error_init(&error);
    zip_source_t* source = zip_source_buffer_create(zip.data(), zip.size(), 0, &error);
    zip_t* archive = source ? zip_open_from_source(source, ZIP_RDONLY, &error) : nullptr;
    zip_error_fini(&error);
    if (!archive) {
        if (source) zip_source_free(source);
        return out;
    }
    zip_stat_t stat;
    if (zip_stat(archive, kInZip, 0, &stat) == 0 && (stat.valid & ZIP_STAT_SIZE) && stat.size == kPatchSize) {
        if (zip_file_t* f = zip_fopen(archive, kInZip, 0)) {
            out.resize(kPatchSize);
            size_t at = 0;
            while (at < out.size()) {
                const zip_int64_t n = zip_fread(f, out.data() + at, out.size() - at);
                if (n <= 0) break;
                at += static_cast<size_t>(n);
            }
            if (at != out.size()) out.clear();
            zip_fclose(f);
        }
    }
    zip_discard(archive);
#else
    (void)zip;
#endif
    return out;
}

/* The release's zip from GitHub, over https and checked by the caller. False if it doesn't come whole. */
[[maybe_unused]] constexpr unsigned kStallMs = 15000;
bool Fetch(const std::function<bool(const char*, size_t)>& sink) {
#if defined(SRD_NETPLAY) && defined(SLOPPI_CURL)
    std::string base = "https://github.com";
#ifdef SLOPPI_UPDATE_TEST /* test builds only: remix_download_test.py serves the file on this PC */
    if (const char* port = std::getenv("SLOPPI_UPDATE_TEST_PORT")) base = std::string("http://127.0.0.1:") + port;
#endif
    const HttpResp r = HttpRequest(base, "GET", kZipPath, "", "", "", "", "", sink);
    return r.error.empty() && r.status == 200;
#elif defined(SRD_NETPLAY) && defined(_WIN32)
    const std::string path = kZipPath;
    return ssb64::enhancements::FetchFromGitHub(std::wstring(path.begin(), path.end()).c_str(), kStallMs, sink);
#else
    (void)sink;
    return false;
#endif
}

} // namespace

bool CanDownload() {
#if defined(SRD_NETPLAY) && (defined(SLOPPI_CURL) || defined(_WIN32))
    return true;
#else
    return false;
#endif
}

std::string Load(const std::filesystem::path& zipOrPatch, Bytes& patch) {
    Bytes d;
    if (remix_patch::ReadFile(zipOrPatch, d)) {
        if (d.size() > 1 && d[0] == 'P' && d[1] == 'K') d = Unzip(d);
        if (IsThePatch(d)) {
            patch = std::move(d);
            return {};
        }
    }
    return std::string("That file is not the Smash Remix patch. It must be ") + kZipName + " as the Smash Remix team released it, or " + kPatchName +
           " out of it.";
}

namespace {

/* What the thread that downloads holds. It may outlive the window: after a cancel nobody waits for a server that says nothing. */
struct Job {
    std::mutex mutex;
    std::condition_variable changed;
    bool done = false, whole = false;
    Bytes zip;                       /* the waiting side reads it only after `done` */
    std::atomic<bool> cancel{ false }, tooLong{ false }, noMemory{ false };
    std::atomic<size_t> got{ 0 };
};

void RunJob(Job& job) {
    bool whole = false;
    try {
        job.zip.reserve(kZipSize);
        whole = Fetch([&job](const char* data, size_t size) {
            if (job.cancel) return false;
            if (size > kZipSize - job.zip.size()) {
                job.tooLong = true;
                return false;
            }
            job.zip.insert(job.zip.end(), data, data + size);
            job.got = job.zip.size();
            return true;
        });
    } catch (const std::exception&) {
        job.noMemory = true;
    }
    const std::lock_guard<std::mutex> lock(job.mutex);
    job.whole = whole;
    job.done = true;
    job.changed.notify_all();
}

} // namespace

std::string Download(Source& source) {
    struct Flag { /* also when an exception passes */
        std::atomic<bool>& on;
        explicit Flag(std::atomic<bool>& flag) : on(flag) { on = true; }
        ~Flag() { on = false; }
    };
    source.got = 0;
    const Flag downloading(source.downloading);
    const auto job = std::make_shared<Job>();
    std::thread([job] { RunJob(*job); }).detach();
    {
        std::unique_lock<std::mutex> lock(job->mutex);
        while (!job->done && !source.cancel) {
            job->changed.wait_for(lock, std::chrono::milliseconds(50));
            source.got = job->got.load();
        }
    }
    if (source.cancel) {
        job->cancel = true;
        return "The download was cancelled. Nothing was kept.";
    }
    if (job->noMemory) return "There is not enough free memory for the download. Close other programs and try again.";
    if (!job->whole && !job->tooLong) {
        return "The download did not work. Is this PC online? The file may also have moved. You can try again, or get it yourself.";
    }
    Bytes d = job->tooLong ? Bytes() : Unzip(job->zip);
    if (!IsThePatch(d)) return "What came from GitHub is not the file that this version of the game knows. It was not used.";
    source.patch = std::move(d);
    return {};
}

} // namespace remix_source

#endif // __EMSCRIPTEN__
