/* Native storage for the two verified Kirby magic-hat parents. Only the
 * dispatch table and its registered extensions depend on ground vs air. */
#ifdef PORT
#include <ft/ftremix/ftremixfields.h>
#include <ft/ftremix/ftremixhooks.h>
#include <ft/ftremix/ftremixmagichatrules.h>
#include <ft/ftmanager.h>
#include "fighter_registry.h"
#include "../bind/homes.h"

/* Keep the provider's void * prototype intact. The donors' externs now
 * redeclare these local views, including the native four-port row. */
extern void *srd_home_rmxMagicHatOn(void);
extern void *srd_home_rmxMagicHatHistory(void);
extern void *srd_home_rmxMagicHatCharge(void);
static inline s32 (*srd_view_rmxMagicHatOn(void))[]
{
    return (s32 (*)[])srd_home_rmxMagicHatOn();
}
static inline s32 (*srd_view_rmxMagicHatHistory(void))[]
{
    return (s32 (*)[])srd_home_rmxMagicHatHistory();
}
static inline s8 (*srd_view_rmxMagicHatCharge(void))[][4]
{
    return (s8 (*)[][4])srd_home_rmxMagicHatCharge();
}
#undef rmxMagicHatOn
#undef rmxMagicHatHistory
#undef rmxMagicHatCharge
#define rmxMagicHatOn (*srd_view_rmxMagicHatOn())
#define rmxMagicHatHistory (*srd_view_rmxMagicHatHistory())
#define rmxMagicHatCharge (*srd_view_rmxMagicHatCharge())

extern void (*dFTKirbySpecialNStatusList[])(GObj *);
extern void (*dFTKirbySpecialAirNStatusList[])(GObj *);

static inline void srdKirbyCopyDispatch(GObj *fighter, s32 id, sb32 air)
{
    PortFTSpecialEnterFn handler;

    if (id >= 0 && id < nFTKindEnumCount)
    {
        (air ? dFTKirbySpecialAirNStatusList : dFTKirbySpecialNStatusList)[id](fighter);
        return;
    }
    handler = port_fighter_kirby_copy_handler(id, air);
    if (handler != NULL)
    {
        handler(fighter);
        return;
    }
    handler = port_fighter_special_handler(id, air ? PORT_FIGHTER_SPECIAL_AIR_N : PORT_FIGHTER_SPECIAL_N);
    if (handler != NULL)
    {
        port_kirby_set_copy_special_fkind(id);
        handler(fighter);
        port_kirby_set_copy_special_fkind(-1);
        return;
    }
    (air ? ftKirbySpecialAirNStartSetStatus : ftKirbySpecialNStartSetStatus)(fighter);
}

