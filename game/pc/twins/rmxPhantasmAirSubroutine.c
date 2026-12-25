/* SRD twin of src/remix/callee/rmxPhantasmAirSubroutine.c (callee twin, written by make_callee.py).
 * source-sha256-lf: ccd7264997caf4c599ac877a903f8c686b50cb1c83a013be8c2605ef790443c8
 * Class remix-callee: the unit plus #include "rmx.h" and pc-m4's mechanical rules; PC binding: the unit's
 * function is renamed to BSR's port function by pc/bind/overrides.h. Regenerate; do not edit. */
#ifndef PORT  /* retyped unit: the N64 forms of its RMX_* macros */
#include "rmx_n64.h"
#endif
// SRD callee unit (make_callee.py): Phantasm.air_subroutine_ (0x8053F348), rmxPhantasmAirSubroutine from src/remix/verified/bulk167_falcophantasm.c.
// The routine and what it references (local headers inlined and pruned), otherwise unchanged; extract's
// proof shows its IDO object identical to the one in that file. Retype here (never in the twin) when
// make_callee.py twin lists blockers.
#ifndef _REMIX_FAMILY_TRANSLATE_BULK_BATCH1_H_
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
#include "rmx.h"
#endif /* _REMIX_FAMILY_TRANSLATE_BULK_BATCH1_H_ */
/* BSR's grounded interrupt buffers the entire controller halfword. N64
 * stores and tests its high byte. Update the shared slot on either path. */
#ifdef PORT
typedef u16 PhantasmButtons;
extern u16 *srdBsrFalcoButtonBuffer(void);
#define PHANTASM_BUFFER(fp) (&srdBsrFalcoButtonBuffer()[(fp)->player])
#define PHANTASM_PRESSED(fp) ((fp)->input.pl.button_tap)
#define PHANTASM_HIGH(bits) ((bits) >> 8)
void rmxPhantasmAirSubroutine(GObj *gobj)
{
    FTStruct *fp = ftGetStruct(gobj);
#else
typedef u8 PhantasmButtons;
extern u8 button_press_buffer[4];
#define PHANTASM_BUFFER(fp) (&button_press_buffer[(fp)->player])
#define PHANTASM_PRESSED(fp) RMX_IX(fp, 0x01BE, input.pl.button_tap, 1)
#define PHANTASM_HIGH(bits) (bits)
void rmxPhantasmAirSubroutine(GObj *gobj, void *arg1, FTStruct *fp, void *arg3)
{
#endif
    s32 phase = fp->motion_vars.flags.flag2;
    PhantasmButtons *buffer = PHANTASM_BUFFER(fp);
    PhantasmButtons pressed = PHANTASM_PRESSED(fp);
    PhantasmButtons previous = *buffer;
    u32 buttons;
    s32 kind;

    *buffer = pressed;
    buttons = PHANTASM_HIGH(pressed | previous);

    if (phase == 1)
    {
        RMX_BC(u8, fp, 0x018D, ~7, (fp->is_absorb = 0, fp->absorb_lr = 0, fp->is_goto_attack100 = 0, fp->is_fastfall = 0));
        *(u32 *)RMX_AT(fp, 0x0048, physics.vel_air.x) = 0;
        *(u32 *)RMX_AT(fp, 0x004C, physics.vel_air.y) = 0x42480000; /* 50.0F */
    }

    if (phase == 2)
    {
        goto freeze_y;
    }

    if (phase != 3)
    {
        goto check_end_move;
    }

    fp->physics.vel_air.x = 460.0F * (f32)fp->lr;
    if (buttons & 0x40)
    {
        fp->motion_vars.flags.flag2 = 4;
        goto end_move;
    }

freeze_y:
    *(u32 *)RMX_AT(fp, 0x004C, physics.vel_air.y) = *(u32 *)&fp->attr->gravity;

check_end_move:
    if (phase != 4)
    {
        goto slow_fall;
    }

end_move:
    fp->physics.vel_air.x = 30.0F * (f32)fp->lr;
    fp->motion_vars.flags.flag2 = 5;
    RMX_BC(u32, fp, 0x0A88, 0x80000000, fp->colanim.is_use_color1 = 0);
    ftParamClearAttackCollAll(gobj);

slow_fall:
    /* The original tests the entry phase, even after storing a new phase. */
    if (phase != 5)
    {
        return;
    }

    kind = fp->fkind;
    if ((kind == 8) || (kind == 0x30))
    {
        return;
    }

    fp->physics.vel_air.y = fp->physics.vel_air.y + 1.6015625F; /* 0x3FCD0000 */
}
