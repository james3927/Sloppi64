/* SRD twin of src/remix/hook-parents/gmCameraCalcFighterZoomRange.c (written by make_twin.py).
 * source-sha256-lf: b3d3fd18acc2b005c749bc0faf3c68797e15802cfc87732578d44c29f6e6b6b7
 * Class twin-ready: the source reads only named decomp fields and symbols, so the twin is the source plus
 * #include "rmx.h". PC binding: rmxHP_gmCameraCalcFighterZoomRange -> BSR's gmCameraCalcFighterZoomRange through pc/bind/overrides.csv. Do not edit by hand:
 * regenerate with make_twin.py; checked by check_twins.py. */
// Hook parent: gmCameraCalcFighterZoomRange
#include <ft/fighter.h>
#include <gr/ground.h>
#include <wp/weapon.h>
#include <if/interface.h>
#include <sc/scene.h>
#include <sys/rdp.h>
#include "rmx.h"

f32 rmxHP_gmCameraCalcFighterZoomRange(FTStruct *fp, f32 camera_zoom)
{
    f32 size_multiplier = ((f32 *)RMX_RA(0x80504F54))[fp->player];
    camera_zoom *= 1.0F + ((size_multiplier - 1.0F) * 0.5F);
    camera_zoom *= fp->camera_zoom_frame;
    camera_zoom *= fp->camera_zoom_range;

    if ((fp->status_id == nFTCommonStatusWait) && (fp->status_total_tics >= 120))
    {
        camera_zoom *= 0.75F;
    }
    return camera_zoom;
}
