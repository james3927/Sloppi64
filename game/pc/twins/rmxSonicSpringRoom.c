/* SRD twin of src/remix/m6/rmxSonicSpringRoom.c (M6 seam twin, written by make_seam.py).
 * source-sha256-lf: 3f6ec9cacc5d707a16ebcb36bacf9d1154ed536e50ad6254e76c094bbc58d3fb
 * Class remix-seam: one O32 C function named like the BSR seam; PC binding: BSR's own seam of the same name. Checked by check_twins.py. */
// M6 seam unit (class C1): SonicUSP.change_spring_room_ (0x8056047C, 32 B), entered by jal from wpManagerMakeWeapon
// with the new weapon's GObj in $a0. No store: it gives the display room in $a2, 0xB when the weapon (gobj +0x84) is
// kind 0x20 (Sonic's spring), else 0xE. The shim checks the return value against the fragment's $a2 on every call.
// Retyped 12 Dec from raw offsets (gobj +0x84 user_data, +0xC kind) to GObj/WPStruct (the header said "owner fighter";
// it is the weapon): retype_check.py shows the IDO object identical to the gated one.
#include <PR/ultratypes.h>
#include <wp/weapon.h>
#include "rmx.h"

s32 rmxSonicSpringRoom(GObj *weapon_gobj)
{
    WPStruct *wp = wpGetStruct(weapon_gobj);

    if (wp->kind == 0x20)
    {
        return 0xB;
    }
    return 0xE;
}
