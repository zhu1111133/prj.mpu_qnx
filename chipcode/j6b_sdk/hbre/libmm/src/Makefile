ifneq ($(KERNEL_VER),)
OUT_DIR = ${MODULE_OUT_DIR}/src/

.PHONY: build install clean

PRODUCT := J6
USER_API_VERSION_MAJOR := 1
USER_API_VERSION_MINOR := 2
USER_API_VERSION_PATCH := 3

DEFINES += -D$(PRODUCT)
DEFINES += -DUSER_API_VERSION_MAJOR=${USER_API_VERSION_MAJOR}
DEFINES += -DUSER_API_VERSION_MINOR=${USER_API_VERSION_MINOR}
DEFINES += -DUSER_API_VERSION_PATCH=${USER_API_VERSION_PATCH}

LINKNAME = libmultimedia.so
SONAME = $(LINKNAME).$(USER_API_VERSION_MAJOR)
RELNAME = $(SONAME).$(USER_API_VERSION_MINOR).$(USER_API_VERSION_PATCH)
LIB_SO = ${OUT_DIR}/$(RELNAME)
H_FILE = ${SRC_PATH}/inc/hb_media_basic_types.h ${SRC_PATH}/inc/hb_media_codec.h ${SRC_PATH}/inc/hb_media_error.h ${SRC_PATH}/inc/hb_media_muxer.h ${SRC_PATH}/inc/hb_media_recorder.h

ifeq ($(HR_TARGET_PROJECT), x5)
FIRMWARE_FILE = ${SRC_PATH}/firmware/x5/chagall.bin
else ifeq ($(HR_TARGET_PROJECT), j6p)
FIRMWARE_FILE = ${SRC_PATH}/firmware/j6p/chagall.bin
else ifeq ($(HR_TARGET_PROJECT), j6b)
FIRMWARE_FILE = ${SRC_PATH}/firmware/j6b/chagall.bin
else
FIRMWARE_FILE = ${SRC_PATH}/firmware/chagall.bin
endif

USE_PTHREAD      = yes
ENABLE_JPEG      = yes
ENABLE_AUDIO     = yes
ENABLE_MUXER     = yes
ENABLE_RECORDER  = yes

ifeq ($(ENABLE_JPEG), yes)
    DEFINES += -DENABLE_JPEG
endif

ifeq ($(ENABLE_AUDIO), yes)
    DEFINES += -DENABLE_AUDIO
endif

ifeq ($(ENABLE_MUXER), yes)
    DEFINES += -DENABLE_MUXER
endif

ifeq ($(ENABLE_RECORDER), yes)
    DEFINES += -DENABLE_RECODER
    LIBS += -ldl
endif

ifeq ($(USE_PTHREAD), yes)
    LIBS  += -lpthread
endif

ifneq ($(ENABLE_RT_PATCH), false)
    DEFINES += -DCONFIG_PREEMPT_RT
endif

CFLAGS += $(DEFINES) -O3 -fPIC -shared -Wno-format -Wl,--fatal-warning
LDFLAGS := -L${OUT_DIR} -L${OUT_DIR}/.. -L${SRC_PATH}/src/ ${LDFLAGS}
INCS := -I${SRC_PATH} \
		-I${SRC_PATH}/inc \
		-I${SRC_PATH}/lib \
		-I${SRC_PATH}/src \
		-I${SRC_PATH}/src/utils \
		-I${SRC_PATH}/src/jdi \
		-I${SRC_PATH}/src/jdi/linux \
		-I${SRC_PATH}/src/jpuapi \
		-I${SRC_PATH}/src/jpuapi/codaj12/ \
		-I${SRC_PATH}/src/vpuapi \
		-I${SRC_PATH}/src/vpuapi/wave5 \
		-I${SRC_PATH}/src/vpuapi/wave4 \
		-I${SRC_PATH}/src/vdi \
		-I${DEPLOY_ROOTFS_DEV_DIR}/include/ \
		-I${SRC_HBRE_DIR}/camsys/libvpf/src/vpf/ \
		${INCS}

SYSTEM_LOG_FILE = ${OUTPUT_HBROOTFS_DIR}/include/logging.h
ifneq ($(wildcard $(SYSTEM_LOG_FILE)),)
    CFLAGS += -DENABLE_SYSTEM_LOG -DALOG_SUPPORT
    LIBS += -lalog
endif
LIBS += -lhbmem

ifeq ($(ENABLE_RECORDER), yes)
	LIBS += -ldl
endif

SUB_DIRS  := jdi/linux \
			 jpuapi/codaj12 \
			 media_codec \
			 media_codec/component \
			 media_codec/component/video_component_encoder \
			 media_codec/component/video_component_decoder \
			 media_codec/component/jpeg_component_encoder \
			 media_codec/component/jpeg_component_decoder \
			 media_codec/component/audio_component_encoder \
			 media_codec/component/audio_component_decoder \
			 media_muxer \
			 utils \
			 vdi/linux \
			 vpuapi/wave5 \
			 vpuapi/wave5/wave \
			 vpuapi/wave4/common \
			 vpuapi/wave4/wave \
			 ../lib/yuv2yuv
