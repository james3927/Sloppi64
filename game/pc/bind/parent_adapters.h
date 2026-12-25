/* Included once by homes.c. Only selected overrides have a corresponding twin
 * at link time, including when M4 builds a single mutant in isolation. */
#if defined(SRD_OVERRIDE_lbParticleMakeCommon) || defined(SRD_OVERRIDE_lbParticleMakeScriptID)
struct LBParticle;

/* lbRemixGfxPrepareEffect and lbRemixGfxSetNextEffect queue a script ID.
 * The verified loaders expect the effect ID in that same one-shot slot.
 * Convert it only on entry. Both twins clear it before calling any host code
 * that can create another particle. Slot 8 has no script and BSR skips it. */
static void srdRestoreEffectID(void)
{
    int32_t *pending = srd_home_rmxCurrentGfxId();
    if (*pending != 0)
    {
        uint32_t slot = (uint32_t)*pending - 0x77U;
        if (slot >= 33 || slot == 8)
        {
            fprintf(stderr, "Unexpected Remix particle script ID %d\n", (int)*pending);
            abort();
        }
        *pending = 0x5C + slot;
    }
}
#endif

#ifdef SRD_OVERRIDE_lbParticleMakeCommon
extern struct LBParticle *srd_twin_lbParticleMakeCommon(int32_t, int32_t);
struct LBParticle *lbParticleMakeCommon(int32_t bank, int32_t script)
{
    srdRestoreEffectID();
    return srd_twin_lbParticleMakeCommon(bank, script);
}
#endif

#ifdef SRD_OVERRIDE_lbParticleMakeScriptID
extern struct LBParticle *srd_twin_lbParticleMakeScriptID(int32_t, int32_t);
struct LBParticle *lbParticleMakeScriptID(int32_t bank, int32_t script)
{
    srdRestoreEffectID();
    return srd_twin_lbParticleMakeScriptID(bank, script);
}
#endif

#ifdef SRD_OVERRIDE_ftParamCheckSetColAnimID
/* ftparam.c loads the native extension lazily. Preserve its failed-load and
 * out-of-range return before the twin looks up either descriptor. */
struct GMColAnim;
extern int32_t gmRemixColScriptsEnsureLoaded(void);
extern int32_t dGMColScriptsDescsNum;
extern int32_t srd_twin_ftParamCheckSetColAnimID(struct GMColAnim *, int32_t, int32_t);
int32_t ftParamCheckSetColAnimID(struct GMColAnim *anim, int32_t id, int32_t length)
{
    if (id >= 0x56)
    {
        gmRemixColScriptsEnsureLoaded();
    }
    if (id < 0 || id >= dGMColScriptsDescsNum)
    {
        return 0;
    }
    return srd_twin_ftParamCheckSetColAnimID(anim, id, length);
}
#endif

#ifdef SRD_OVERRIDE_ifCommonTimerProcDisplay
extern _Bool port_enhancement_is_hud_disabled(void);
extern void srd_twin_ifCommonTimerProcDisplay(GObj *);
void ifCommonTimerProcDisplay(GObj *gobj)
{
    if (!port_enhancement_is_hud_disabled())
    {
        srd_twin_ifCommonTimerProcDisplay(gobj);
    }
}
#endif
