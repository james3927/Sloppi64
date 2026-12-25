/* Sloppi64 (GPL-3) shim for RMG-K's RMG-Core header of the same name (port/netplay/rmgk_core_shim.cpp).
 * Declares only what rmgk_gekko.cpp uses; the definitions map onto Sloppi or are logged stubs. */
#ifndef SRD_RMGK_SHIM_LIBRARY_HPP
#define SRD_RMGK_SHIM_LIBRARY_HPP
#include "RmgkShimCommon.hpp"

/* Where rmgk_gekko writes its Logs/ folder: Sloppi's log directory. */
std::filesystem::path CoreGetLibraryDirectory(void);

#endif
