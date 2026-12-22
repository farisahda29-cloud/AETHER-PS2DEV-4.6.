#include <tamtypes.h>
#include <kernel.h>
#include <sifrpc.h>
#include <loadfile.h>
#include <libpad.h>
#include "input.h"
static char s_pad_buffer[256] __attribute__((aligned(64)));
static int s_pad_ready;
int aether_input_init(void)
{
    int ret;
    sceSifInitRpc(0);
    ret = SifLoadModule("rom0:SIO2MAN", 0, NULL);
    if (ret < 0) return 0;
    ret = SifLoadModule("rom0:PADMAN", 0, NULL);
    if (ret < 0) return 0;
    if (padInit(0) == 0) return 0;
    if (padPortOpen(0, 0, s_pad_buffer) == 0) return 0;
    s_pad_ready = 1;
    return 1;
}
u16 aether_input_read(void)
{
    struct padButtonStatus status;
    int state;
    if (!s_pad_ready) return 0;
    state = padGetState(0, 0);
    if (state != PAD_STATE_STABLE && state != PAD_STATE_FINDCTP1) return 0;
    if (padRead(0, 0, &status) == 0) return 0;
    return (u16)(~status.btns);
}
