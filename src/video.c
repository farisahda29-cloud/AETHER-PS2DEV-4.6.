#include <graph.h>
#include "video.h"

int aether_video_region(void)
{
    int region = graph_get_region();
    return (region == GRAPH_MODE_PAL) ? GRAPH_MODE_PAL : GRAPH_MODE_NTSC;
}

float aether_video_fixed_step(int region)
{
    return (region == GRAPH_MODE_PAL) ? (1.0f / 50.0f) : (1.0f / 60.0f);
}

const char *aether_video_region_name(int region)
{
    return (region == GRAPH_MODE_PAL) ? "PAL" : "NTSC";
}

int aether_video_initialize(int framebuffer_address, int width, int height, int psm)
{
    int result;
    /* graph_initialize uses graph_get_region(), sets interlaced field mode,
       screen dimensions, framebuffer read circuit, and enables output. */
    result = graph_initialize(framebuffer_address, width, height, psm, 0, 0);
    return (result == 0);
}