ifeq ($(ENABLE_RECORDER), yes)
    SUB_DIRS += media_recorder
endif
SUB_DIRS_ALL := $(SUB_DIRS) \
             utils/misc \
             utils/comparator

SRCS = $(wildcard *.c)
SRCS += $(foreach subdir, $(SUB_DIRS), $(wildcard $(subdir)/*.c))
SRCS += utils/main_helper.c                \
        utils/vpuhelper.c                  \
        utils/jpuhelper.c                  \
        utils/misc/cfgParser.c                  \
        utils/misc/cnm_video_helper.c           \
        utils/misc/datastructure.c              \
        utils/misc/debug.c                      \
        utils/misc/bw_monitor.c                 \
        utils/misc/pf_monitor.c                 \
        utils/misc/pbu.c						\
		utils/comparator/comparator.c			\
		utils/comparator/bin_comparator_impl.c	\
		utils/comparator/yuv_comparator_impl.c
OBJS = $(addprefix ${OUT_DIR}/, $(patsubst %.c, %.o, ${SRCS}))

build: SUB_DIR $(LIB_SO)

SUB_DIR:
	$(foreach name, $(SUB_DIRS),\
		${MAKE} -C $(name) ||\
		{ echo $$?; echo "Make $(name) failed!"; exit 1; };\
	)

$(LIB_SO): $(OBJS)
	$(Q)mkdir -p $(abspath $(dir $@))
	$(Q)echo CC $@
	$(Q)$(CC) $(CFLAGS_DYNAMIC) $(INCS) $^ $(LDFLAGS) $(LIBS) -Wl,-soname,$(SONAME) -o $@ -fPIC -shared
	ln -rsf $@ ${OUT_DIR}/$(LINKNAME)

${OUT_DIR}/%.o: %.c
	$(Q)mkdir -p $(abspath $(dir $@))
	$(Q)echo CC $@
	$(Q)${CC} $(INCS) $(CFLAGS) -c $< -o $@

clean:
	$(foreach name, $(SUB_DIRS_ALL),\
        ${MAKE} clean -C $(name) ||\
		{ echo $$?; echo "Make clean $(name) failed!"; exit 1; };\
    )
	rm -rf ${OUT_DIR}/*.o $(LIB_SO)

install:
ifeq ($(HB_PKG_LIBMM_RUNTIME_DEB), y)
	$(Q)install -d ${MODULE_RUNTIME_DIR}/usr/hobot/lib/
	install $(LIB_SO) -m 644 $${MODULE_RUNTIME_DIR}/usr/hobot/lib/
	ln -srf ${MODULE_RUNTIME_DIR}/usr/hobot/lib/$(RELNAME) \
		${MODULE_RUNTIME_DIR}/usr/hobot/lib/$(SONAME)
	$(Q)install -d ${MODULE_RUNTIME_DIR}/usr/hobot/lib/firmware/libmm/
	install ${FIRMWARE_FILE} -m 644 ${MODULE_RUNTIME_DIR}/usr/hobot/lib/firmware/libmm/
endif

ifeq ($(HB_PKG_LIBMM_DEV_DEB), y)
	$(Q)install -d ${MODULE_DEV_DIR}/usr/hobot/lib/
	install $(LIB_SO) -m 644 ${MODULE_DEV_DIR}/usr/hobot/lib/
	ln -srf ${MODULE_DEV_DIR}/usr/hobot/lib/$(RELNAME) \
		${MODULE_DEV_DIR}/usr/hobot/lib/$(SONAME)
	ln -srf ${MODULE_DEV_DIR}/usr/hobot/lib/$(RELNAME) \
		${MODULE_DEV_DIR}/usr/hobot/lib/$(LINKNAME)

	$(Q)install -d ${MODULE_DEV_DIR}/usr/hobot/include/
	install ${H_FILE} ${MODULE_DEV_DIR}/usr/hobot/include/
endif

	@if [ -n "${OUTPUT_HBROOTFS_DIR}" ]; then \
		mkdir -p ${OUTPUT_HBROOTFS_DIR}/usr/lib/; \
		ln -rsf $(LIB_SO) ${OUTPUT_HBROOTFS_DIR}/usr/lib/${LINKNAME}; \
		ln -rsf ${SRC_PATH}/inc/hb_media_basic_types.h ${OUTPUT_HBROOTFS_DIR}/include/hb_media_basic_types.h; \
		ln -rsf ${SRC_PATH}/inc/hb_media_codec.h ${OUTPUT_HBROOTFS_DIR}/include/hb_media_codec.h; \
		ln -rsf ${SRC_PATH}/inc/hb_media_error.h ${OUTPUT_HBROOTFS_DIR}/include/hb_media_error.h; \
		ln -rsf ${SRC_PATH}/inc/hb_media_muxer.h ${OUTPUT_HBROOTFS_DIR}/include/hb_media_muxer.h; \
		ln -rsf ${SRC_PATH}/inc/hb_media_recorder.h ${OUTPUT_HBROOTFS_DIR}/include/hb_media_recorder.h; \
	fi

else	# qnx
include Makefile.qnx
endif
