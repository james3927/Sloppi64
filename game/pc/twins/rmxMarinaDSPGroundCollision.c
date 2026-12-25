/* SRD twin of src/remix/callee/rmxMarinaDSPGroundCollision.c (callee twin, written by make_callee.py).
 * source-sha256-lf: dac48913059e66a372e2f8d391b6cc27051e4cd236d841fc688fc14fcbb19f67
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
#ifndef PORT  /* retyped unit: the N64 forms of its RMX_* macros */
#include "rmx_n64.h"
#endif
// SRD callee unit (make_callee.py): MarinaDSP.ground_collision_ (0x80569D78), rmxMarinaDSPGroundCollision from src/remix/verified/marina_dsp_collision.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifdef PORT  /* pulled-in helpers: this twin's own copies, not BSR's nor another twin's */
#define rmxMarinaDSPGroundToAir srd_pull_rmxMarinaDSPGroundCollision_rmxMarinaDSPGroundToAir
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
extern void *srd_home_dRmxMarinaDSPGroundToAirTable(void);
#else
extern const u16 dRmxMarinaDSPGroundToAirTable[];
#endif
void rmxMarinaDSPGroundToAir(GObj *fighter_gobj) /* 0x80569dc0 */
{
    FTStruct *fp = ftGetStruct(fighter_gobj);
    const RmxMarinaDSPEntry *entry;

    mpCommonSetFighterAir(fp);
#ifdef PORT
    const u16 *table = srd_home_dRmxMarinaDSPGroundToAirTable();
    const u16 *row = &table[4 * (fp->status_id - 254)];
    const RmxMarinaDSPEntry record = { row[0], row[1], row[2], row[3] };
    entry = &record;
#else
    entry = &((const RmxMarinaDSPEntry *)dRmxMarinaDSPGroundToAirTable)[fp->status_id - 254];
#endif
    ftMainSetStatus(fighter_gobj, entry->status, fighter_gobj->anim_frame, 1.0F, entry->flags);
    ftPhysicsClampAirVelXMax(fp);

    if (entry->set_bit4 != 0)
    {
        RMX_BS(u8, fp, 0x18C, 4, (fp->is_reflect = 1));
    }
}
void rmxMarinaDSPGroundCollision(GObj *fighter_gobj) /* 0x80569d78 */
{
    mpCommonProcFighterOnEdge(fighter_gobj, rmxMarinaDSPGroundToAir);
}
