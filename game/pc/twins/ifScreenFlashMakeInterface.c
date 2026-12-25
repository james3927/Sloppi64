/* SRD twin of src/remix/hook-parents/ifScreenFlashMakeInterface.c (written by make_twin.py).
 * source-sha256-lf: 36c88cb5486bdad6906c29315edbfddfcc988a5a625f25f6733987e506c2e372
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_ifScreenFlashMakeInterface -> BSR's ifScreenFlashMakeInterface through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: ifScreenFlashMakeInterface (0x80115DE8). Folds Accessibility.flash_guard (site 0x80115E10,
// fragment 0x80517050). BattleShip-Remix still tests the save option as well; the ROM does not.
#include <ft/fighter.h>
#include <sc/scene.h>
#include "rmx.h"

extern GMColAnim sIFScreenFlashColAnim;
extern u8 sIFScreenFlashAlpha;
extern void ifScreenFlashProcDisplay(GObj *gobj);
extern void ifScreenFlashProcUpdate(GObj *gobj);

extern u32 rmxToggleEntryFlashGuard[];  // Toggles.entry_flash_guard; [1] = value

// 0x80115DE8
void rmxHP_ifScreenFlashMakeInterface(u8 alpha)
{
    sIFScreenFlashAlpha = alpha;

    ftParamResetColAnim(&sIFScreenFlashColAnim);

    // Accessibility.flash_guard: the saved screen-flash option is no longer read; the toggle decides
    if (RMX_SCREEN_FLASH_ALLOWED((rmxToggleEntryFlashGuard[1] ^ 1) != 0))
    {
        GObj *interface_gobj = gcMakeGObjSPAfter(nGCCommonKindInterface, NULL, nGCCommonLinkIDInterface, GOBJ_PRIORITY_DEFAULT);

        gcAddGObjDisplay(interface_gobj, ifScreenFlashProcDisplay, 22, GOBJ_PRIORITY_DEFAULT, ~0);
        gcAddGObjProcess(interface_gobj, ifScreenFlashProcUpdate, nGCProcessKindFunc, 1);
    }
}
