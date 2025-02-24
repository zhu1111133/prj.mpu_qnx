ifeq ($(MODULE_OUT_DIR),)
	OUT_DIR := ./
else
	OUT_DIR := $(MODULE_OUT_DIR)/src/
endif
SUB_MODULE_OUT_DIR = $(OUT_DIR)

.PHONY: build install clean

BIN_NAME = hbpcie_test
SH_FILE = pcie_test.sh
SRCS = $(wildcard ./*.c)
OBJS = $(addprefix ${OUT_DIR}/, $(patsubst %.c, %.o, ${SRCS}))

BIN_TEST1 = ${OUT_DIR}/${BIN_NAME}
OBJECT = ${BIN_TEST1}

USER_API_VERSION_MAJOR := 1
USER_API_VERSION_MINOR := 0
USER_API_VERSION_PATCH := 0

DEFINES += -DUSER_API_VERSION_MAJOR=${USER_API_VERSION_MAJOR}
DEFINES += -DUSER_API_VERSION_MINOR=${USER_API_VERSION_MINOR}
DEFINES += -DUSER_API_VERSION_PATCH=${USER_API_VERSION_PATCH}

CFLAGS += -Wall -g -O0
CFLAGS  += $(DEFINES)
CFLAGS += -Wno-int-to-pointer-cast -Wno-pointer-to-int-cast -Wno-sizeof-pointer-memaccess

CXXFLAGS  += $(DEFINES)
CXXFLAGS += -Wall

ifeq ($(X86_PAC), y)
	LDFLAGS = -L$(shell pwd)/../../lib
	INCS = -I$(shell pwd)/../include
else
	LDFLAGS := -L${OUT_DIR} ${LDFLAGS}
	INCS := -I${SRC_PATH}/src/include ${INCS}
endif

LIBS += -lpthread -ldl
# LIBS += -ldl
LIBS += -lalog -lhbpcie
# LIBS += -lstdc++
build: ${OBJECT}

$(OBJECT): $(OBJS)
	$(Q)mkdir -p $(abspath $(dir $@))
	$(Q)echo CC $@
	$(Q)$(CC) $(CFLAGS) $(INCS) $^ $(LDFLAGS) $(LIBS) -o $@

${OUT_DIR}/%.o: %.c
	$(Q)mkdir -p $(abspath $(dir $@))
	$(Q)echo CC $@
	$(Q)$(CC) $(INCS) -c $< -o $@

${OUT_DIR}/%.o : %.cpp
	$(Q)mkdir -p $(abspath $(dir $@))
	$(Q)echo CXX $@
	$(CXX) $(INCS) $(CXXFLAGS) -c $< $(LDFLAGS) $(LIBS) -o $@

clean :
	rm -rf *.o $(OBJECT)

install:
	$(Q)install -d ${TEST_INSTALL_DIR}/testcase/S13_HSIS/S13E01_PCIe/bin/
	install -m 0755 $(OBJECT) ${TEST_INSTALL_DIR}/testcase/S13_HSIS/S13E01_PCIe/bin/
	$(Q)install -d ${TEST_INSTALL_DIR}/testcase/S13_HSIS/S13E01_PCIe/testsuite/
	install -m 0755 ${SH_FILE} ${TEST_INSTALL_DIR}/testcase/S13_HSIS/S13E01_PCIe/testsuite/

