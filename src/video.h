#ifndef AETHER_VIDEO_H
#define AETHER_VIDEO_H

/* Universal PS2 TV output profile: automatic NTSC/PAL, safe interlaced output. */
int aether_video_region(void);
float aether_video_fixed_step(int region);
const char *aether_video_region_name(int region);
int aether_video_initialize(int framebuffer_address, int width, int height, int psm);

#endif
