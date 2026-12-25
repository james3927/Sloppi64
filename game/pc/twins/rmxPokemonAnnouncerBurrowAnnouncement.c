/* SRD twin of pc/units/t9-10/rmxPokemonAnnouncerBurrowAnnouncement.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 775ecbc84a0253b87ef0430f95aa63f4d2c2f4c83dfffa909323d227b26cf5d0
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// PokemonAnnouncer.burrow_announcement_ (0x80510658) from src/remix/verified/turbo_pokemon_burrow_announcement.c
#ifndef PORT
#include "rmx_n64.h"
#endif
#ifndef _REMIX_FAMILY_TRANSLATE_BULK_BATCH2_H_
#include <ft/fighter.h>
#include <ft/fttypes.h>
#include <ft/ftphysics.h>
#include <ft/ftmain.h>
#include <ft/ftdef.h>
#include <ft/ftparam.h>
#include <ft/ftcommon.h>
#include <ft/ftcommon/ftcommonfunctions.h>
#include <ft/ftanimend.h>
#include <it/item.h>
#include <it/ittypes.h>
#include <it/itmain.h>
#include <mp/mpcommon.h>
#include <mp/mpdef.h>
#include <PR/os.h>
#include <PR/gu.h>
#endif /* _REMIX_FAMILY_TRANSLATE_BULK_BATCH2_H_ */
extern s32 rmxPokemonAnnouncerToggle(void);
extern u64 rmxPokemonAnnouncerMain(s32 type, s32 count, void *table);
#include "rmx.h"
#ifdef PORT
#include <if/ifremixannouncerrules.h>
#include <sys/audio.h>
/* Preserve BSR's sound player allocation and rollback resimulation guard. */
#define func_800269C0_275C0(fgm) syAudioPlayFGM(fgm)
#else
extern u8 rmxPokemonAnnouncerBurrowCall[];
extern u8 rmxPokemonAnnouncerDigMatchHistory[];
extern void RMX_XN(func_800269C0_275C0)(u16 sfx_id);
#endif
void rmxPokemonAnnouncerBurrowAnnouncement(GObj *fighter_gobj)
{
    if (rmxPokemonAnnouncerToggle() == 0)
    {
        u32 port = *(RMX_AT(ftGetStruct(fighter_gobj), 0x0D, player));
        u32 mask = 1U << port;
        s32 count;
        union {
            u64 q;
            struct {
                u32 v0;
                u32 v1;
            } r;
        } res;

        if (mask != 0U)
        {
            count = 3;
        }
        else
        {
            rmxPokemonAnnouncerDigMatchHistory[0] = (u8)(rmxPokemonAnnouncerDigMatchHistory[0] | (u8)mask);
            count = 1;
        }

        res.q = rmxPokemonAnnouncerMain(3, count, rmxPokemonAnnouncerBurrowCall);
        if (res.r.v0 == 0U)
        {
            func_800269C0_275C0((u16)res.r.v1);
        }
    }
}
