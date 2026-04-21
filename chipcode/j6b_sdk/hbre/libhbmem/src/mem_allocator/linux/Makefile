OUT_DIR = ${MODULE_OUT_DIR}/src/mem_allocator/linux

.PHONY: build clean

OBJ = mem_linux_allocator
OBJ_OUT = ${OUT_DIR}/${OBJ}

LDFLAGS := -L${SRC_PATH}/src/ ${LDFLAGS}
INCS := -I${SRC_PATH}/src/mem_allocator -I${SRC_PATH}/src/mem_allocator/linux -I${SRC_PATH}/inc -I${SRC_PATH}/src/utils -I${SRC_PATH}/src ${INCS}
LIBS += -lalog -lpthread

SRCS_C	 = $(wildcard *.c)
OBJS	 = $(addprefix ${OUT_DIR}/, $(patsubst %.c, %.o, ${SRCS_C}))

build: $(OBJS)

${OUT_DIR}/%.o: %.c
	$(Q)mkdir -p $(abspath $(dir $@))
	$(Q)echo CC $@
	$(Q)${CC} $(INCS) $(LDFLAGS) $(CFLAGS) $(LIBS) -c $< -o $@

clean:
	rm -rf ${OBJ_OUT}/*.o

