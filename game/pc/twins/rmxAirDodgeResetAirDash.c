/* SRD twin of src/remix/m6/rmxAirDodgeResetAirDash.c (M6 seam twin, written by make_seam.py).
 * source-sha256-lf: 6cbba61ff638f6fcce0fc6e5b84012a99f379f56883f0cb4ec25fc01992642cd
 * Class remix-seam: one O32 C function named like the BSR seam; PC binding: BSR's own seam of the same name. Checked by check_twins.py. */
// M6 seam unit (class C1): AirDodge.reset_air_dash_initial_ (0x80512458, 32 B), entered from ftManagerInitFighter with
// the player index (a byte offset) in $t0; returns by jr $t4. It clears that player's byte in
// AirDodge.air_dash_player_port_array.
#include <PR/ultratypes.h>
#include "rmx.h"

extern u8 rmxAirDodgeAirDashPortArray[];   // AirDodge.air_dash_player_port_array

void rmxAirDodgeResetAirDash(s32 index)
{
    rmxAirDodgeAirDashPortArray[index] = 0;
}
