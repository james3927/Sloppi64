/* The native reset resolves all part IDs through the same host lookup,
 * including the extended hat and gun descriptors. */
#ifdef PORT
#include <ft/ftremix/ftremixhooks.h>

#define RMX_MPR_DESC() FTMODELPARTCONTAINER_GET_DESC((FTModelPartContainer *)PORT_RESOLVE(attr->modelparts_container), i)
#define RMX_MPR_PART() ftRemixKirbyHatModelPart(fp, i + nFTPartsJointCommonStart, modelpart_status->modelpart_id_curr, RMX_MPR_DESC(), fp->detail_curr - nFTPartsDetailStart)
#define RMX_MPR_DL() FTMODELPART_GET_DL(modelpart)
#define RMX_MPR_SUBS() FTMODELPART_GET_MOBJSUBS(modelpart)
#define RMX_MPR_COSTUME() FTMODELPART_GET_COSTUME_MATANIM_JOINTS(modelpart)
#define RMX_MPR_MAIN() FTMODELPART_GET_MAIN_MATANIM_JOINTS(modelpart)
#define RMX_MPR_COMMON() ((FTCommonPartContainer *)PORT_RESOLVE(attr->commonparts_container))
#define RMX_MPR_LOW_MISSING() PORT_REF_IS_NULL(FTPARTS_GET_DOBJDESC(&commonparts_container->commonparts[1])[i].dl)
#define RMX_MPR_COMMON_DL() PORT_RESOLVE_GFX(FTPARTS_GET_DOBJDESC(&commonparts_container->commonparts[detail_id])[i].dl)
#define RMX_MPR_MOBJS_AT() ((MObjSub **)PORT_RESOLVE_ARRAY(FTPARTS_GET_MOBJSUBS(&commonparts_container->commonparts[detail_id]), i))
#define RMX_MPR_MOBJS() FTPARTS_GET_MOBJSUBS(&commonparts_container->commonparts[detail_id])
#define RMX_MPR_COSTUMES_AT() ((AObjEvent32 **)PORT_RESOLVE_ARRAY(FTPARTS_GET_COSTUME_MATANIM_JOINTS(&commonparts_container->commonparts[detail_id]), i))
#define RMX_MPR_COSTUMES() FTPARTS_GET_COSTUME_MATANIM_JOINTS(&commonparts_container->commonparts[detail_id])
#else /* IDO */
#define RMX_MPR_COMMON() attr->commonparts_container
#define RMX_MPR_PART() &attr->modelparts_container->modelparts_desc[i]->modelparts[modelpart_status->modelpart_id_curr][fp->detail_curr - nFTPartsDetailStart]
#define RMX_MPR_DESC() attr->modelparts_container->modelparts_desc[i]
#define RMX_MPR_DL() modelpart->dl
#define RMX_MPR_SUBS() modelpart->mobjsubs
#define RMX_MPR_COSTUME() modelpart->costume_matanim_joints
#define RMX_MPR_MAIN() modelpart->main_matanim_joints
#define RMX_MPR_LOW_MISSING() commonparts_container->commonparts[1].dobjdesc[i].dl == NULL
#define RMX_MPR_COMMON_DL() commonparts_container->commonparts[detail_id].dobjdesc[i].dl
#define RMX_MPR_MOBJS_AT() commonparts_container->commonparts[detail_id].p_mobjsubs[i]
#define RMX_MPR_MOBJS() commonparts_container->commonparts[detail_id].p_mobjsubs
#define RMX_MPR_COSTUMES_AT() commonparts_container->commonparts[detail_id].p_costume_matanim_joints[i]
#define RMX_MPR_COSTUMES() commonparts_container->commonparts[detail_id].p_costume_matanim_joints
#endif
