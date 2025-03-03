ifeq ($(OUTPUT_BUILD_DIR),)

$(info =======================use bugfix build for j5 dvb=====================)

include ${SRC_BUILD_DIR}/core/Makefile

ifeq (${BUILD_OUTPUT_PATH},)
export BUILD_OUTPUT_PATH=$(shell pwd)
endif

ENABLE_DISPLAY   = no
ENABLE_HBPLAYER  = yes
ENABLE_MULTI_MEDIA  = yes
ENABLE_VINHANDLE = yes

target = ${BUILD_OUTPUT_PATH}/vpm_api_gtest

INCS += -I.

INCS += -I${TOPDIR}/hbre/liblog/include \
		-I${TOPDIR}/hbre/camera/inc \
		-I${TOPDIR}/hbre/libvps/j5/vpm/utils \
		-I${TOPDIR}/hbre/libvps/camsys/libvpf/src/vpf/gdc \
		-I${TOPDIR}/hbre/libvps/camsys/libvpf/src/vpf/pym \
		-I${TOPDIR}/hbre/libvps/camsys/libvpf/src/vpf/isp \
		-I${TOPDIR}/hbre/libvps/camsys/libvpf/src/vpf/vin \
		-I${TOPDIR}/hbre/libvps/camsys/libvpf/src/vpf/sth \
		-I${TOPDIR}/hbre/libvps/camsys/libvpf/src/vpf/ynr \
		-I${TOPDIR}/hbre/libvps/camsys/libvpf/src/vpf \
		-I${TOPDIR}/hbre/libvps/camsys/libvpf/src/vpf/utils \
		-I${TOPDIR}/hbre/libvps/camsys/libvpf/src/vpf/sth \
		-I${TOPDIR}/hbre/libvps/camsys/libvpf/src/vpf/gdc \
		-I${TOPDIR}/hbre/libvps/camsys/libvpf/src/vpf/idu \
		-I${TOPDIR}/hbre/libvps/camsys/libvpf/src/vpf/isp/include \
		-I${TOPDIR}/hbre/libvps/j5/vio_service/vio_interface/include \
		-I${TOPDIR}/hbre/libvps/j5/vio_service/vio_interface/sth \
		-I${TOPDIR}/hbre/libdisp/libidu/inc \
		-I./include \
		-I./00_test_inc\
		-I./include/hbdk \
		-I${TARGET_TMPROOTFS_DIR}/include/vps/videostitch \
		-I${TARGET_TMPROOTFS_DIR}/include/vps/libvpsmm \
		-I${TARGET_TMPROOTFS_DIR}/include/idu/ \
		-I${TARGET_TMPROOTFS_DIR}/include/vps/vpm/isp/ \
		-I${TARGET_TMPROOTFS_DIR}/include/vio_tool/   \
		-I${TARGET_TMPROOTFS_DIR}/include/vio/

LDFLAGS  += -L./lib -L./lib/v1.0 -L./lib/v2.0
LDFLAGS  += -L${TOPDIR}/hbre/libvps/j5/libvpsmm
LDFLAGS  += -L${TOPDIR}/hbre/libbpu/ver1/build

CFLAGS += -Wno-implicit-fallthrough -g
LIBS += -lpthread -ldl -lgtest -lgtest_main
LIBS += -lcam -lhbmem
LIBS +=	-lvpf -lsfmu -ldiaglib -lalog -lvio -lgdcbin -lidu -lvpfhl

CFLAGS += -DJ6E_PROJECT
CXXFLAGS += -DJ6E_PROJECT

ifeq ($(ENABLE_MULTI_MEDIA), yes)
    CFLAGS += -DENABLE_MULTI_MEDIA
    CXXFLAGS += -DENABLE_MULTI_MEDIA
    INCS += -I$(TARGET_TMPROOTFS_DIR)/include/libmm
    LIBS   += -lmultimedia  -lion -lavformat -lavcodec -lavutil -lswresample
endif

ifeq ($(ENABLE_DISPLAY), yes)
    CFLAGS += -DENABLE_DISPLAY
    CXXFLAGS += -DENABLE_DISPLAY
    LIBS   += -lidu
endif

ifeq ($(ENABLE_HBPLAYER), yes)
    CFLAGS += -DENABLE_HBPLAYER
    CXXFLAGS += -DENABLE_HBPLAYER
    LIBS   += -lhbplayer
endif

ifeq ($(ENABLE_VINHANDLE), yes)
    CFLAGS += -DENABLE_VINHANDLE
    CXXFLAGS += -DENABLE_VINHANDLE
endif

SOURCES += vpm_test.cpp \
			utils/bpu_process.c \
			utils/stitch_process.c \
			utils/iar_draw.c \
			utils/cJSON.c \
			utils/vin_handle.c \
			utils/buf_queue.c \
			utils/list_j5_vio.c \
			utils/yuv_draw_rect.c \
			utils/common_utils.c \
			utils/dp_worker.c \
			utils/gdc_json_parser.c \
			utils/md5.c \
			utils/buf_info_convert.c \
			utils/frame_info_state_check.c\
			utils/pr_comp.c\


