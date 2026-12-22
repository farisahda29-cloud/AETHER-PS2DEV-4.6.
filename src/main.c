/*
 * AETHER Prototype 1
 * Main character: Xian Nan Lian
 * EE runtime and original 3D world data foundation.
 */
#include <tamtypes.h>
#include <kernel.h>
#include <stdio.h>
#include "world.h"

static AetherWorld g_world;

int main(int argc, char *argv[])
{
    (void)argc;
    (void)argv;

    aether_world_init(&g_world);

    printf("\n====================================\n");
    printf("          AETHER PROTOTYPE 1        \n");
    printf("====================================\n");
    printf("Main character : Xian Nan Lian\n");
    printf("Target         : PlayStation 2\n");
    printf("World block    : %d original buildings\n", AETHER_BUILDING_COUNT);
    printf("Camera         : third-person follow rig\n");
    printf("Runtime        : EE world foundation\n");
    printf("\nAETHER world data initialized.\n");

    for (;;) {
        aether_world_update(&g_world, 1.0f / 60.0f);
        SleepThread();
    }
    return 0;
}
