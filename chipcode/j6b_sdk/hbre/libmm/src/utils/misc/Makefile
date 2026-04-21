OUT_DIR = ${MODULE_OUT_DIR}/src/utils/misc

.PHONY: build clean

SRCS_C  = cfgParser.c \
		  cnm_video_helper.c \
		  datastructure.c \
		  debug.c \
		  bw_monitor.c \
		  pf_monitor.c \
		  pbu.c
OBJS	 = $(addprefix ${OUT_DIR}/, $(patsubst %.c, %.o, ${SRCS_C}))

build: $(OBJS)

${OUT_DIR}/%.o: %.c
	$(Q)mkdir -p $(abspath $(dir $@))
	$(Q)echo CC $@
	$(Q)${CC} $(INCS) $(LDFLAGS) $(CFLAGS) $(LIBS) -c $< -o $@

clean:
	rm -rf ${OUT_DIR}/*.o

