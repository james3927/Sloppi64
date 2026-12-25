/* SRD twin of src/remix/m6/rmxPikaThunderSetOwner.c (M6 seam twin, written by make_seam.py).
 * source-sha256-lf: 4f85bb19e5128b5607b1bacfbdf2569c5f706c80125ca1a466e4269ab21d9630
 * Class remix-seam: one O32 C function named like the BSR seam; PC binding: BSR's own seam of the same name. Checked by check_twins.py. */
// M6 seam unit: PikaShared.get_thunder_playerstruct1_
// (0x8053E34C, 56 B), entered by `j` from wpManagerMakeWeapon 0x80165684 with the new weapon in $s0. It copies the
// thunder owner (the word at the caller's 0xDC(sp)) to weapon +0x7C and the character id of the thunder jolt's
// fighter (the FTStruct at 0x20(sp); Kirby and J Kirby give their copied power's id, fp +0xADC) to weapon +0x78.
// The shim passes the two frame words as arguments and replays the fragment for its registers and its `j` back.
// Retyped 12 Dec to the pointer-slot form: the fighter reads are FTStruct fields, and the
// two weapon words go through RMX_F with one value type per slot. On the N64 RMX_F is the raw 4-byte access (the owner
// pointer is a u32 there); on PC the binds below put the kind in the thunder jolt's weapon_vars power_kind (the
// storage pc-m4's raw_offsets uses for this family) and the owner in a pointer-sized side slot per weapon (BSR has no
// field for it). retype_check.py shows the IDO object identical to the gated one.
#include <PR/ultratypes.h>
#include <ft/fighter.h>
#include "rmx.h"

typedef s32 rmxWpKind;      // weapon +0x78: the thunder jolt's power kind
typedef void *rmxWpOwner;   // weapon +0x7C: the thunder owner (a pointer)

#ifdef PORT
extern s32 *srdWpJoltPowerKind(void *wp);
extern void **srdWpOwnerSlot(void *wp);
#define RMX_F_BIND_rmxWpKind_0x78(ptr) (*srdWpJoltPowerKind(ptr))
#define RMX_F_BIND_rmxWpOwner_0x7C(ptr) (*srdWpOwnerSlot(ptr))
#else
#define RMX_F(ptr, type, off) (*(type *)((u8 *)(ptr) + (off)))   // pc/include/rmx_n64.h's form
#endif

void rmxPikaThunderSetOwner(void *wp, void *thunder_owner, FTStruct *fp)
{
    s32 fkind = fp->fkind;

    RMX_F(wp, rmxWpOwner, 0x7C) = thunder_owner;

    if ((fkind == 0x8) || (fkind == 0x30))   // Character.id.KIRBY, Character.id.JKIRBY
    {
        fkind = fp->passive_vars.kirby.copy_id;
    }
    RMX_F(wp, rmxWpKind, 0x78) = fkind;
}
