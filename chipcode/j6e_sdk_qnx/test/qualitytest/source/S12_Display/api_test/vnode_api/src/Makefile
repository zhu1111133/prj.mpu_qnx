ifeq (${J6E}, y)

OUT_DIR = ${MODULE_OUT_DIR}/01_os_Vnode

.PHONY: build clean install

BIN_NAME = displayAPITest

SOURCES += display_vnode_api.cpp \
	display_test.cpp \
	../../../intergrationtest/utils/test_log_utils.c \
	../../../intergrationtest/utils/format.c

$(shell mkdir -p ${OUT_DIR}/../utils/)
objects=$(patsubst %.c,${OUT_DIR}/%.o,$(patsubst %.cpp,${OUT_DIR}/%.o,$(SOURCES)))

OBJECT = ${OUT_DIR}/${BIN_NAME}

LIBS += -pthread -ldl -lgtest -lgtest_main  -lcjson
LIBS += -lalog -lhbmem -lgdcbin -lvpf  -lidu

CFLAGS += -Wno-implicit-fallthrough -DCONFIG_HOBOT_CHIP_J6X -g  -D_GNU_SOURCE
CXXFLAGS += -DCONFIG_HOBOT_CHIP_J6X

INCS := -I${OUTPUT_HBROOTFS_DIR}/include ${INCS}
INCS += -I${DEPLOY_ROOTFS_DEV_DIR}/usr/include/
INCS += -I${DEPLOY_ROOTFS_DEV_DIR}/usr/include/cjson
INCS += -I${DEPLOY_ROOTFS_DEV_DIR}/include/
INCS += -I../../../intergrationtest/include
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

target = ${BUILD_OUTPUT_PATH}/displayAPITest

LIBS += -pthread -ldl -lgtest -lgtest_main  -lcjson
LIBS += -lalog -lhbmem -lion -lgdcbin -lvpf  -lidu

CFLAGS += -Wno-implicit-fallthrough -DCONFIG_HOBOT_CHIP_J5 -g  -D_GNU_SOURCE
CXXFLAGS += -DCONFIG_HOBOT_CHIP_J5

INCS += -I${SRC_HBRE_DIR}/liblog/include \
	-I${SRC_HBRE_DIR}/libdisp/libidu/inc \
	-I${SRC_HBRE_DIR}/libvps/camsys/include \
	-I${SRC_HBRE_DIR}/libvps/camsys/libvpf/include \
	-I${SRC_HBRE_DIR}/libvps/camsys/libvpf/src/vpf/ \
	-I${SRC_HBRE_DIR}/libvps/camsys/libvpf/src/vpf/utils \
	-I${SRC_HBRE_DIR}/libhbmem/inc \
	-I${SRC_HBRE_DIR}/libvps/camsys/libvpf/src/vpf/include \
	-I${SRC_HBRE_DIR}/libvps/camsys/libvpf/src/vpf/idu \
	-I../../../intergrationtest/include

SOURCES += display_vnode_api.cpp \
	display_test.cpp \
	../../../intergrationtest/utils/test_log_utils.c

$(shell mkdir -p ${BUILD_OUTPUT_PATH}/display_test/utils/)
objects=$(patsubst %.c,${BUILD_OUTPUT_PATH}/%.o,$(patsubst %.cpp,${BUILD_OUTPUT_PATH}/%.o,$(SOURCES)))
build: ${target}

${BUILD_OUTPUT_PATH}/%.o : %.cpp
	@mkdir -p $(abspath $(dir $@))
	@echo CXX $@
	@$(CXX) $(INCS) $(CXXFLAGS) -c $< $(LDFLAGS) $(LIBS) -o $@

${BUILD_OUTPUT_PATH}/%.o : %.c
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