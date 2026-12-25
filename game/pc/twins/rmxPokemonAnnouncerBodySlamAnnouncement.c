/* SRD twin of pc/units/t9-10/rmxPokemonAnnouncerBodySlamAnnouncement.c (callee twin, written by make_callee.py).
 * source-sha256-lf: ae2c812e519ef1b2509d59fe3aa435675ca6ebab11525157bc7d9244a52bfbf3
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// PokemonAnnouncer.body_slam_announcement_ (0x80510790) from src/remix/verified/rc_80510790_pokemonannouncer_body_slam_announcement.c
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
#ifdef PORT
#include <if/ifremixannouncerrules.h>
#include <sys/audio.h>
extern s32 rmxPokemonAnnouncerToggle(void);
extern u64 rmxPokemonAnnouncerMain(s32, s32, void *);
u64 srdBodySlamPick(s32 mode, s32 count, u32 call)
{
    return rmxPokemonAnnouncerMain(mode, count, ifRemixAnnouncerTablesGet((IFRemixAnnouncerCall)call));
}
void srdBodySlamPlay(u32 fgm) { syAudioPlayFGM(fgm); }
#endif
#include "rmx.h"
void rmxPokemonAnnouncerBodySlamAnnouncement(void) {
    union {
        u64 u;
        struct {
            u32 hi;
            u32 lo;
        } w;
    } ret;

    if (RMX_CF(0x80511104, s32 (*)(void), srd_fn_rmxPokemonAnnouncerToggle)() == 0) {
        ret.u = RMX_CF(0x80511184, u64 (*)(s32, s32, u32), srdBodySlamPick)(3, 1, RMX_DX(0x80511CB0U, rmxPokemonAnnouncerBodySlamCall));
        if (ret.w.hi == 0) {
            RMX_CF(0x800269C0, void (*)(u32), srdBodySlamPlay)(ret.w.lo);
        }
    }
}
