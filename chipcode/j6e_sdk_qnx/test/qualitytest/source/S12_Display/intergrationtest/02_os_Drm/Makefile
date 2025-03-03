ifeq (${J6E}, y)

OUT_DIR = ${MODULE_OUT_DIR}/02_os_Drm

.PHONY: build clean install

BIN_NAME = displayDrmTest

SOURCES += display_drm_test.cpp \
	display_drm_api.cpp \
	display_drm_api_combine.cpp \
	display_drm_func.cpp \
	../utils/drm_modetest.c \
	../utils/drm_buffers.c \
	../utils/hbmem_buffers.c \
	../utils/pattern.c \
	../utils/format.c \
	../utils/test_log_utils.c

$(shell mkdir -p ${OUT_DIR}/../utils/)
objects=$(patsubst %.c,${OUT_DIR}/%.o,$(patsubst %.cpp,${OUT_DIR}/%.o,$(SOURCES)))

OBJECT = ${OUT_DIR}/${BIN_NAME}

LIBS += -pthread -ldl -lgtest -lgtest_main -ldrm -lalog -lhbmem

CFLAGS += -Wno-implicit-fallthrough -DCONFIG_HOBOT_CHIP_J6X -g  -D_GNU_SOURCE -Wno-sign-compare
CXXFLAGS += -DCONFIG_HOBOT_CHIP_J6X -Wno-sign-compare -g

INCS := -I${OUTPUT_HBROOTFS_DIR}/include ${INCS}
INCS += -I${DEPLOY_ROOTFS_DEV_DIR}/usr/include/
INCS += -I${DEPLOY_ROOTFS_DEV_DIR}/usr/include/cjson
INCS += -I${DEPLOY_ROOTFS_DEV_DIR}/include/
INCS += -I../include/

LDFLAGS += -L${OUTPUT_HBROOTFS_DIR}/lib \


build: ${OBJECT}

${OUT_DIR}/%.o : %.cpp
	@mkdir -p $(abspath $(dir $@))
	@echo CXX $@
	@$(CXX) $(INCS) $(CXXFLAGS) -c $< $(LDFLAGS) $(LIBS) -o $@

${OUT_DIR}/%.o : %.c
	@mkdir -p $(abspath $(dir $@))
	@echo CC $@
	@$(CC) $(INCS) $(CFLAGS) -c $< $(LDFLAGS) $(LIBS) -o $@

$(OBJECT) : $(objects)
	@mkdir -p $(abspath $(dir $@))
	@echo CXX $@
	@$(CXX) $(INCS) $(CXXFLAGS) $^ $(LDFLAGS) $(LIBS) -o $@

install :
	$(Q)install -d ${TEST_INSTALL_DIR}/testcase/S12_Display/bin/
	install -m 755 $(OBJECT) ${TEST_INSTALL_DIR}/testcase/S12_Display/bin/

clean :
	rm -rf $(OBJECT)
	rm -rf $(objects)

else
include ${SRC_BUILD_DIR}/core/Makefile

ifeq (${BUILD_OUTPUT_PATH},)
export BUILD_OUTPUT_PATH=$(shell pwd)
endif

$(shell mkdir -p ${BUILD_OUTPUT_PATH}/drm_test)
TEST_OUTPUT_PATH=${BUILD_OUTPUT_PATH}/display_test/drm_test

target = ${TEST_OUTPUT_PATH}/displayDrmTest

LIBS += -pthread -ldl -lgtest -lgtest_main -ldrm -lalog -lhbmem

CFLAGS += -Wno-implicit-fallthrough -DCONFIG_HOBOT_CHIP_J5 -g  -D_GNU_SOURCE
CXXFLAGS += -DCONFIG_HOBOT_CHIP_J5

INCS += -I${SRC_HBRE_DIR}/ide_test/include \
	-I${SRC_HBRE_DIR}/ide_test/tmp_root/include \
	-I${SRC_HBRE_DIR}/ide_test/tmp_root/include/drm \
	-I${SRC_HBRE_DIR}/ide_test/tmp_root/include/libkms \
	-I${SRC_HBRE_DIR}/libvps/camsys/libvpf/src/vpf/ \



LDFLAGS += -L${SRC_HBRE_DIR}/ide_test/tmp_root/lib \

SOURCES += display_drm_test.cpp \
	display_drm_func.cpp \
	../utils/drm_modetest.c \
	../utils/drm_buffers.c \
	../utils/hbmem_buffers.c \
	../utils/pattern.c \
	../utils/format.c \
	../utils/log_utils.c


$(shell mkdir -p ${BUILD_OUTPUT_PATH}/drm_test/utils/)
objects=$(patsubst %.c,${TEST_OUTPUT_PATH}/%.o,$(patsubst %.cpp,${TEST_OUTPUT_PATH}/%.o,$(SOURCES)))


${TEST_OUTPUT_PATH}/%.o : %.cpp
	@mkdir -p $(abspath $(dir $@))
	@echo CXX $@
	@$(CXX) $(INCS) $(CXXFLAGS) -c $< $(LDFLAGS) $(LIBS) -o $@

${TEST_OUTPUT_PATH}/%.o : %.c
	@mkdir -p $(abspath $(dir $@))
	@echo CC $@
	@$(CC) $(INCS) $(CFLAGS) -c $< $(LDFLAGS) $(LIBS) -o $@

$(target) : $(objects)
	@mkdir -p $(abspath $(dir $@))
	@echo CXX $@
	@$(CXX) $(INCS) $(CXXFLAGS) $^ $(LDFLAGS) $(LIBS) -o $@

clean :
	rm -rf $(target)
	rm -rf $(objects)
endif