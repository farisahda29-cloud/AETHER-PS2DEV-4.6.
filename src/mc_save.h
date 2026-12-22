#ifndef AETHER_MC_SAVE_H
#define AETHER_MC_SAVE_H
#include "save.h"
int aether_mc_save_init(void);
int aether_mc_save_write(const AetherSaveData *data);
int aether_mc_save_read(AetherSaveData *data);
#endif
