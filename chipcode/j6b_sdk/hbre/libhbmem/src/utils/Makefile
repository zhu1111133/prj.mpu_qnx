OUT_DIR = ${MODULE_OUT_DIR}/src/utils

.PHONY: build clean

OBJ = utils
OBJ_OUT = ${OUT_DIR}/${OBJ}

LDFLAGS := -L${SRC_PATH}/src/ ${LDFLAGS}
INCS := -I${SRC_PATH}/inc -I${SRC_PATH}/src/utils  ${INCS}
LIBS += -lalog -lpthread

SRCS	 = $(wildcard *.c)
OBJS	 = $(addprefix ${OUT_DIR}/, $(patsubst %.c, %.o, ${SRCS}))

build: $(OBJS)

${OUT_DIR}/%.o: %.c
	$(Q)mkdir -p $(abspath $(dir $@))
	$(Q)echo CC $@
	$(Q)${CC} -fPIC $(INCS) $(CFLAGS) -c $< -o $@

clean:
	rm -rf ${OUT_DIR}/*.o $(OBJ_OUT)

