OUT_DIR = ${MODULE_OUT_DIR}/src

.PHONY: build install clean

ENABLE_HBPLAYER  = yes
ENABLE_BPU  = no
ENABLE_MULTI_MEDIA  = no

BIN_NAME = vio_typical_sample
OBJECT := ${MODULE_OUT_DIR}/$(BIN_NAME)

USER_API_VERSION_MAJOR := 1
USER_API_VERSION_MINOR := 0
USER_API_VERSION_PATCH := 0

DEFINES += -DUSER_API_VERSION_MAJOR=${USER_API_VERSION_MAJOR}
DEFINES += -DUSER_API_VERSION_MINOR=${USER_API_VERSION_MINOR}
DEFINES += -DUSER_API_VERSION_PATCH=${USER_API_VERSION_PATCH}

SRCS = $(wildcard ./*.c) $(wildcard ./*.cpp)
CFLAGS += -Wall $(DEFINES)
CXXFLAGS += -Wall $(DEFINES)
LDFLAGS := -L${SRC_PATH}/third_party/json/lib -L${OUTPUT_HBROOTFS_DIR}/usr/lib ${LDFLAGS}
LDFLAGS += -L${SRC_PATH}/lib
LDFLAGS += -Wl,-rpath,.:../lib
INCS := -I${OUTPUT_HBROOTFS_DIR}/../../../hbre/camsys/libvio/include/ $(INCS)
INCS += -I${SRC_PATH}/src/include
LIBS += -lvio -lpthread -lalog -lhbmem

ifeq ($(ENABLE_HBPLAYER), yes)
    SRCS += utils/buf_info_convert.c
    CFLAGS += -DENABLE_HBPLAYER
    CXXFLAGS += -DENABLE_HBPLAYER
    LIBS += -lhbplayer
endif

ifeq ($(ENABLE_BPU), yes)
    SRCS += utils/buf_info_convert.c \
            utils/bpu_dnn.cpp \
            utils/yuv_draw_rect.c
    INCS += -I${SRC_PATH}/src/include/ucp/include/
    CFLAGS += -DENABLE_BPU
    CXXFLAGS += -DENABLE_BPU
    LIBS += -lbpu -ldnn -lopencv_world -lhlog -lhbucp
endif

ifeq ($(ENABLE_MULTI_MEDIA), yes)
    SRCS += utils/codec_common.c \
            utils/codec_venc.c
    CFLAGS += -DENABLE_MULTI_MEDIA
    CXXFLAGS += -DENABLE_MULTI_MEDIA
    INCS += -I${OUTPUT_HBROOTFS_DIR}/../../../hbre/libmm/inc
    INCS += -I${DEPLOY_ROOTFS_DEV_DIR}/usr/include/
    INCS += -I${DEPLOY_ROOTFS_DEV_DIR}/include/
    LIBS += -lmultimedia -lavformat -lavcodec -lavutil -lswresample
endif
ifneq ($(DEPLOY_ROOTFS_DEV_DIR),)
INCS += -I$(DEPLOY_ROOTFS_DEV_DIR)/usr/include/cjson
endif
LIBS += -lvpf -lvio -lpthread -lalog -lhbmem -lcjson

SRCS += utils/utils.c
SRCS += utils/stitch_process.c
SRCS += utils/buf_queue.c
SRCS += utils/list.c
SRCS += utils/dp_worker.c

INCS += -I${DEPLOY_ROOTFS_DEV_DIR}/usr/include/cjson
LIBS += -lidu
CFLAGS += -Wno-implicit-fallthrough -DCONFIG_HOBOT_CHIP_J6X -g  -D_GNU_SOURCE
CXXFLAGS += -DCONFIG_HOBOT_CHIP_J6X

OBJS = $(addprefix ${OUT_DIR}/, $(patsubst %.c, %.o, $(filter %.c, ${SRCS}))) \
       $(addprefix ${OUT_DIR}/, $(patsubst %.cpp, %.o, $(filter %.cpp, ${SRCS})))

build: ${OBJECT}

$(OBJECT): $(OBJS)
	$(Q)mkdir -p $(abspath $(dir $@))
	$(Q)echo CXX $@
	$(Q)${CXX} ${CFLAGS} ${INCS} $^ ${LDFLAGS} $(LIBS) -o $@

${OUT_DIR}/%.o: %.c
	$(Q)mkdir -p $(abspath $(dir $@))
	$(Q)echo CXX $@
	$(Q)${CXX} $(INCS) $(CFLAGS) -c $< -o $@

${OUT_DIR}/%.o: %.cpp
	$(Q)mkdir -p $(abspath $(dir $@))
	$(Q)echo CXX $@
	$(Q)$(CXX) $(INCS) $(CXXFLAGS) -c $< -o $@

clean:
	rm -rf ${OUT_DIR}/*.o $(OBJECT)

install:
	$(Q)install -d ${TEST_INSTALL_DIR}/sample/S83_Sample/S83E06_Tros/vio_typical_sample/bin/
	$(Q)install -m 0755 $(OBJECT) ${TEST_INSTALL_DIR}/sample/S83_Sample/S83E06_Tros/vio_typical_sample/bin/
	$(Q)install -m 0755 *.sh ${TEST_INSTALL_DIR}/sample/S83_Sample/S83E06_Tros/vio_typical_sample/bin/
	$(Q)cp -rf ../cfg ${TEST_INSTALL_DIR}/sample/S83_Sample/S83E06_Tros/vio_typical_sample
	$(Q)cp -rf ../res ${TEST_INSTALL_DIR}/sample/S83_Sample/S83E06_Tros/vio_typical_sample
	$(Q)cp -rf ../lib ${TEST_INSTALL_DIR}/sample/S83_Sample/S83E06_Tros/vio_typical_sample
