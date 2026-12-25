/* Sloppi64 (GPL-3) shim for RMG-K's RMG-Core header of the same name (port/netplay/rmgk_core_shim.cpp).
 * Declares only what rmgk_gekko.cpp uses; the definitions map onto Sloppi or are logged stubs. */
#ifndef SRD_RMGK_SHIM_ERROR_HPP
#define SRD_RMGK_SHIM_ERROR_HPP
#include "RmgkShimCommon.hpp"

void CoreSetError(std::string error);

#endif
