OUT_DIR = ${MODULE_OUT_DIR}/src

.PHONY: build install clean

BIN_NAME = hbvdspTest

SRCS = $(wildcard ./*.cpp)
SRCS += $(shell find ./ -name '*.cpp')
OBJS = $(addprefix ${OUT_DIR}/, $(patsubst %.cpp, %.o, ${SRCS}))

BIN_TEST1 = ${OUT_DIR}/${BIN_NAME}
COMMON_DIR = ../../../../common
OBJECT = ${BIN_TEST1}
SH_FILE = ./hbvdsp_exit_test.sh ./hbvdsp_test.sh ./hbvdsp_testsample.sh ./install_ko.sh ./rpmsg_exit_test.sh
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
CXXFLAGS += -Wall
LDFLAGS := -L${OUT_DIR} ${LDFLAGS}

INCS := -I${SRC_PATH}/src/include -I${SRC_HBRE_DIR}/libhb_crypto/include/ -I${COMMON_DIR}/include ${INCS}

LIBS += -lpthread -ldl -lgtest -lgtest_main
LIBS +=	-lalog -lvdsp -lhbmem -lrpmsg -lstdc++ -lhbipcfhal -lhb_crypto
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