EE_BIN = aether.elf
EE_OBJS = src/main.o
EE_CC = mips64r5900el-ps2-elf-gcc
EE_CFLAGS += -D_EE -O2 -G0 -Wall
EE_LDFLAGS += -Wl,-zmax-page-size=128

all: $(EE_BIN)

src/main.o: src/main.c
	$(EE_CC) -c $(EE_CFLAGS) -I$(PS2SDK)/ee/include -I$(PS2SDK)/common/include $< -o $@

$(EE_BIN): $(EE_OBJS)
	$(EE_CC) -T$(PS2SDK)/ee/startup/linkfile $(EE_LDFLAGS) -o $@ $(EE_OBJS) -L$(PS2SDK)/ee/lib -lkernel -lc

clean:
	rm -f $(EE_BIN) $(EE_OBJS)