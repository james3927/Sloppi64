#pragma once
/* Sloppi64 brand sprites for the menus (original Sloppi64 art, see brand/): the pixel wordmark for the Sloppi
 * menu header and the mascot for the SLOPPI tile on Mode Select. Built once from baked pixels
 * (sloppi_brand_data.h), the same way as the port's CSS stage sprites. */
#ifdef __cplusplus
extern "C" {
#endif

/* BRACKET and REPLAY: the hub's TOURNAMENT and REPLAYS circle icons, bright (selected) and dark, 48x48 like the stock circle icons. */
enum { SLOPPI_BRAND_WORDMARK = 0, SLOPPI_BRAND_MASCOT = 1, SLOPPI_BRAND_BRACKET = 2, SLOPPI_BRAND_BRACKET_DARK = 3,
       SLOPPI_BRAND_REPLAY = 4, SLOPPI_BRAND_REPLAY_DARK = 5,
       SLOPPI_BRAND_COUNT };

/* A Sprite* for lbCommonMakeSObjForGObj, or NULL if it could not be built. */
void *sloppi_brand_sprite(int which);

#ifdef __cplusplus
}
#endif
