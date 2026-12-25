/* SRD twin of src/remix/m6/rmxKirbyInhaleStructTable.c (M6 seam twin, written by make_seam.py).
 * source-sha256-lf: 05b9dc02dee899064fab8b8bebc6415807b75e22742991cbf780a389804ecfd3
 * Class remix-seam: one O32 C function named like the BSR seam; PC binding: BSR's own seam of the same name. Checked by check_twins.py. */
// M6 seam unit (class C1): Character.setup.get_extended_inhale_struct_ (0x80497214, 28 B), entered by jal from
// ftManagerInitFighter. No store: it gives the address of the extended Kirby inhale struct table in $t9. The shim
// checks the return value against the fragment's $t9 on every call.
// Retyped 12 Dec from u8[] / void * to the decomp's FTKirbyCopy rows (0xC bytes: copy id/hat, star scale, star
// damage), so that BSR's twin indexes its own host-order table: retype_check.py shows the IDO object
// identical to the gated one.
#include <PR/ultratypes.h>
#include <ft/fighter.h>
#include "rmx.h"

extern FTKirbyCopy rmxKirbyInhaleTable[];   // Character.kirby_inhale_struct.table

FTKirbyCopy *rmxKirbyInhaleStructTable(void)
{
    return rmxKirbyInhaleTable + 0;   // row 0 (written with "+ 0" so that the twin has a mutation site)
}
