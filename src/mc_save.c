#include <tamtypes.h>
#include <kernel.h>
#include <sifrpc.h>
#include <loadfile.h>
#include <libmc.h>
#include "mc_save.h"

#define MC_SAVE_FILE "/AETHER.SAV"
#define MC_SAVE_TEMP "/AETHER.TMP"
#define MC_SAVE_BACKUP "/AETHER.BAK"
#define MC_FIO_O_RDONLY 0x0001
#define MC_FIO_O_WRONLY 0x0002
#define MC_FIO_O_CREAT  0x0200
#define MC_FIO_O_TRUNC  0x0400
static int s_mc_ready;

/* Reads remain available on a full card; only writes require free space. */

static int mc_wait(int *result)
{
    int state = mcSync(MC_WAIT, 0, result);
    return state == 1 ? *result : -1;
}

static int card_ready(int port, int require_space)
{
    int type = MC_TYPE_NONE, free_clusters = 0, formatted = 0;
    int result = -99, tries;
    for (tries = 0; tries < 2; ++tries) {
        if (mcGetInfo(port, 0, &type, &free_clusters, &formatted) < 0)
            return 0;
        result = mc_wait(&result);
        if (result < -1) return 0;
    }
    return type == MC_TYPE_PS2 && formatted == MC_FORMATTED &&
           (!require_space || free_clusters > 0);
}

int aether_mc_save_init(void)
{
    if (s_mc_ready) return card_ready(0, 0) || card_ready(1, 0);
    if (SifLoadModule("rom0:MCMAN", 0, 0) < 0) return 0;
    if (SifLoadModule("rom0:MCSERV", 0, 0) < 0) return 0;
    if (mcInit(MC_TYPE_MC) < 0) return 0;
    s_mc_ready = 1;
    return card_ready(0, 0) || card_ready(1, 0);
}

static int mc_open(int port, const char *path, int flags)
{
    int fd = -1;
    if (mcOpen(port, 0, path, flags) < 0) return -1;
    if (mc_wait(&fd) < 0) return -1;
    return fd;
}

static int mc_close(int fd)
{
    int result = -1;
    if (mcClose(fd) < 0) return 0;
    return mc_wait(&result) >= 0;
}

static int write_slot(int port, const u8 *image)
{
    int fd, result = -1;
    fd = mc_open(port, MC_SAVE_TEMP,
                 MC_FIO_O_WRONLY | MC_FIO_O_CREAT | MC_FIO_O_TRUNC);
    if (fd < 0) return 0;
    if (mcWrite(fd, image, AETHER_SAVE_SIZE) < 0 ||
        mc_wait(&result) != (int)AETHER_SAVE_SIZE) {
        mc_close(fd);
        return 0;
    }
    if (mcFlush(fd) < 0 || mc_wait(&result) < 0) {
        mc_close(fd);
        return 0;
    }
    if (!mc_close(fd)) return 0;

    (void)mcDelete(port, 0, MC_SAVE_BACKUP);
    (void)mc_wait(&result);
    if (mcRename(port, 0, MC_SAVE_FILE, MC_SAVE_BACKUP) >= 0)
        (void)mc_wait(&result);
    if (mcRename(port, 0, MC_SAVE_TEMP, MC_SAVE_FILE) < 0) {
        (void)mcRename(port, 0, MC_SAVE_BACKUP, MC_SAVE_FILE);
        (void)mc_wait(&result);
        return 0;
    }
    if (mc_wait(&result) < 0) return 0;
    (void)mcDelete(port, 0, MC_SAVE_BACKUP);
    (void)mc_wait(&result);
    return 1;
}

int aether_mc_save_write(const AetherSaveData *data)
{
    u8 image[AETHER_SAVE_SIZE] __attribute__((aligned(64)));
    int port;
    if (!s_mc_ready || !aether_save_encode(data, image, sizeof(image)))
        return 0;
    for (port = 0; port < 2; ++port)
        if (card_ready(port, 1) && write_slot(port, image)) return 1;
    return 0;
}

static int read_slot(int port, const char *path, u8 *image, u32 *image_size)
{
    int fd, result = -1;
    fd = mc_open(port, path, MC_FIO_O_RDONLY);
    if (fd < 0) return 0;
    if (mcRead(fd, image, AETHER_SAVE_SIZE) < 0) {
        mc_close(fd);
        return 0;
    }
    result = mc_wait(&result);
    (void)mc_close(fd);
    if (result != 64 && result != 120 && result != (int)AETHER_SAVE_SIZE) return 0;
    *image_size = (u32)result;
    return 1;
}

int aether_mc_save_read(AetherSaveData *data)
{
    u8 image[AETHER_SAVE_SIZE] __attribute__((aligned(64)));
    u32 image_size = 0u;
    int port;
    if (!s_mc_ready || !data) return 0;
    for (port = 0; port < 2; ++port) {
        if (!card_ready(port, 0)) continue;
        /* A previous save may survive in .BAK if power was lost during swap. */
        if (read_slot(port, MC_SAVE_FILE, image, &image_size) &&
            aether_save_decode(image, image_size, data)) return 1;
        if (read_slot(port, MC_SAVE_BACKUP, image, &image_size) &&
            aether_save_decode(image, image_size, data)) return 1;
        /* A flushed temporary image may be the only intact copy after power
           loss between the backup rotation and the final rename. The codec
           checksum rejects partial or stale temporary files. */
        if (read_slot(port, MC_SAVE_TEMP, image, &image_size) &&
            aether_save_decode(image, image_size, data)) return 1;
    }
    return 0;
}
