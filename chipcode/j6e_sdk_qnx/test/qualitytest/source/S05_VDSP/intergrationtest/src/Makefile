OUT_DIR = ${MODULE_OUT_DIR}/src

.PHONY: build install clean

BIN_NAME = hbvdspTest

SRCS = $(wildcard ./*.cpp ./utils/*.c ./utils/*.cpp)
OBJS = $(addprefix ${OUT_DIR}/, $(patsubst %.cpp, %.o, ${SRCS}))
OBJS = $(addprefix ${OUT_DIR}/, $(patsubst %.cpp, %.o, $(patsubst %.c, %.o, $(SRCS))))

BIN_TEST1 = ${OUT_DIR}/${BIN_NAME}
OBJECT ?= ${BIN_TEST1}
SH_FILE = $(wildcard ./*.sh)
RES_FILE = ./res/q8sample ./res/pym128.yuv ./res/ipcf_config.json

VDSP_API_VERSION_MAJOR := 1
VDSP_API_VERSION_MINOR := 0
VDSP_API_VERSION_PATCH := 0

DEFINES += -DVDSP_API_VERSION_MAJOR=${VDSP_API_VERSION_MAJOR}
DEFINES += -DVDSP_API_VERSION_MINOR=${VDSP_API_VERSION_MINOR}
DEFINES += -DVDSP_API_VERSION_PATCH=${VDSP_API_VERSION_PATCH}

CFLAGS += -Wall
CFLAGS  += $(DEFINES)
CFLAGS += -Wno-int-to-pointer-cast -Wno-pointer-to-int-cast -Wno-sizeof-pointer-memaccess

CXXFLAGS  += $(DEFINES)
CXXFLAGS += -Wall -std=c++17
LDFLAGS := -L${OUT_DIR} ${LDFLAGS}

INCS := -I${SRC_PATH}/src/include ${INCS}
INCS += -I${DEPLOY_ROOTFS_DEV_DIR}/usr/include/
INCS += -I${DEPLOY_ROOTFS_DEV_DIR}/include/
INCS += -I${SRC_PATH}/src/utils

LIBS += -L${OUTPUT_HBROOTFS_DIR}/usr/lib
LIBS += -lpthread -ldl -lgtest -lgtest_main
LIBS +=	-lalog -lvdsp -lhbmem -lrpmsg -lstdc++ -lhbipcfhal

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
	$(Q)install -d ${TEST_INSTALL_DIR}/testcase/S05_VDSP/bin/
	install -m 0755 $(OBJECT) ${TEST_INSTALL_DIR}/testcase/S05_VDSP/bin/
	$(Q)install -d ${TEST_INSTALL_DIR}/testcase/S05_VDSP/testsuite/
	install -m 0755 ${SH_FILE} ${TEST_INSTALL_DIR}/testcase/S05_VDSP/testsuite/
	$(Q)install -d ${TEST_INSTALL_DIR}/testcase/S05_VDSP/testsuite/
	install -m 0755 ${RES_FILE} ${TEST_INSTALL_DIR}/testcase/S05_VDSP/testsuite/