OUT_DIR = ${MODULE_OUT_DIR}/src
SUB_MODULE_OUT_DIR = $(OUT_DIR)

.PHONY: build install clean

BIN_NAME = bpu_intergation_test

DEBUG_DIR = ${TEST_INSTALL_DIR}/../../../
BPU_DIR = ${DEBUG_DIR}/build/hobot-drivers/bpu/
BPUFW_DIR = ${DEPLOY_ROOTFS_DEV_DIR}/usr/lib/firmware/
SH_FILE = ${SRC_PATH}/res/

SRCS = $(wildcard ./*.cpp)
OBJS = $(addprefix ${OUT_DIR}/, $(patsubst %.cpp, %.o, ${SRCS}))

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
LDFLAGS := -L${OUT_DIR} ${LDFLAGS}

INCS := -I${SRC_PATH}/src/include ${INCS}

LIBS += -lpthread -ldl -lgtest -lgtest_main
LIBS += -lalog  -lstdc++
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
	rm -rf ${TEST_INSTALL_DIR}

install:
	$(Q)install -d ${TEST_INSTALL_DIR}/testcase/S04_BPU/bin/
	install -m 0755 $(OBJECT) ${TEST_INSTALL_DIR}/testcase/S04_BPU/bin/
	$(Q)install -d ${TEST_INSTALL_DIR}/testcase/S04_BPU/testsuite/
	cp -r ${SH_FILE}  ${TEST_INSTALL_DIR}/testcase/S04_BPU/testsuite/

	$(Q)install -d ${TEST_INSTALL_DIR}/testcase/S04_BPU/testsuite/img/
	cp  ${SRC_PATH}/bin/risc_load_img ${TEST_INSTALL_DIR}/testcase/S04_BPU/testsuite/img/
	chmod 777 ${SRC_PATH}/scripts/*.sh
	cp  ${SRC_PATH}/scripts/bpu_img_load.sh ${TEST_INSTALL_DIR}/testcase/S04_BPU/testsuite/img/
	cp  ${SRC_PATH}/scripts/bpu_clk_test.sh ${TEST_INSTALL_DIR}/testcase/S04_BPU/bin/
	cp  ${SRC_PATH}/scripts/bpufw_fault_log.sh ${TEST_INSTALL_DIR}/testcase/S04_BPU/bin/
	cp  ${SRC_PATH}/scripts/bpu_stl_test.sh ${TEST_INSTALL_DIR}/testcase/S04_BPU/bin/
	cp  ${BPU_DIR}bpu_framework.ko ${TEST_INSTALL_DIR}/testcase/S04_BPU/testsuite/img/
	cp  ${BPU_DIR}bpu_cores.ko		${TEST_INSTALL_DIR}/testcase/S04_BPU/testsuite/img/
	cp  ${BPU_DIR}hw_io/bpu_hw_io_j6/bpu_hw_io_j6.ko  ${TEST_INSTALL_DIR}/testcase/S04_BPU/testsuite/img/
	cp  ${BPU_DIR}bpu_framework.ko ${TEST_INSTALL_DIR}/testcase/S04_BPU/bin/
	cp  ${BPU_DIR}bpu_cores.ko		${TEST_INSTALL_DIR}/testcase/S04_BPU/bin/
	cp  ${BPU_DIR}hw_io/bpu_hw_io_j6/bpu_hw_io_j6.ko  ${TEST_INSTALL_DIR}/testcase/S04_BPU/bin/
	cp  ${BPUFW_DIR}bpu_spu.bin ${TEST_INSTALL_DIR}/testcase/S04_BPU/testsuite/img/
	cp  ${BPUFW_DIR}bpu_apm.bin		${TEST_INSTALL_DIR}/testcase/S04_BPU/testsuite/img/
