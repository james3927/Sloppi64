// The replays of the player's own online matches, kept on this PC. Nothing here sends anything or reads the uploads setting.
#pragma once

#include <cstdint>
#include <ctime>
#include <filesystem>
#include <string>

namespace netplay::keep {

struct Limits {
    size_t files = 200;
    uint64_t bytes = uint64_t(100) << 20;
};

// Writes `data` into `folder` as replay_<date>-<time>.slrp and answers its path, or an empty one if that failed. Then the oldest go, until
// what the game keeps there is within the limits. Only files that this function wrote are ever deleted, and only as long as they have
// the same name and content: kept.txt in the folder lists them. The newest one always stays.
std::filesystem::path Save(const std::filesystem::path &folder, const std::string &data, std::time_t now, const Limits &limits = {});

} // namespace netplay::keep
