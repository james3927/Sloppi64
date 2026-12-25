/* The native KO helper must see the pre-hit percent. It owns the defeated
 * flag, reads live total HP, and returns only the damage still storable.
 * The ordinary stock write below the guarded N64 hooks publishes that cap. */
#ifdef PORT
#include <ft/ftremix/ftremixfields.h>
#include <ft/ftremix/ftremixhooks.h>
#include <it/itremix/itremixcloakingdevice.h>
#include <port_log.h>

#define RMX_PDMG_TEMP() fp->motion_vars.flags.flag0
#define RMX_PDMG_HIT() (*ftRemixFighterWord(fp, RMX_FP_HIT_DETECTION))
#define RMX_PDMG_CLOAK() itRemixCloakingDeviceIsCloaked(fp->player)
#define RMX_PDMG_BLOCK() \
    port_log("SSB64: cloak immunity — damage %d blocked on port %d (percent stays %d)\n", \
             damage, (int)fp->player, (int)fp->percent_damage); \
    percent_new = fp->percent_damage;
#define RMX_PDMG_STORE() fp->percent_damage += ftRemixStaminaStoredDamage(fp, percent_new - fp->percent_damage)
#else /* IDO */
#define RMX_PDMG_SCENE() (*(u8*)0x800A4AD0)
#define RMX_PDMG_MODE() (*(u8*)0x800A4D0B)
#define RMX_PDMG_WORD(fp, off) (*(s32*)((u8*)(fp) + (off)))
#define RMX_PDMG_TEMP() RMX_FP_WORD(fp, RMX_FP_TEMP_VAR_1)
#define RMX_PDMG_HIT() RMX_FP_WORD(fp, RMX_FP_HIT_DETECTION)
#define RMX_PDMG_CLOAK() rmxCloakingDeviceCloakedPlayers[fp->player]
#define RMX_PDMG_BLOCK() percent_new = fp->percent_damage;
#define RMX_PDMG_STORE() fp->percent_damage = percent_new
#endif
