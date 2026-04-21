ifneq ($(KERNEL_VER),)
OUT_DIR = ${MODULE_OUT_DIR}/lib/

.PHONY: build install clean

PRODUCT := J6
SUBSYS_NAME  = MUXER
$(info "[PRODUCT $(PRODUCT)]")
USER_API_VERSION_MAJOR := 1
USER_API_VERSION_MINOR := 1
USER_API_VERSION_PATCH := 3

DEFINES += -D$(PRODUCT) -DSUBSYS_NAME=${SUBSYS_NAME}
DEFINES += -DUSER_API_VERSION_MAJOR=${USER_API_VERSION_MAJOR}
DEFINES += -DUSER_API_VERSION_MINOR=${USER_API_VERSION_MINOR}
DEFINES += -DUSER_API_VERSION_PATCH=${USER_API_VERSION_PATCH}

LINKNAME = libffmedia.so
SONAME = $(LINKNAME).$(USER_API_VERSION_MAJOR)
RELNAME = $(SONAME).$(USER_API_VERSION_MINOR).$(USER_API_VERSION_PATCH)
LIB_SO = ${OUT_DIR}/$(RELNAME)

USE_PTHREAD      = yes
USE_FFMPEG       = yes

UNAME = $(shell uname -a)
ifneq (,$(findstring i386, $(UNAME)))
    USE_32BIT = yes
endif

ifeq ($(USE_32BIT), yes)
    PLATFORM    = nativelinux
else
    PLATFORM    = nativelinux_64bit
endif

ifeq ($(USE_PTHREAD), yes)
    LIBS  += -lpthread
endif

CFLAGS += $(DEFINES) -O3 -fPIC -shared -Wno-format -Wno-deprecated-declarations
LDFLAGS := -L${OUT_DIR} -L${OUT_DIR}/.. -L${SRC_PATH}/lib/ -L${DEPLOY_ROOTFS_DEV_DIR}/usr/lib/aarch64-linux-gnu/ ${LDFLAGS}
INCS := -I${SRC_PATH} \
		-I${SRC_PATH}/inc \
		-I${SRC_PATH}/lib \
		-I${SRC_PATH}/src \
		-I${DEPLOY_ROOTFS_DEV_DIR}/include/ \
		-I${SRC_PATH}/../liblog/include \
		${INCS}
SYSTEM_LOG_FILE = ${OUTPUT_HBROOTFS_DIR}/include/logging.h
ifneq ($(wildcard $(SYSTEM_LOG_FILE)),)
    CFLAGS += -DENABLE_SYSTEM_LOG -DALOG_SUPPORT
    LIBS += -lalog
endif
LIBS += -lavformat -lavcodec -lavutil -lswresample

SUB_DIRS  := common \
			 ffmpeg_media_muxer \
			 ffmpeg_audio \
			 ffmpeg_audio/dec \
			 ffmpeg_audio/enc  

SRCS     = $(wildcard *.c)
SRCS     += $(foreach subdir, $(SUB_DIRS), $(wildcard $(subdir)/*.c))
OBJS     = $(addprefix ${OUT_DIR}/, $(patsubst %.c, %.o, ${SRCS}))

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
	$(foreach name, $(SUB_DIRS), \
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
endif

ifeq ($(HB_PKG_LIBMM_DEV_DEB), y)
	$(Q)install -d ${MODULE_DEV_DIR}/usr/hobot/lib/
	install $(LIB_SO) -m 644 ${MODULE_DEV_DIR}/usr/hobot/lib/
	ln -srf ${MODULE_DEV_DIR}/usr/hobot/lib/$(RELNAME) \
		${MODULE_DEV_DIR}/usr/hobot/lib/$(SONAME)
	ln -srf ${MODULE_DEV_DIR}/usr/hobot/lib/$(RELNAME) \
		${MODULE_DEV_DIR}/usr/hobot/lib/$(LINKNAME)
endif

	@if [ -n "${OUTPUT_HBROOTFS_DIR}" ]; then \
		mkdir -p ${OUTPUT_HBROOTFS_DIR}/usr/lib/; \
		ln -rsf $(LIB_SO) ${OUTPUT_HBROOTFS_DIR}/usr/lib/${LINKNAME}; \
	fi

else	# qnx
include Makefile.qnx
endif