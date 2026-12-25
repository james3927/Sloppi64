/* SRD twin of pc/units/rmxSizeAdjustCameraCenter.c (T9-4, Size.adjust_camera_center_point_._1).
 * source-sha256-lf: 8677f239cb20baa89a3818f498199dd02f0ded39ae64b384fe8116b584426557
 * PC seam: gmcamera.c:gmCameraUpdateInterests. */
// SRD callee unit (make_callee.py): Size.adjust_camera_center_point_._1 (0x80505BE0), rmxSizeAdjustCameraCenter from src/remix/verified/t130_size_adjust_camera_center.c.
// C entry only. The PC caller supplies the register arguments directly.
#ifdef PORT
#include <ft/fighter.h>
#endif
#include <ssb_types.h>
#include <ft/ftdef.h>
#include "rmx.h"

typedef struct RmxCameraCenter
{
    f32 offset_y;
    f32 multiplier;
    u32 table_offset;
} RmxCameraCenter;

extern f32 rmxSizeMultiplierTable[];

void rmxSizeAdjustCameraCenter(const FTStruct *fp, RmxCameraCenter *center)
{
    u8 port = RMX_CAMERA_PORT(fp);

    center->table_offset = port * sizeof(f32);
    center->multiplier = rmxSizeMultiplierTable[port];
    center->offset_y *= center->multiplier;
}
