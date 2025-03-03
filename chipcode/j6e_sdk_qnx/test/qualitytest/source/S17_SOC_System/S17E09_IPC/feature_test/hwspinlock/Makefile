OUT_DIR := ${MODULE_OUT_DIR}/hwspinlock

.PHONY: build install clean

BIN_NAME = spinlock_acore

SRCS := spinlock_test_app.c 
OBJS := $(addprefix ${OUT_DIR}/, $(patsubst %.c, %.o, ${SRCS}))
OBJECT := ${OUT_DIR}/${BIN_NAME}

all: build
build: ${OBJECT}

${OBJECT}:${OBJS}
	$(Q)mkdir -p $(abspath $(dir $@))
	$(Q)echo CC $@
	$(Q)$(CC) -o $@ $(OBJS) -Werror=implicit-function-declaration

${OUT_DIR}/%.o: %.c
	$(Q)mkdir -p $(abspath $(dir $@))
	$(Q)echo CC $@
	$(CC) $(INCS) -c $< -o $@

install:
	$(Q)install -d ${TEST_INSTALL_DIR}/testcase/S17_SOC_System/S17E09_IPC/bin/
	install -m 0755 $(OBJECT) ${TEST_INSTALL_DIR}/testcase/S17_SOC_System/S17E09_IPC/bin/

clean:
	rm -rf *.o 
	rm -rf $(OBJECT)

