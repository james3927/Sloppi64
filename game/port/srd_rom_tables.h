#pragma once

#ifdef __cplusplus
extern "C" {
#endif

/* Fills every table of game/romdata.tsv from the game archive. Returns 0 when the archive was made by an older version of the game. */
int srdRomTablesLoad(void);

/* Copies one table, or part of one, from the player's ROM. `layout` is explained in game/romdata.py. */
void srdRomTable(void *table, unsigned int address, const char *layout);

#ifdef __cplusplus
}
#endif
