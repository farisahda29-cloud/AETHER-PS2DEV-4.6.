EE_BIN = aether.elf
EE_OBJS = src/main.o src/world.o src/input.o src/xian_model.o src/story.o src/skills.o src/regions.o src/language.o src/commerce.o src/video.o src/save.o src/mc_save.o src/coop_camera.o src/coop_session.o src/appearance.o src/relationship.o src/npc_world.o src/avatar_catalog.o src/content_catalog.o src/economy.o src/indonesia.o src/effects.o src/vehicle_damage.o src/traffic.o src/weather.o
EE_CC = mips64r5900el-ps2-elf-gcc
EE_CFLAGS += -D_EE -O2 -G0 -Wall
EE_LDFLAGS += -Wl,-zmax-page-size=128
EE_LIBS = -ldraw -lgraph -lpacket -ldma -lpad -lmc -lkernel -lc

all: $(EE_BIN)

PS2SDK_INCLUDES = -Isrc -I$(PS2SDK)/ee/rpc/pad/include -I$(PS2SDK)/ee/rpc/memorycard/include -I$(PS2SDK)/ee/include -I$(PS2SDK)/ee/kernel/include -I$(PS2SDK)/ee/graph/include -I$(PS2SDK)/ee/draw/include -I$(PS2SDK)/ee/dma/include -I$(PS2SDK)/ee/packet/include -I$(PS2SDK)/ee/math/include -I$(PS2SDK)/ee/math3d/include -I$(PS2SDK)/ee/libcglue/include -I$(PS2SDK)/common/include

src/main.o: src/main.c src/traffic.h src/world.h src/story.h src/skills.h src/regions.h src/weather.h src/language.h src/commerce.h src/video.h src/input.h src/xian_model.h src/appearance.h src/npc_world.h
	$(EE_CC) -c $(EE_CFLAGS) $(PS2SDK_INCLUDES) $< -o $@

src/world.o: src/world.c src/world.h
	$(EE_CC) -c $(EE_CFLAGS) $(PS2SDK_INCLUDES) $< -o $@

src/input.o: src/input.c src/input.h
	$(EE_CC) -c $(EE_CFLAGS) $(PS2SDK_INCLUDES) $< -o $@

src/xian_model.o: src/xian_model.c src/xian_model.h src/world.h
	$(EE_CC) -c $(EE_CFLAGS) $(PS2SDK_INCLUDES) $< -o $@

src/story.o: src/story.c src/story.h
	$(EE_CC) -c $(EE_CFLAGS) $(PS2SDK_INCLUDES) $< -o $@

src/skills.o: src/skills.c src/skills.h
	$(EE_CC) -c $(EE_CFLAGS) $(PS2SDK_INCLUDES) $< -o $@

src/regions.o: src/regions.c src/regions.h
	$(EE_CC) -c $(EE_CFLAGS) $(PS2SDK_INCLUDES) $< -o $@

src/language.o: src/language.c src/language.h
	$(EE_CC) -c $(EE_CFLAGS) $(PS2SDK_INCLUDES) $< -o $@

src/commerce.o: src/commerce.c src/commerce.h
	$(EE_CC) -c $(EE_CFLAGS) $(PS2SDK_INCLUDES) $< -o $@

$(EE_BIN): $(EE_OBJS)
	$(EE_CC) -T$(PS2SDK)/ee/startup/linkfile $(EE_LDFLAGS) -o $@ $(EE_OBJS) -L$(PS2SDK)/ee/lib $(EE_LIBS)

clean:
	rm -f $(EE_BIN) $(EE_OBJS)

src/save.o: src/save.c src/save.h src/appearance.h src/relationship.h src/economy.h src/indonesia.h
	$(EE_CC) -c $(EE_CFLAGS) $(PS2SDK_INCLUDES) $< -o $@

src/video.o: src/video.c src/video.h
	$(EE_CC) -c $(EE_CFLAGS) $(PS2SDK_INCLUDES) $< -o $@

src/mc_save.o: src/mc_save.c src/mc_save.h src/save.h
	$(EE_CC) -c $(EE_CFLAGS) $(PS2SDK_INCLUDES) $< -o $@

src/coop_camera.o: src/coop_camera.c src/coop_camera.h
	$(EE_CC) -c $(EE_CFLAGS) $(PS2SDK_INCLUDES) $< -o $@

src/coop_session.o: src/coop_session.c src/coop_session.h src/coop_camera.h src/world.h
	$(EE_CC) -c $(EE_CFLAGS) $(PS2SDK_INCLUDES) $< -o $@

src/appearance.o: src/appearance.c src/appearance.h
	$(EE_CC) -c $(EE_CFLAGS) $(PS2SDK_INCLUDES) $< -o $@

src/relationship.o: src/relationship.c src/relationship.h
	$(EE_CC) -c $(EE_CFLAGS) $(PS2SDK_INCLUDES) $< -o $@

src/npc_world.o: src/npc_world.c src/npc_world.h src/relationship.h
	$(EE_CC) -c $(EE_CFLAGS) $(PS2SDK_INCLUDES) $< -o $@

src/avatar_catalog.o: src/avatar_catalog.c src/avatar_catalog.h
	$(EE_CC) -c $(EE_CFLAGS) $(PS2SDK_INCLUDES) $< -o $@

src/content_catalog.o: src/content_catalog.c src/content_catalog.h
	$(EE_CC) -c $(EE_CFLAGS) $(PS2SDK_INCLUDES) $< -o $@

src/economy.o: src/economy.c src/economy.h
	$(EE_CC) -c $(EE_CFLAGS) $(PS2SDK_INCLUDES) $< -o $@

src/indonesia.o: src/indonesia.c src/indonesia.h
	$(EE_CC) -c $(EE_CFLAGS) $(PS2SDK_INCLUDES) $< -o $@

src/effects.o: src/effects.c src/effects.h
	$(EE_CC) -c $(EE_CFLAGS) $(PS2SDK_INCLUDES) $< -o $@

src/vehicle_damage.o: src/vehicle_damage.c src/vehicle_damage.h
	$(EE_CC) -c $(EE_CFLAGS) $(PS2SDK_INCLUDES) $< -o $@

src/weather.o: src/weather.c src/weather.h
	$(EE_CC) -c $(EE_CFLAGS) $(PS2SDK_INCLUDES) $< -o $@

src/traffic.o: src/traffic.c src/traffic.h
	$(EE_CC) -c $(EE_CFLAGS) $(PS2SDK_INCLUDES) $< -o $@
