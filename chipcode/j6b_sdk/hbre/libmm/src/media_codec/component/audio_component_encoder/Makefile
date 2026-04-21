OUT_DIR = ${MODULE_OUT_DIR}/src/media_codec/component/audio_component_encoder

.PHONY: build clean

SRCS_C	 = $(wildcard *.c)
OBJS	 = $(addprefix ${OUT_DIR}/, $(patsubst %.c, %.o, ${SRCS_C}))

build: $(OBJS)

${OUT_DIR}/%.o: %.c
	$(Q)mkdir -p $(abspath $(dir $@))
	$(Q)echo CC $@
	$(Q)${CC} $(INCS) $(LDFLAGS) $(CFLAGS) $(LIBS) -c $< -o $@

clean:
	rm -rf ${OUT_DIR}/*.o

