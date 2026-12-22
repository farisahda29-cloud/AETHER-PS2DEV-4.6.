/*
 * AETHER Prototype 1
 * Main character: Xian Nan Lian
 * Initial PS2 runtime foundation.
 *
 * Original project scaffold. Rendering, controls, world, combat, and
 * character systems will be added in subsequent milestones.
 */
#include <tamtypes.h>
#include <kernel.h>
#include <stdio.h>

int main(int argc, char *argv[])
{
    (void)argc;
    (void)argv;
    printf("\\n====================================\\n");
    printf("          AETHER PROTOTYPE 1        \\n");
    printf("====================================\\n");
    printf("Main character : Xian Nan Lian\\n");
    printf("Target         : PlayStation 2\\n");
    printf("Runtime        : Initial boot test\\n\\n");
    printf("AETHER runtime initialized.\\n");
    for (;;) { SleepThread(); }
    return 0;
}