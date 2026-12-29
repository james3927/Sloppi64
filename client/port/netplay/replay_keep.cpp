#include "replay_keep.h"

#include <algorithm>
#include <cstdio>
#include <fstream>
#include <iterator>
#include <sstream>
#include <system_error>
#include <vector>

namespace netplay::keep {
namespace {
namespace fs = std::filesystem;
constexpr const char *kList = "kept.txt";
constexpr const char *kAbout = "# The replays that Sloppi64 keeps here. It deletes only these, the oldest first. Copy or rename one to keep it for good.\n";

struct Kept {
    std::string name;
    uint64_t size = 0, sum = 0;
};

uint64_t Sum(const std::string &data) {
    uint64_t h = 14695981039346656037ull;
    for (const char c : data) h = (h ^ (unsigned char)c) * 1099511628211ull;
    return h;
}

// Only names that Save makes, so that a line in the list can't lead out of the folder.
bool IsOurs(const std::string &name) {
    return name.size() >= 29 && name.size() <= 32 && name.compare(0, 7, "replay_") == 0 && name.compare(name.size() - 5, 5, ".slrp") == 0 &&
           name.find_first_not_of("0123456789-", 7) == name.size() - 5;
}

std::string Line(const Kept &k) {
    char text[96];
    std::snprintf(text, sizeof(text), "%s %llu %016llx\n", k.name.c_str(), (unsigned long long)k.size, (unsigned long long)k.sum);
    return text;
}

// The files of the list that are still there under their name and size, the oldest first.
std::vector<Kept> Read(const fs::path &folder, bool &changed) {
    std::vector<Kept> list;
    std::ifstream in(folder / kList);
    for (std::string line; std::getline(in, line);) {
        if (line.empty() || line[0] == '#') continue;
        std::istringstream parts(line);
        Kept k;
        std::error_code error;
        if (!(parts >> k.name >> k.size >> std::hex >> k.sum) || !IsOurs(k.name) ||
            fs::symlink_status(folder / k.name, error).type() != fs::file_type::regular || fs::file_size(folder / k.name, error) != k.size || error) {
            changed = true; // deleted, renamed or replaced by the player: none of ours any more
            continue;
        }
        list.push_back(std::move(k));
    }
    return list;
}

// A file that can't be read says nothing: another program may hold it just now.
enum class Content { Same, Other, Unreadable };

Content Compare(const fs::path &path, uint64_t sum) {
    std::ifstream in(path, std::ios::binary);
    if (!in.is_open()) return Content::Unreadable;
    const std::string data((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
    if (in.bad()) return Content::Unreadable;
    return Sum(data) == sum ? Content::Same : Content::Other;
}

void Trim(const fs::path &folder, const Limits &limits) {
    bool changed = false;
    std::vector<Kept> list = Read(folder, changed), stay;
    uint64_t bytes = 0;
    for (const Kept &k : list) bytes += k.size;
    size_t files = list.size();
    for (size_t i = 0; i < list.size(); ++i) {
        const Kept &k = list[i];
        if ((files <= limits.files && bytes <= limits.bytes) || i + 1 == list.size()) {
            stay.push_back(k);
            continue;
        }
        std::error_code error;
        const Content content = Compare(folder / k.name, k.sum);
        if (content == Content::Unreadable || (content == Content::Same && !fs::remove(folder / k.name, error) && error)) {
            stay.push_back(k); // in use: the next match tries again
            continue;
        }
        --files;
        bytes -= k.size;
        changed = true;
    }
    if (!changed) return;
    const fs::path fresh = folder / "kept.new";
    std::ofstream out(fresh, std::ios::binary | std::ios::trunc);
    out << kAbout;
    for (const Kept &k : stay) out << Line(k);
    out.close();
    std::error_code error;
    if (out) fs::rename(fresh, folder / kList, error);
}

// Never writes over a file: two copies of the game can end a match in the same second.
FILE *Create(const fs::path &path) {
#ifdef _WIN32
    return _wfopen(path.c_str(), L"wbx");
#else
    return std::fopen(path.c_str(), "wbx");
#endif
}
} // namespace

std::filesystem::path Save(const std::filesystem::path &folder, const std::string &data, std::time_t now, const Limits &limits) {
    if (data.empty()) return {};
    std::error_code error;
    fs::create_directories(folder, error);
    std::tm local{};
#ifdef _WIN32
    if (localtime_s(&local, &now) != 0) return {};
#else
    if (!localtime_r(&now, &local)) return {};
#endif
    char when[40];
    if (!std::strftime(when, sizeof(when), "replay_%Y-%m-%d-%H%M%S", &local)) return {};
    fs::path path;
    FILE *out = nullptr;
    for (int n = 1; n < 100 && !out; ++n) {
        path = folder / (std::string(when) + (n > 1 ? "-" + std::to_string(n) : "") + ".slrp");
        out = Create(path);
        if (!out && !fs::exists(path, error)) return {}; // not taken, but not to be made either
    }
    if (!out) return {};
    const bool whole = std::fwrite(data.data(), 1, data.size(), out) == data.size();
    if (std::fclose(out) != 0 || !whole) {
        fs::remove(path, error); // a full disk: no half replay
        return {};
    }
    const bool first = !fs::exists(folder / kList, error);
    std::ofstream list(folder / kList, std::ios::binary | std::ios::app);
    list << (first ? std::string(kAbout) : std::string()) + Line({path.filename().string(), data.size(), Sum(data)});
    list.close();
    Trim(folder, limits);
    return path;
}

} // namespace netplay::keep
