/* SRD twin of src/remix/callee/rmxSonicDSPGroundMoveCollision.c (callee twin, written by make_callee.py).
 * source-sha256-lf: 44d985d96d603e676c27a3745c8c8cb4c7a8b62e36b770b04ce35e6e527de7dd
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
// SRD callee unit (make_callee.py): SonicDSP.ground_move_collision_ (0x80561204), rmxSonicDSPGroundMoveCollision from src/remix/verified/sonic_dsp_collision.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#include <ft/fighter.h>
#include "rmx.h"
extern void dRmxSonicDSPAirMoveInitial(GObj *fighter_gobj); RMX_XL(dRmxSonicDSPAirMoveInitial, ftRemixSonicDSPAirMoveSetStatus)
extern void dRmxSonicDSPGroundEndInitial(GObj *fighter_gobj); RMX_XL(dRmxSonicDSPGroundEndInitial, ftRemixSonicDSPGroundEndSetStatus)
#define RMX_FP_U16(fp, off) (*(u16*)((u8*)(fp) + (off)))
void rmxSonicDSPGroundMoveCollision(GObj *fighter_gobj) /* 0x80561204 */
{
    FTStruct *fp;
    u32 wall;

    if (mpCommonProcFighterOnFloor(fighter_gobj, dRmxSonicDSPAirMoveInitial) != FALSE)
    {
        fp = ftGetStruct(fighter_gobj);
        wall = RMX_AM(RMX_FP_U16, fp, 0xCC, coll_data.mask_prev);

        if (fp->lr >= 0)
        {
            wall &= 0x1;
        }
        else wall &= 0x20;

        if (wall != 0)
        {
            dRmxSonicDSPGroundEndInitial(fighter_gobj);
        }
    }
}
