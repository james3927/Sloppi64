/* SRD twin of src/remix/verified/bs_036_goemondsp_chain_detect_collision.c (G-seams, GoemonDSP.chain_detect_collision_).
 * source-sha256-lf: b76f535101a7ca280f4d8c4ca4f333514c9e05f71f694c68315ed83044760f87
 * GoemonDSP.chain_detect_collision_ (0x805722E8): ftRemixGoemonDSPChainDetectCollision delegates to the verified collision detector. */
/* GATE (test rig, private overlay of the pool base): strict 3000 frames IDENTICAL; static check clean; reviewed against the asm): compiled with IDO 7.1
 * -O2 -mips2 and injected in place of the Remix 2.0.1 asm. scn sf-goemon-r5-4:IDENTICAL, manifest_sha1 639b857020788e9888fbfc983da51c22af336709.
 * Draft: src/remix/bulk-batch2/bs_036_goemondsp_chain_detect_collision.c. */
/* project unit bs_036_goemondsp_chain_detect_collision (GoemonDSP.chain_detect_collision_)
 * Draft: src/remix/bulk-batch2/bs_036_goemondsp_chain_detect_collision.c
 * Written from the Remix 2.0.1 ROM disassembly; BattleShip-Remix C as a guide. */
#ifndef _REMIX_FAMILY_TRANSLATE_BULK_BATCH2_H_
#define _REMIX_FAMILY_TRANSLATE_BULK_BATCH2_H_

/*
 * Derived from 2gifts/smashremix-plus-extra-3ds@d7c1ece
 * Smash Remix 2.0.1 Callback Family Translations (project batch 2, 28 Nov 2026: unplanned IN/UNSURE routines that pass triage_new.py)
 *
 * Types, structs, prototypes, and constants adhering to VetriTheRetri/ssb-decomp-re conventions.
 * Self-contained: only decomp-style types and engine prototypes (no ROM bytes).
 */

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

/* Helper macros for Remix-specific status variables in fp and ip */
#define RMX_FP_S32(fp, off) (*(s32 *)((u8 *)(fp) + (off)))
#define RMX_FP_U32(fp, off) (*(u32 *)((u8 *)(fp) + (off)))
#define RMX_FP_PTR(fp, off) (*(void **)((u8 *)(fp) + (off)))
#define RMX_IT_S32(ip, off) (*(s32 *)((u8 *)(ip) + (off)))

#endif /* _REMIX_FAMILY_TRANSLATE_BULK_BATCH2_H_ */

extern s32 rmxGoemonDSPCheckWallDistance(void *translate, u32 x); /* 0x80572388 (GoemonDSP.check_wall_distance_) */

// Address:  0x805722E8
s32 rmxGoemonDSPChainDetectCollision(void *coll_data, GObj *gobj)
{
    s32 hit = 0;
    u32 x = **(u32 **)coll_data;

    if (mpProcessCheckTestLWallCollisionAdjNew(coll_data))
    {
        mpProcessRunLWallCollisionAdjNew(coll_data);
        hit = rmxGoemonDSPCheckWallDistance(*(void **)coll_data, x);
        if (hit == 0)
        {
            return 1;
        }
    }
    if (!mpProcessCheckTestRWallCollisionAdjNew(coll_data))
    {
        return (hit != 0) ? 3 : 0;
    }
    mpProcessRunRWallCollisionAdjNew(coll_data);
    hit = rmxGoemonDSPCheckWallDistance(*(void **)coll_data, x);
    return (hit != 0) ? 3 : 2;
}