SOURCES += $(wildcard ./01_vio/*.cpp)
SOURCES += $(wildcard ./02_pym/*.cpp)
SOURCES += $(wildcard ./03_gdc/*.cpp)
SOURCES += $(wildcard ./04_get_data/*.cpp)
SOURCES += $(wildcard ./04_get_data/00_get_data_conditional/*.cpp)
SOURCES += $(wildcard ./05_isp/*.cpp)
SOURCES += $(wildcard ./07_get_param/*.cpp)
SOURCES += $(wildcard ./09_test_utilities/*.c)
SOURCES += $(wildcard ./10_api_loops_test/cimdma/*.cpp)
SOURCES += $(wildcard ./13_stitch/*.cpp)

$(shell mkdir -p ${BUILD_OUTPUT_PATH}/src/utils/)
objects=$(patsubst %.c,${BUILD_OUTPUT_PATH}/%.o,$(patsubst %.cpp,${BUILD_OUTPUT_PATH}/%.o,$(SOURCES)))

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


else

OUT_DIR = ${MODULE_OUT_DIR}/src

.PHONY: build install clean

target = ${OUT_DIR}/vpm_api_gtest
SH_FILE = ${SRC_PATH}/res/
SH_FILE += ${SRC_PATH}/cfg/
SH_FILE += ${SRC_PATH}/scripts/
SH_FILE += ${SRC_PATH}/src/lib/

ENABLE_HBPLAYER  = yes
ENABLE_BPU  = yes
ENABLE_MULTI_MEDIA = yes

CFLAGS += -Wno-int-to-pointer-cast -Wno-pointer-to-int-cast -Wno-sizeof-pointer-memaccess
CFLAGS += -w
CXXFLAGS += -w
LDFLAGS := -L${OUT_DIR} ${LDFLAGS}
LDFLAGS += -L./lib/gtest
LDFLAGS += -L./lib/

INCS := -I${SRC_PATH}/src/include ${INCS}
INCS += -I./00_test_inc
INCS += -I./include/hbdk
INCS += -I${DEPLOY_ROOTFS_DEV_DIR}/usr/include/
INCS += -I${DEPLOY_ROOTFS_DEV_DIR}/include/
INCS += -I${OUTPUT_HBROOTFS_DIR}/include/


ifneq ($(DEPLOY_ROOTFS_DEV_DIR),)
INCS += -I$(DEPLOY_ROOTFS_DEV_DIR)/usr/include/cjson
endif

LIBS += -lpthread -ldl -lgtest -lgtest_main
LIBS += -lcam
LIBS +=	-lvpf -lalog -lvio -lhbmem -lstdc++ -lgdcbin -lvpfhl
LIBS += -lcjson


ifeq ($(ENABLE_MULTI_MEDIA), yes)
    CFLAGS += -DENABLE_MULTI_MEDIA
    CXXFLAGS += -DENABLE_MULTI_MEDIA
    INCS += -I$(TARGET_TMPROOTFS_DIR)/include/libmm
    LIBS += -lmultimedia -lavformat -lavcodec -lavutil -lswresample

endif

ifeq ($(ENABLE_HBPLAYER), yes)
    CFLAGS += -DENABLE_HBPLAYER
    CXXFLAGS += -DENABLE_HBPLAYER
    LIBS   += -lhbplayer
endif

CFLAGS += -DJ6E_PROJECT
CXXFLAGS += -DJ6E_PROJECT

SOURCES += vpm_test.cpp \
		   utils/bpu_process.c \
		   utils/stitch_process.c \
		   utils/cJSON.c \
		   utils/iar_draw.c \
		   utils/vin_handle.c \
		   utils/buf_queue.c \
		   utils/list_j5_vio.c \
		   utils/yuv_draw_rect.c \
		   utils/common_utils.c \
		   utils/dp_worker.c \
		   utils/gdc_json_parser.c \
		   utils/md5.c \
		   utils/buf_info_convert.c\
		   utils/frame_info_state_check.c\
		   utils/pr_comp.c\

SOURCES += $(wildcard ./01_vio/*.cpp)
SOURCES += $(wildcard ./02_pym/*.cpp)
SOURCES += $(wildcard ./03_gdc/*.cpp)
SOURCES += $(wildcard ./04_get_data/*.cpp)
SOURCES += $(wildcard ./04_get_data/00_get_data_conditional/*.cpp)
SOURCES += $(wildcard ./05_isp/*.cpp)
SOURCES += $(wildcard ./07_get_param/*.cpp)
SOURCES += $(wildcard ./09_test_utilities/*.c)
SOURCES += $(wildcard ./10_api_loops_test/cimdma/*.cpp)
SOURCES += $(wildcard ./13_stitch/*.cpp)

$(info $(SOURCES))


$(shell mkdir -p ${OUT_DIR}/src/utils/)
OBJS=$(patsubst %.c,${OUT_DIR}/%.o,$(patsubst %.cpp,${OUT_DIR}/%.o,$(SOURCES)))

$(info $(OBJS))


build: $(target)

$(target): $(OBJS)
	$(Q)mkdir -p $(abspath $(dir $@))
	$(Q)echo CC $@
	$(Q)$(CC) $(CFLAGS) $(INCS) $^ $(LDFLAGS) $(LIBS) -o $@

${OUT_DIR}/%.o: %.c
	$(Q)mkdir -p $(abspath $(dir $@))
	$(Q)echo CC $@
	$(Q)$(CC) $(INCS) $(CFLAGS) -c $< $(LDFLAGS) $(LIBS) -o $@

${OUT_DIR}/%.o : %.cpp
	$(Q)mkdir -p $(abspath $(dir $@))
	$(Q)echo CXX $@
	$(Q)$(CXX) $(INCS) $(CXXFLAGS) -c $< $(LDFLAGS) $(LIBS) -o $@


clean:
	rm -rf ${OUT_DIR}/*.o $(target)

install:
	$(Q)install -d ${TEST_INSTALL_DIR}/testcase/S09_VPS/bin/
	install -m 0755 $(target) ${TEST_INSTALL_DIR}/testcase/S09_VPS/bin/
	$(Q)install -d ${TEST_INSTALL_DIR}/testcase/S09_VPS/testsuite/
#	cp -r   ${SH_FILE} ${TEST_INSTALL_DIR}/testcase/S09_VPS/testsuite/

endif
