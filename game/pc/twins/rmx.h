/* Keep the shared platform selection, including IDO's original local pointer. */
#ifndef SRD_TWINS_RMX_H
#define SRD_TWINS_RMX_H
#include "../include/rmx.h"

#ifdef PORT
/* Paste the unexpanded label. The generated view supplies the type at each
 * use, including in twins that spell the declaration as extern T L[]. */
#undef RMX_LH
#define RMX_LH(T, L, addr) extern void *srd_home_##L(void)

/* overrides.h loads the ordinary bindings before the twin's type headers.
 * Request the typed views only here, together with the new RMX_LH. */
#define SRD_TYPED_HOME_VIEWS
#include "../bind/homes.h"
#undef SRD_TYPED_HOME_VIEWS
#endif
#endif
