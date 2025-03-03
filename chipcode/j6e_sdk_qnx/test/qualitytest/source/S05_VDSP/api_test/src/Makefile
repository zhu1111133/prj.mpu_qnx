OUT_DIR = ${MODULE_OUT_DIR}/src

.PHONY: build install clean

BIN_NAME = hbvdspApiTest

SRCS = $(wildcard ./*.cpp)
OBJS = $(addprefix ${OUT_DIR}/, $(patsubst %.cpp, %.o, ${SRCS}))

BIN_TEST1 = ${OUT_DIR}/${BIN_NAME}
OBJECT ?= ${BIN_TEST1}
SH_FILE = ./hbvdsp_api_exit_test.sh ./hbvdsp_api_test.sh ./install_ko.sh
RES_FILE = ./res/q8sample ./res/pym128.yuv

VDSP_API_VERSION_MAJOR := 1
VDSP_API_VERSION_MINOR := 0
VDSP_API_VERSION_PATCH := 0

DEFINES += -DVDSP_API_VERSION_MAJOR=${VDSP_API_VERSION_MAJOR}
DEFINES += -DVDSP_API_VERSION_MINOR=${VDSP_API_VERSION_MINOR}
DEFINES += -DVDSP_API_VERSION_PATCH=${VDSP_API_VERSION_PATCH}

CFLAGS += -Wall -g
CFLAGS  += $(DEFINES)
CFLAGS += -Wno-int-to-pointer-cast -Wno-pointer-to-int-cast -Wno-sizeof-pointer-memaccess -DCONFIG_HOBOT_CHIP_J6X

CXXFLAGS  += $(DEFINES)
CXXFLAGS += -Wall -g -DCONFIG_HOBOT_CHIP_J6X
LDFLAGS := -L${OUT_DIR} ${LDFLAGS}

INCS := -I${SRC_PATH}/src/include ${INCS}

LIBS += -lpthread -ldl -lgtest -lgtest_main
LIBS +=	-lalog -lvdsp -lhbmem -lrpmsg -lstdc++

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
	$(Q)install -d ${TEST_INSTALL_DIR}/testcase/S05_VDSP/api_test/bin/
	install -m 0755 $(OBJECT) ${TEST_INSTALL_DIR}/testcase/S05_VDSP/api_test/bin/
	$(Q)install -d ${TEST_INSTALL_DIR}/testcase/S05_VDSP/api_test/testsuite/
	install -m 0755 ${SH_FILE} ${TEST_INSTALL_DIR}/testcase/S05_VDSP/api_test/testsuite/
	$(Q)install -d ${TEST_INSTALL_DIR}/testcase/S05_VDSP/api_test/testsuite/
	install -m 0755 ${RES_FILE} ${TEST_INSTALL_DIR}/testcase/S05_VDSP/api_test/testsuite/