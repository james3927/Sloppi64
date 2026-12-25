/* Sloppi64 (GPL-3) shim for RMG-K's RMG-Core header of the same name (port/netplay/rmgk_core_shim.cpp).
 * Declares only what rmgk_gekko.cpp uses; the definitions map onto Sloppi or are logged stubs. */
#ifndef SRD_RMGK_SHIM_SETTINGS_HPP
#define SRD_RMGK_SHIM_SETTINGS_HPP
#include "RmgkShimCommon.hpp"

/* Only the IDs rmgk_gekko reads. Values come from env vars (see rmgk_core_shim.cpp), later from CVars. */
enum class SettingsID
{
    Invalid = 0,
    Rollback_PacingTrace,
    Rollback_StallDiagnostics,
    Rollback_VerboseStats,
    RaphnetInput_PollingMode,
    Input_PluggedIn,
    Input_DeviceType,
    Input_DeviceName,
};

bool CoreSettingsSectionExists(std::string section);
bool CoreSettingsGetBoolValue(SettingsID settingId, std::string section = "");
int CoreSettingsGetIntValue(SettingsID settingId, std::string section = "");
std::string CoreSettingsGetStringValue(SettingsID settingId, std::string section = "");

#endif
