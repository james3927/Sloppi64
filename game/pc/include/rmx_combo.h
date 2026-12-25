/* Native storage shared with ifremixcombometer.c (t9-combometer.patch).
 * Only the two temporary image maps and singles swap tables are local. */
#ifndef SRD_RMX_COMBO_H
#define SRD_RMX_COMBO_H

#include <stddef.h>
#include <if/ifremixcombometer.h>
#include <if/interface.h>
#include <gm/gmremixtoggle.h>
#include <lb/lbcommon.h>
#include <lb/lbreloc.h>
#include <sc/scmanager.h>
#include <sys/objman.h>
#include <sys/taskman.h>

extern IFRemixComboMeter *srdComboMeters(void);
/* The setup reads the position setting from word 1 of this menu entry. */
extern void *srd_home_rmxToggleDragonKingHudEntry(void);
extern s32 *srdComboColors(void);
extern u32 *srdComboTextTokens(void);
extern u32 srdComboDigit(u32 set, u32 digit);
extern void **srdComboFile(void);
extern IFRemixComboMeter **srdComboSlots(void);
extern void (*rmxComboRunProc(void))(GObj *);
extern void srdComboBindColors(u8 **text, u8 **number);
extern void *srd_home_rmxComboTeamOffsets(void);
extern void *srd_home_rmxToggleDragonKingHud(void);
extern void *srd_home_rmxVsRemixModeFlag(void);

/* objman gates the HUD queue with NORUN. HIDDEN alone only suppresses
 * rendering, including when the first HUD entry is a hidden meter. */
#define RMX_COMBO_HUD_FLAGS(gobj) (((GObj *)(gobj))->flags & GOBJ_FLAG_NORUN)

/* BSR looks up the victim's counters at draw time. It keeps the X
 * coordinate and GObj in separate fields and uses native-width pointers. */
#define RMX_COMBO_COUNTER(port) ((u8 *)&gSCManagerBattleState->players[(port) - 1])
#define RMX_COMBO_INIT_PLAYER(i) do { \
    IFRemixComboMeter *m = (IFRemixComboMeter *)cs[i]; \
    (void)match_info; \
    m->meter_gobj = NULL; \
    m->frame_buffer = 0; \
    m->fp = NULL; \
} while (0)
#define RMX_COMBO_NEXT() do { \
    ((IFRemixComboMeter *)combo_struct)->y_coord = y_coord; \
    combo_struct += sizeof(IFRemixComboMeter); \
} while (0)
#define RMX_COMBO_X(i) (x_coords == NULL ? 0 : x_coords[i])
#define RMX_COMBO_SWAP_TABLES() u32 *x_coord_table, srd_x[2], srd_ports[2]; u8 **combo_struct_table, *srd_entries[2]
#define RMX_COMBO_BUFFER() void *buf; u32 srd_file_id
#define RMX_COMBO_ENABLED() gmRemixToggle(combo_meter)
#define RMX_COMBO_SWAP_ENABLED() gmRemixToggle(1v1_combo_meter_swap)

/* Team order is red, blue, green, yellow. BSR retains the port colour
 * for invalid team bytes, including those of unused ports. */
static inline u32 srdComboTeam(s32 port)
{
    u32 team = gSCManagerBattleState->players[port].team;
    return team < 4 ? team : (port < 2 ? port : 5 - port);
}
#define RMX_COMBO_TEAM(i) srdComboTeam(i)
#define RMX_COMBO_BIND_COLORS() srdComboBindColors(text_map, num_map);
/* Relocation tokens cannot be incremented by a bitmap byte offset. */
#define RMX_COMBO_DIGIT(base, digit) srdComboDigit(base, digit)

#endif