/* The host splits row metadata from the six rollback-owned charge rows. */
#define RMX_KH_AIR() srdKirbyCopyDispatch(fighter_gobj, rmxKirbyMagicHat(fp, fp), TRUE)
#define RMX_KH_AIR_ARGS() GObj *fighter_gobj
#define RMX_KH_AIR_COPY() a1fp->passive_vars.kirby.copy_id
#define RMX_KH_AIR_TABLE() extern void (*rmxKirbyAirNSPTable[])(GObj*)
#define RMX_KH_A_AMMO() (*ftRemixFighterWord(a1fp, 0xAE0))
#define RMX_KH_A_DONKEY() (*ftRemixFighterWord(a1fp, 0xAE8))
#define RMX_KH_A_FILL() *ftRemixFighterWord(a1fp, 0xAE0) = (*ftRemixFighterWord(a1fp, 0xAE0) & ~0xFFFF) | 0x14
#define RMX_KH_A_LOAD() rmxMagicHatCharge[picked_entry][a1fp->player]
#define RMX_KH_A_ON() ((unsigned)a1fp->player < GMCOMMON_PLAYERS_MAX && rmxMagicHatOn[a1fp->player])
#define RMX_KH_A_SLOT() (u8 *)&rmxMagicHatCharge[entry][a1fp->player]
#define RMX_KH_CHARGE_DECL() extern s8 rmxMagicHatCharge[][4]
#define RMX_KH_COPY() fp->passive_vars.kirby.copy_id
#define RMX_KH_END() entry >= FTREMIXMAGICHAT_CHARGE_SLOTS
#define RMX_KH_ENTRY() int entry
#define RMX_KH_GROUND() srdKirbyCopyDispatch(fighter_gobj, rmxKirbyMagicHat(fp), FALSE)
#define RMX_KH_G_AMMO() (*ftRemixFighterWord(fp, 0xAE0))
#define RMX_KH_G_DONKEY() (*ftRemixFighterWord(fp, 0xAE8))
#define RMX_KH_G_FILL() *ftRemixFighterWord(fp, 0xAE0) = (*ftRemixFighterWord(fp, 0xAE0) & ~0xFFFF) | 0x14
#define RMX_KH_G_LOAD() rmxMagicHatCharge[picked_entry][fp->player]
#define RMX_KH_G_ON() ((unsigned)fp->player < GMCOMMON_PLAYERS_MAX && rmxMagicHatOn[fp->player])
#define RMX_KH_G_SLOT() (u8 *)&rmxMagicHatCharge[entry][fp->player]
#define RMX_KH_INHALE_DECL()
#define RMX_KH_MATCH() entry == ftRemixMagicHatChargeSlot(last)
#define RMX_KH_MATCH_PICK() picked_entry == ftRemixMagicHatChargeSlot(id)
#define RMX_KH_MAX() ftRemixMagicHatChargeMax(entry)
#define RMX_KH_MODEL() ftRemixKirbyGetCopyTable()[id].copy_modelpart_id
#define RMX_KH_PICK() do { ftManagerSetupFilesAllKind(id); picked_entry = 0; } while (0)
#define RMX_KH_PICKED() int picked_entry
#define RMX_KH_PICK_END() picked_entry >= FTREMIXMAGICHAT_CHARGE_SLOTS
#define RMX_KH_ROLL() ftRemixMagicHatFighterFromRoll(syUtilsRandIntRange(RMX_TOTAL_HATS) + 1)
#define RMX_KH_SPARK() do { if (fp->joints[6] != NULL) { gmCollisionGetFighterPartsWorldPosition(fp->joints[6], &pos); efManagerSparkleWhiteScaleMakeEffect(&pos, 1.25F); } } while (0)
#define RMX_KH_START() entry = 0
#else
#define RMX_KH_AIR() rmxKirbyAirNSPTable[rmxKirbyMagicHat(fp, a1fp)](fighter_gobj, a1fp)
#define RMX_KH_AIR_ARGS() GObj *fighter_gobj, FTStruct *a1fp
#define RMX_KH_AIR_COPY() RMX_S32(a1fp, 0xADC)
#define RMX_KH_AIR_TABLE() extern void (*rmxKirbyAirNSPTable[])(GObj*, FTStruct*)
#define RMX_KH_A_AMMO() RMX_S32(a1fp, 0xAE0)
#define RMX_KH_A_DONKEY() RMX_S32(a1fp, 0xAE8)
#define RMX_KH_A_FILL() RMX_U16(a1fp, 0xAE2) = 0x14
#define RMX_KH_A_LOAD() *(s8*)((u8*)picked_entry + RMX_U8(a1fp, 0xD))
#define RMX_KH_A_ON() rmxMagicHatOn[RMX_U8(a1fp, 0xD)]
#define RMX_KH_A_SLOT() (u8*)entry + RMX_U8(a1fp, 0xD)
#define RMX_KH_CHARGE_DECL() extern RmxHatCharge rmxMagicHatCharge[]
#define RMX_KH_COPY() RMX_S32(fp, 0xADC)
#define RMX_KH_END() entry->id < 0
#define RMX_KH_ENTRY() RmxHatCharge *entry
#define RMX_KH_GROUND() rmxKirbyGroundNSPTable[rmxKirbyMagicHat(fp)](fighter_gobj)
#define RMX_KH_G_AMMO() RMX_S32(fp, 0xAE0)
#define RMX_KH_G_DONKEY() RMX_S32(fp, 0xAE8)
#define RMX_KH_G_FILL() RMX_U16(fp, 0xAE2) = 0x14
#define RMX_KH_G_LOAD() *(s8*)((u8*)picked_entry + RMX_U8(fp, 0xD))
#define RMX_KH_G_ON() rmxMagicHatOn[RMX_U8(fp, 0xD)]
#define RMX_KH_G_SLOT() (u8*)entry + RMX_U8(fp, 0xD)
#define RMX_KH_INHALE_DECL() extern RmxKirbyInhale rmxKirbyInhaleTable[]
#define RMX_KH_MATCH() entry->id == last
#define RMX_KH_MATCH_PICK() picked_entry->id == id
#define RMX_KH_MAX() entry->max
#define RMX_KH_MODEL() rmxKirbyInhaleTable[id].modelpart_id
#define RMX_KH_PICK() picked_entry = rmxMagicHatCharge
#define RMX_KH_PICKED() RmxHatCharge *picked_entry
#define RMX_KH_PICK_END() picked_entry->id < 0
#define RMX_KH_ROLL() rmxSpawnWithHatTable[syUtilsRandIntRange(RMX_TOTAL_HATS) + 1]
#define RMX_KH_SPARK() gmCollisionGetFighterPartsWorldPosition(*(DObj**)((u8*)fp + 0x900), &pos); efManagerSparkleWhiteScaleMakeEffect(&pos, 1.25F)
#define RMX_KH_START() entry = rmxMagicHatCharge
#endif
