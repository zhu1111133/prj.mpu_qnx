OUT_DIR = ${MODULE_OUT_DIR}/lib/ffmpeg_media_muxer

.PHONY: build clean

SRCS_C	 = $(wildcard *.c)
OBJS	 = $(addprefix ${OUT_DIR}/, $(patsubst %.c, %.o, ${SRCS_C}))

build: $(OBJS)

${OUT_DIR}/%.o: %.c
	$(Q)mkdir -p $(abspath $(dir $@))
	$(Q)echo CC $@
	$(Q)${CC} $(INCS) $(LDFLAGS) $(CFLAGS)  $(LIBS) -fPIC -c $< -o $@ -shared

clean:
	rm -rf ${OUT_DIR}/*.o

