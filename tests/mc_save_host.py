#!/usr/bin/env python3
"""Host-side recovery tests for PS2 memory-card save slot selection."""
from pathlib import Path
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parents[1]

with tempfile.TemporaryDirectory(prefix="aether-mc-save-test-") as tmp:
    td = Path(tmp)
    (td / "tamtypes.h").write_text("""
#ifndef TEST_TAMTYPES_H
#define TEST_TAMTYPES_H
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
#endif
""")
    (td / "kernel.h").write_text("#ifndef TEST_KERNEL_H\n#define TEST_KERNEL_H\n#endif\n")
    (td / "sifrpc.h").write_text("""
#ifndef TEST_SIFRPC_H
#define TEST_SIFRPC_H
int SifLoadModule(const char *, int, const char *);
int mcInit(int);
int mcSync(int, int, int *);
#endif
""")
    (td / "loadfile.h").write_text("#ifndef TEST_LOADFILE_H\n#define TEST_LOADFILE_H\n#endif\n")
    (td / "libmc.h").write_text("""
#ifndef TEST_LIBMC_H
#define TEST_LIBMC_H
#define MC_WAIT 1
#define MC_TYPE_NONE 0
#define MC_TYPE_PS2 2
#define MC_TYPE_MC 1
#define MC_FORMATTED 1
int mcGetInfo(int, int, int *, int *, int *);
int mcOpen(int, int, const char *, int);
int mcRead(int, void *, int);
int mcClose(int);
int mcWrite(int, const void *, int);
int mcFlush(int);
int mcDelete(int, int, const char *);
int mcRename(int, int, const char *, const char *);
#endif
""")
    (td / "test.c").write_text(r"""
#include <stdio.h>
#include <string.h>
#include "libmc.h"
#include "mc_save.h"

typedef struct { int present; unsigned int size; u8 bytes[160]; } FakeFile;
static FakeFile files[3];
static const char *paths[3] = {"/AETHER.SAV", "/AETHER.BAK", "/AETHER.TMP"};
static int pending_result;
static int pending_valid;
static int read_count[3];
static int fake_free_clusters = 8;
static int write_count;
static int active_fd = -1;

static void complete(int value) { pending_result = value; pending_valid = 1; }
int SifLoadModule(const char *name, int argc, const char *args) {
    (void)name; (void)argc; (void)args; return 0;
}
int mcInit(int type) { (void)type; return 0; }
int mcSync(int mode, int unused, int *result) {
    (void)mode; (void)unused;
    if (!pending_valid) return 0;
    *result = pending_result;
    pending_valid = 0;
    return 1;
}
int mcGetInfo(int port, int slot, int *type, int *free_clusters, int *formatted) {
    (void)slot;
    *type = port == 0 ? MC_TYPE_PS2 : MC_TYPE_NONE;
    *free_clusters = fake_free_clusters; *formatted = MC_FORMATTED;
    complete(0); return 0;
}
int mcOpen(int port, int slot, const char *path, int flags) {
    int i; (void)port; (void)slot;
    for (i=0;i<3;i++) if (!strcmp(path, paths[i]) && files[i].present) {
        active_fd = i; complete(i + 10); return 0;
    }
    /* Permit creation of the temporary slot in the writer-path test. */
    if (!strcmp(path, paths[2]) && (flags & 0x0200)) {
        active_fd = 12; complete(12); return 0;
    }
    return -1;
}
int mcRead(int fd, void *out, int size) {
    int i = fd - 10;
    unsigned int n;
    if (i < 0 || i >= 3 || !files[i].present) return -1;
    n = files[i].size < (unsigned int)size ? files[i].size : (unsigned int)size;
    memcpy(out, files[i].bytes, n);
    read_count[i]++;
    complete((int)n); return 0;
}
int mcClose(int fd) { (void)fd; active_fd = -1; complete(0); return 0; }
int mcWrite(int fd, const void *data, int size) {
    if (fd != 12 || !data || size != 160) return -1;
    write_count++;
    memcpy(files[2].bytes, data, (unsigned int)size);
    files[2].size = (unsigned int)size;
    files[2].present = 1;
    complete(size);
    return 0;
}
int mcFlush(int fd) { (void)fd; complete(0); return 0; }
int mcDelete(int port, int slot, const char *path) {
    int i; (void)port;(void)slot;
    for (i=0;i<3;i++) if (!strcmp(path, paths[i])) {
        files[i].present = 0; complete(0); return 0;
    }
    return -1;
}
int mcRename(int port, int slot, const char *from, const char *to) {
    int i,j; (void)port;(void)slot;
    for (i=0;i<3;i++) if (!strcmp(from, paths[i])) break;
    for (j=0;j<3;j++) if (!strcmp(to, paths[j])) break;
    if (i>=3 || j>=3 || !files[i].present) return -1;
    files[j] = files[i];
    files[i].present = 0;
    complete(0);
    return 0;
}
int aether_save_encode(const AetherSaveData *data, u8 *out, u32 size) {
    if (!data || !out || size < AETHER_SAVE_SIZE) return 0;
    memset(out, 0, size);
    out[0] = 0xA5u;
    out[1] = (u8)data->credits;
    return 1;
}
int aether_save_decode(const u8 *image, u32 size, AetherSaveData *out) {
    if (!image || !out || (size != 64u && size != 120u && size != 160u) ||
        image[0] != 0xA5u) return 0;
    out->credits = image[1];
    return 1;
}
static void set_file(int slot, int valid, u8 value) {
    unsigned int i;
    files[slot].present = 1;
    files[slot].size = 160u;
    for (i=0;i<160u;i++) files[slot].bytes[i] = 0u;
    files[slot].bytes[0] = valid ? 0xA5u : 0x00u;
    files[slot].bytes[1] = value;
    read_count[slot] = 0;
}
int main(void) {
    AetherSaveData out;
    memset(files, 0, sizeof(files));
    if (!aether_mc_save_init()) return 1;

    /* Prefer the primary; do not read older backup/temp files unnecessarily. */
    set_file(0, 1, 11u); set_file(1, 1, 22u); set_file(2, 1, 33u);
    if (!aether_mc_save_read(&out) || out.credits != 11u ||
        read_count[0] != 1 || read_count[1] != 0 || read_count[2] != 0) return 2;

    /* A corrupt primary must fall back to the last valid backup. */
    set_file(0, 0, 0u); set_file(1, 1, 22u); set_file(2, 1, 33u);
    if (!aether_mc_save_read(&out) || out.credits != 22u ||
        read_count[0] != 1 || read_count[1] != 1 || read_count[2] != 0) return 3;

    /* If power failed during rename and backup is absent/corrupt, recover
       the fully written temporary image after validating its checksum. */
    set_file(0, 0, 0u); set_file(1, 0, 0u); set_file(2, 1, 33u);
    if (!aether_mc_save_read(&out) || out.credits != 33u ||
        read_count[0] != 1 || read_count[1] != 1 || read_count[2] != 1) return 4;

    /* A truncated/corrupt temporary image must never be accepted. */
    set_file(0, 0, 0u); set_file(1, 0, 0u); set_file(2, 0, 0u);
    {
        int recovered = aether_mc_save_read(&out);
        if (recovered || read_count[0] != 1 ||
            read_count[1] != 1 || read_count[2] != 1) {
            fprintf(stderr, "corrupt temp case: recovered=%d reads=%d,%d,%d credits=%u\\n",
                    recovered, read_count[0], read_count[1], read_count[2],
                    (unsigned int)out.credits);
            return 5;
        }
    }

    /* Missing all three copies must report no recoverable save. */
    files[0].present = 0; files[1].present = 0; files[2].present = 0;
    read_count[0] = read_count[1] = read_count[2] = 0;
    if (aether_mc_save_read(&out) || read_count[0] != 0 ||
        read_count[1] != 0 || read_count[2] != 0) return 6;

    /* A full card must remain readable even though writes need free space. */
    set_file(0, 1, 44u); set_file(1, 0, 0u); set_file(2, 0, 0u);
    fake_free_clusters = 0;
    if (!aether_mc_save_read(&out) || out.credits != 44u ||
        read_count[0] != 1 || read_count[1] != 0 || read_count[2] != 0)
        return 7;
    /* A full card must reject writes before opening or modifying any save. */
    if (aether_mc_save_write(&out) || write_count != 0) return 8;
    /* With space available, the write path may proceed to the storage API. */
    fake_free_clusters = 1;
    if (!aether_mc_save_write(&out) || write_count != 1) return 9;
    /* A successful staged write replaces primary and removes stale copies. */
    if (!files[0].present || files[0].bytes[0] != 0xA5u ||
        files[0].bytes[1] != 44u || files[1].present || files[2].present)
        return 10;

    puts("PASS: memory-card recovery, full-card read/write guards, and staged save rotation");
    return 0;
}
""")
    exe = td / "mc-save-test"
    subprocess.run([
        "cc", "-std=c99", "-Wall", "-Wextra", "-Werror",
        "-I", str(td), "-I", str(ROOT / "src"),
        str(ROOT / "src/mc_save.c"), str(td / "test.c"), "-o", str(exe)
    ], check=True)
    subprocess.run([str(exe)], check=True)
print("PASS: PS2 memory-card recovery host harness")
