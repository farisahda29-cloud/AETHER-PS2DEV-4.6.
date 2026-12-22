#include <tamtypes.h>
#include <kernel.h>
#include <sifrpc.h>
#include <loadfile.h>
#include <libpad.h>
#include "input.h"

#define AETHER_PAD_PORTS 2
#define AETHER_PAD_SLOTS 1

static char s_pad_buffer[AETHER_PAD_PORTS][256] __attribute__((aligned(64)));
static int s_pad_ready[AETHER_PAD_PORTS];

int aether_input_init(void)
{
    int ret;
    int port;
    sceSifInitRpc(0);

    ret = SifLoadModule("rom0:SIO2MAN", 0, NULL);
    if (ret < 0) return 0;
    ret = SifLoadModule("rom0:PADMAN", 0, NULL);
    if (ret < 0) return 0;
    if (padInit(0) == 0) return 0;

    /* Port 1 is optional: failure must not disable single-player on port 0. */
    for (port = 0; port < AETHER_PAD_PORTS; ++port) {
        s_pad_ready[port] =
            padPortOpen(port, 0, s_pad_buffer[port]) != 0;
    }
    return s_pad_ready[0];
}

int aether_input_port_ready(int port)
{
    int state;
    if (port < 0 || port >= AETHER_PAD_PORTS || !s_pad_ready[port]) return 0;
    state = padGetState(port, 0);
    return state == PAD_STATE_STABLE || state == PAD_STATE_FINDCTP1;
}

u16 aether_input_read_port(int port)
{
    struct padButtonStatus status;
    int state;

    if (!aether_input_port_ready(port)) return 0;
    state = padGetState(port, 0);
    if (state != PAD_STATE_STABLE && state != PAD_STATE_FINDCTP1) return 0;
    if (padRead(port, 0, &status) == 0) return 0;
    return (u16)(~status.btns);
}

u16 aether_input_read(void)
{
    return aether_input_read_port(0);
}
