OUT_DIR = ${MODULE_OUT_DIR}/src/utils/comparator

.PHONY: build clean

SRCS_C  = comparator.c	\
		  bin_comparator_impl.c	\
		  yuv_comparator_impl.c
OBJS	 = $(addprefix ${OUT_DIR}/, $(patsubst %.c, %.o, ${SRCS_C}))

build: $(OBJS)

${OUT_DIR}/%.o: %.c
	$(Q)mkdir -p $(abspath $(dir $@))
	$(Q)echo CC $@
	$(Q)${CC} $(INCS) $(LDFLAGS) $(CFLAGS) $(LIBS) -c $< -o $@

clean:
	rm -rf ${OUT_DIR}/*.o

