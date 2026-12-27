// Sloppi64 rig build (SRD_NO_NET=ON, pc/patches/battleship-remix/0001): no-op replacements for BSR's
// port/enhancements/{Updater,DiscordRichPresence,ShaderDownloader}.cpp, which the patched CMakeLists leaves out.
// Architecture our notes §6.1: rig builds have no discord-rpc, updater or shader
// downloader. Every query reports "nothing happening", so the menus and the start-up update popup stay inert and no
// process is spawned and no network call is made.
// The online builds are the exception: port/enhancements/SloppiUpdater.cpp provides the updater functions on Windows, and
// port/netplay/release_notice_ui.cpp on Linux.
#include "enhancements/enhancements.h"

namespace ssb64 {
namespace enhancements {

void UpdateDiscordPresence(const char*, const char*) {}
void TickDiscordPresence() {}

#if !(defined(SRD_NETPLAY) && (defined(_WIN32) || defined(SLOPPI_CURL)))
void CheckForUpdatesAsync(bool) {}
void StartGameUpdate() {}
bool IsUpdateAvailable() { return false; }
bool DidUpdateCheckFail() { return false; }
bool IsDownloading() { return false; }
bool IsDownloadComplete() { return false; }
bool IsCheckingForUpdates() { return false; }
std::string GetUpdateStatus() { return "updater disabled (SRD rig build)"; }
std::string GetDownloadStatus() { return ""; }
std::string GetLatestVersion() { return ""; }
bool CanRestartAfterUpdate() { return false; }
void RestartAfterUpdate() {}
bool IsNewerReleaseOut() { return false; }
bool MayShowUpdatePrompt() { return false; }
void TakePadsForUpdatePrompt(bool) {}
unsigned TakeUpdatePromptButtons() { return 0; }
std::string GetUpdateNotes() { return ""; }
std::string GetInstalledVersion() { return "dev"; }
std::string GetUpdateNotice() { return ""; }
bool UpdateNeedsRom() { return false; }
void CancelGameUpdate() {}
void OpenDownloadPage() {}
bool FinishUpdateAtStart() { return false; }
#endif

void FetchShaderPackCatalogAsync() {}
void InstallSelectedShaderPackAsync(const std::vector<std::string>&) {}
void CancelShaderPackFlow() {}
ShaderPackPhase GetShaderPackPhase() { return ShaderPackPhase::Idle; }
std::vector<ShaderPackCandidate> GetShaderPackCandidates() { return {}; }
std::string GetShaderPackStatus() { return "shader downloader disabled (SRD rig build)"; }
int GetShaderPackInstalledCount() { return 0; }
bool IsShaderPackDownloadInProgress() { return false; }
bool IsShaderPackDownloadComplete() { return false; }

} // namespace enhancements
} // namespace ssb64

#if !(defined(SRD_NETPLAY) && (defined(_WIN32) || defined(SLOPPI_CURL)))
extern "C" void port_update_prompt_filter(int, unsigned short*, signed char*, signed char*) {}
#endif
