/* SRD twin of src/remix/callee/rmxMarinaDSPAirCollision.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 76163b0a0599289082dd69c018118fa27f4897bd08a08f38f74d328ab9f005db
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
#ifndef PORT  /* retyped unit: the N64 forms of its RMX_* macros */
#include "rmx_n64.h"
#endif
// SRD callee unit (make_callee.py): MarinaDSP.air_collision_ (0x80569D9C), rmxMarinaDSPAirCollision from src/remix/verified/marina_dsp_collision.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxMarinaDSPAirToGround srd_pull_rmxMarinaDSPAirCollision_rmxMarinaDSPAirToGround
#endif
#include <ft/fighter.h>
#include "rmx.h"
typedef struct RmxMarinaDSPEntry
{
    u16 status;
    u16 flags;
    u16 set_bit4;
    u16 pad;

} RmxMarinaDSPEntry;
#ifdef PORT
extern void *srd_home_dRmxMarinaDSPAirToGroundTable(void);
#else
extern const u16 dRmxMarinaDSPAirToGroundTable[];
#endif
void rmxMarinaDSPAirToGround(GObj *fighter_gobj) /* 0x80569e44 */
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    const RmxMarinaDSPEntry *entry;

    mpCommonSetFighterGround(fp);
#ifdef PORT
    const u16 *table = srd_home_dRmxMarinaDSPAirToGroundTable();
    const u16 *row = &table[4 * (fp->status_id - 261)];
    const RmxMarinaDSPEntry record = { row[0], row[1], row[2], row[3] };
    entry = &record;
#else
    entry = &((const RmxMarinaDSPEntry *)dRmxMarinaDSPAirToGroundTable)[fp->status_id - 261];
#endif
    ftMainSetStatus(fighter_gobj, entry->status, fighter_gobj->anim_frame, 1.0F, entry->flags);

    if (entry->set_bit4 != 0)
    {
        RMX_BS(u8, fp, 0x18C, 4, (fp->is_reflect = 1));
    }
}
void rmxMarinaDSPAirCollision(GObj *fighter_gobj) /* 0x80569d9c */
{
    mpCommonProcFighterLanding(fighter_gobj, rmxMarinaDSPAirToGround);
}
