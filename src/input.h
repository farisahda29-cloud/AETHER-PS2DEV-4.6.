#ifndef AETHER_INPUT_H
#define AETHER_INPUT_H

#include <tamtypes.h>

/* Port 0 is the primary controller; port 1 is optional local co-op input. */
int aether_input_init(void);
u16 aether_input_read(void);
u16 aether_input_read_port(int port);
int aether_input_port_ready(int port);

#endif
