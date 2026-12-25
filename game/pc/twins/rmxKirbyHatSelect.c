/* SRD twin of src/remix/m6/rmxKirbyHatSelect.c (M6 seam twin, written by make_seam.py).
 * source-sha256-lf: 328a5d4a89e2c64a7665fa2b6030fa282a4ff3e098213460c783c6800bb11ff1
 * Class remix-seam: one O32 C function named like the BSR seam; PC binding: BSR's own seam of the same name. Checked by check_twins.py. */
// M6 seam unit (class C1): KirbyHats.kirby_hat_select_ (0x8058EFAC, 220 B), entered by j from ftManagerInitFighter
// (0x800D7E08) with the hat index in $t8, the fighter in $v1 and the spawn info in $t2. It maps the index through the
// table at 0x8058EF10; id 0x29 leaves for 0x8058E2C8; id 0x2A picks a hat (8 in scenes below 21 or 24, or 1P with
// no stock left; else a random one from 0x80018994(40) + 1), and every other id goes on: the result is looked up in
// 0x8058EEE4, 8 means "use the spawn info's hat", then it clears fp +0xAE0 and goes on at 0x800D7E10. The shim
// replays its words (the random call included: the RNG advances once, as in the game); this makes the store.
// index is the port. Retyped 12 Dec from the raw offset +0xAE0 to FTStruct passive_vars.kirby.copysamus_charge_level:
// retype_check.py shows the IDO object identical to the gated one.
#include <PR/ultratypes.h>
#include <ft/fighter.h>
#include "rmx.h"

#ifdef PORT
extern void *srd_home_rmxKirbyHatIdTable(void);
#else
extern u32 rmxKirbyHatIdTable[];   // 0x8058EF10, KirbyHats.spawn_with_hat (per port; 0x29 = the "???" hat)
#endif

void rmxKirbyHatSelect(u32 index, FTStruct *fp)
{
#ifdef PORT
    const s32 *hats = srd_home_rmxKirbyHatIdTable();
    if ((u32)hats[index] != 0x29)
#else
    if (rmxKirbyHatIdTable[index] != 0x29)          // 0x29 leaves without the store
#endif
    {
        fp->passive_vars.kirby.copysamus_charge_level = 0;
    }
}
