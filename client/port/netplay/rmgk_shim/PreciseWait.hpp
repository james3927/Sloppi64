/* Sloppi64 (GPL-3) shim for RMG-K's RMG-Core header of the same name (port/netplay/rmgk_core_shim.cpp).
 * Declares only what rmgk_gekko.cpp uses; the definitions map onto Sloppi or are logged stubs. */
#ifndef SRD_RMGK_SHIM_PRECISEWAIT_HPP
#define SRD_RMGK_SHIM_PRECISEWAIT_HPP
#include "RmgkShimCommon.hpp"

#include <chrono>

namespace rmgk::timing
{
/* Sleep for `duration`, spinning the last `spin` of it (RMG-K's sleep-then-spin waiter). */
void PreciseWaitFor(std::chrono::microseconds duration, std::chrono::microseconds spin);
}

#endif
