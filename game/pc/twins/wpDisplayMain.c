/* SRD twin of src/remix/hook-parents/wpDisplayMain.c (written by make_twin.py).
 * source-sha256-lf: 1ce0053c5ddd8a37a947e72c7f33c92d78a7b19501cf42c6d556f0912e0a90c6
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_wpDisplayMain -> BSR's wpDisplayMain through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: wpDisplayMain (ovl3, 176 bytes; folds Hitbox.projectile_ and Hitbox.render_hitbox_plus_projectile_)
#include <wp/weapon.h>
#include "rmx.h"

extern void wpDisplayHitCollisions(GObj *weapon_gobj);
extern void wpDisplayMapCollisions(GObj *weapon_gobj);
extern void wpDisplayDrawNormal(void);
extern void wpDisplayDrawZBuffer(void);

extern u32 rmxToggleEntrySpecialModel[]; // Toggles.entry_special_model ([1] = 0 off, 1 hitbox, 2 hitbox+model, 3 ECB)

void rmxHP_wpDisplayMain(GObj *weapon_gobj, void (*proc_display)(GObj*))
{
    WPStruct *wp = wpGetStruct(weapon_gobj);
    u32 toggle;
    s32 display_mode;

    /* Hitbox.projectile_: maps Toggles.entry_special_model[1] (1, 2, 3, else 0) into wp->display_mode. */
    toggle = rmxToggleEntrySpecialModel[1];

    if (toggle == 1)
    {
        display_mode = 1;
    }
    else if (toggle == 2)
    {
        display_mode = 2;
    }
    else if (toggle == 3)
    {
        display_mode = 3;
    }
    else
    {
        display_mode = 0;
    }
    wp->display_mode = display_mode;

    if (display_mode == nDBDisplayModeMapCollision)
    {
        wpDisplayDrawNormal();

        proc_display(weapon_gobj);

        wpDisplayDrawZBuffer();

        wpDisplayMapCollisions(weapon_gobj);
    }
    else if ((rmxToggleEntrySpecialModel[1] == 2) || (display_mode == nDBDisplayModeMaster) || (wp->attack_coll.attack_state == nGMAttackStateOff))
    {
        wpDisplayDrawNormal();

        proc_display(weapon_gobj);

        wpDisplayDrawZBuffer();

        /* Hitbox.render_hitbox_plus_projectile_._hitbox: also draw hitboxes in hitbox+model mode (2). */
        if (rmxToggleEntrySpecialModel[1] == 2)
        {
            wpDisplayHitCollisions(weapon_gobj);
        }
    }
    else wpDisplayHitCollisions(weapon_gobj);
}
