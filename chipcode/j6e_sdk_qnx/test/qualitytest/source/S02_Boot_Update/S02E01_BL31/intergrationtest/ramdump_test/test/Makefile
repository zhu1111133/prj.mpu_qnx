ifneq ($(SUB_MODULE_OUT_DIR),)
	OUT_DIR = ${SUB_MODULE_OUT_DIR}/test
else
	OUT_DIR = $(shell pwd)
endif

.PHONY: build install clean

BIN_NAME = ramdump_test
SRCS     = $(wildcard *.c)
OBJS     = $(addprefix ${OUT_DIR}/, $(patsubst %.c, %.o, ${SRCS}))

OBJECT := ${OUT_DIR}/${BIN_NAME}

CFLAGS += -Wall
CXXFLAGS += -Wall
CFLAGS_DYNAMIC += -fPIC -shared
CFLAGS_STATIC += -rcs


build: $(OBJECT)

$(OBJECT): $(OBJS)
	$(Q)mkdir -p $(abspath $(dir $@))
	$(Q)echo CC $@
	$(Q)${CC} ${CFLAGS} ${INCS} $^ ${LDFLAGS} $(LIBS) -o $@

${OUT_DIR}/%.o: %.c
	$(Q)mkdir -p $(abspath $(dir $@))
	$(Q)echo CC $@
	$(Q)${CC} $(INCS) -c $< -o $@

clean:
	$(Q)rm -rf *.o $(OBJECT)

install: build
	$(Q)install -d ${TEST_INSTALL_DIR}/testcase/S02_Boot_Update/S02E01_BL31/bin/
	install -m 0755 $(OBJECT) ${TEST_INSTALL_DIR}/testcase/S02_Boot_Update/S02E01_BL31/bin/
