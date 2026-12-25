/* The native basketball fire flag lives in host item state. The announcer
 * tracks spent calls through the table's own policy and clip timers. */
#ifdef PORT
#include <it/itremix/itremixbasketball.h>
#include <if/ifremixannouncerrules.h>
#include <gm/gmcollision.h>
#define RMX_HIT_FOOD_POS() do { if (fp->joints[29] == NULL) return; gmCollisionGetFighterPartsWorldPosition(fp->joints[29], &pos); } while (0)
#define RMX_HIT_ITEM() ITStruct *ip = itGetStruct(victim_gobj)
#define RMX_HIT_KIND() ip->kind
#define RMX_HIT_FIRE() itRemixBasketballIsFire(victim_gobj)
#define RMX_HIT_HITLAG() fp->hitlag_mul = 2.0F
#define RMX_HIT_RECOIL() fp->motion_vars.flags.flag0
#define RMX_HIT_SHOULDER() fp->damage_colls[0].hitstatus
#define RMX_HIT_KIRBY() fp->damage_colls[3].hitstatus
#define RMX_HIT_CLANG() IFRemixAnnouncerTable *entry = ifRemixAnnouncerTablesGet(nIFRemixAnnouncerCallClang)
#define RMX_HIT_SPENT() ifRemixAnnouncerRulesIsSpent(entry)
#else
#define RMX_HIT_FOOD_POS() gmCollisionGetFighterPartsWorldPosition(*(DObj **)((u8 *)fp + 0x95C), &pos)
#define RMX_HIT_ITEM() u8 *ip = (u8 *)victim_gobj->user_data.p
#define RMX_HIT_KIND() *(s32 *)(ip + 0x0C)
#define RMX_HIT_FIRE() *(s32 *)(ip + 0x1D4)
#define RMX_HIT_HITLAG() *(u32 *)((u8 *)fp + 0x7A4) = 0x40000000U
#define RMX_HIT_RECOIL() *(s32 *)((u8 *)fp + 0x17C)
#define RMX_HIT_SHOULDER() *(s32 *)((u8 *)fp + 0x5BC)
#define RMX_HIT_KIRBY() *(s32 *)((u8 *)fp + 0x640)
#define RMX_HIT_CLANG() u8 *entry = (u8 *)0x80511B70
#define RMX_HIT_SPENT() entry[12]
#endif
