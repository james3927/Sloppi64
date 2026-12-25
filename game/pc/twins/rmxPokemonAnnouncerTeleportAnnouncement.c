/* SRD twin of pc/units/t9-10/rmxPokemonAnnouncerTeleportAnnouncement.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 98dbc0e0e33a86d0289b47dc13f0d131326aecd597bd88eeefd0eb25f7d35656
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// PokemonAnnouncer.teleport_announcement_ (0x805105dc) from src/remix/verified/turbo_pokemon_teleport_announcement.c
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
extern u8 rmxPokemonAnnouncerTeleportCall[];
extern void RMX_XN(func_800269C0_275C0)(u16 sfx_id);
#endif
void rmxPokemonAnnouncerTeleportAnnouncement(void)
{
    if (rmxPokemonAnnouncerToggle() == 0)
    {
        union {
            u64 q;
            struct {
                u32 v0;
                u32 v1;
            } r;
        } res;

        res.q = rmxPokemonAnnouncerMain(3, 1, rmxPokemonAnnouncerTeleportCall);
        if (res.r.v0 == 0U)
        {
            func_800269C0_275C0((u16)res.r.v1);
        }
    }
}
