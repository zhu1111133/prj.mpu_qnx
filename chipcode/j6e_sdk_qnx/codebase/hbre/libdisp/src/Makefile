ifeq (${BUILD_OUTPUT_PATH},)
export BUILD_OUTPUT_PATH=$(shell pwd)
endif

OUT_DIR = ${MODULE_OUT_DIR}/src
SUB_MODULE_OUT_DIR = $(OUT_DIR)

.PHONY: build install clean

LIB_VERSION_MAJOR := 1
LIB_VERSION_MINOR := 0
LIB_VERSION_PATCH := 0

LINKNAME = libidu.so
SONAME = $(LINKNAME).$(LIB_VERSION_MAJOR)
RELNAME = $(SONAME).$(LIB_VERSION_MINOR).$(LIB_VERSION_PATCH)

LIB_NAME_A = libidu.a

H_FILE = ${SRC_PATH}/inc/idu_interface.h \
	${SRC_PATH}/inc/hb_disp_interface.h \

SRCS = $(wildcard ./*.c)
SRCS += $(wildcard ./adapter/*.c)
SRCS += $(wildcard ./adapter/utility/*.c)

OBJS = $(addprefix ${OUT_DIR}/, $(patsubst %.c, %.o, ${SRCS}))

OBJECT := ${OUT_DIR}/hbpkg

LIB_SO = ${OUT_DIR}/$(RELNAME)

OBJECT = $(LIB_SO)
ifeq ($(filter y,$(J6E) $(J6P)),y)
	CFLAGS += -Wall -DCONFIG_HOBOT_CHIP_J6X
	CXXFLAGS += -Wall -DCONFIG_HOBOT_CHIP_J6X
else
	CFLAGS += -Wall -DCONFIG_HOBOT_CHIP_J5
	CXXFLAGS += -Wall -DCONFIG_HOBOT_CHIP_J5
endif

CFLAGS_DYNAMIC += -fPIC -shared
CFLAGS_STATIC += -rcs
LDFLAGS := -L${SRC_PATH}/../camsys/libvpf/src/ ${LDFLAGS}
INCS := -I${SRC_PATH}/inc $(INCS)
INCS +=	-I${SRC_PATH}/../camsys/libvpf/include \
	-I${SRC_PATH}/../camsys/libvpf/src/vpf \
	-I${SRC_PATH}/../camsys/libvpf/src/vpf/idu \
	-I${SRC_PATH}/../camsys/libvpf/src/vpf/utils \
	-I${SRC_PATH}/../liblog/include \
	-I${SRC_PATH}/src/adapter \
	-I${SRC_PATH}/src/adapter/utility \

ifneq ($(DEPLOY_ROOTFS_DEV_DIR),)
INCS += -I$(DEPLOY_ROOTFS_DEV_DIR)/usr/include/cjson
endif

LIBS += -lvpf -lalog -lhbmem -ldl -lpthread

export SUB_MODULE_OUT_DIR

build: $(LIB_SO)

$(LIB_SO): $(OBJS)
	$(Q)mkdir -p $(abspath $(dir $@))
	$(Q)echo CC $@
	$(Q)$(CC) $(CFLAGS_DYNAMIC) $(INCS) $^ $(LDFLAGS) $(LIBS) -Wl,-soname,$(SONAME) -o $@
	ln -rsf $@ ${OUT_DIR}/$(LINKNAME)

${OUT_DIR}/%.o: %.c
	$(Q)mkdir -p $(abspath $(dir $@))
	$(Q)echo CC $@
	$(Q)${CC} $(INCS) $(CFLAGS_DYNAMIC) $(CFLAGS) -c $< -o $@

clean:
	@$(foreach name, $(SUB_DIRS),\
		$(Q)${MAKE} -C $(name) clean;\
	)

	rm -rf *.o $(OBJECT)

install:
ifeq ($(HB_PKG_LIBDISP_RUNTIME_DEB), y)
	$(Q)install -d ${MODULE_RUNTIME_DIR}/usr/hobot/lib/
	install $(LIB_SO) -m 644 ${MODULE_RUNTIME_DIR}/usr/hobot/lib/
	ln -srf ${MODULE_RUNTIME_DIR}/usr/hobot/lib/$(RELNAME) \
		${MODULE_RUNTIME_DIR}/usr/hobot/lib/$(SONAME)
endif


ifeq ($(HB_PKG_LIBDISP_DEV_DEB), y)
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
		ln -sf $(LIB_SO) ${OUTPUT_HBROOTFS_DIR}/usr/lib/${LINKNAME}; \
		ln -sf ${SRC_PATH}/inc/hb_disp_interface.h ${OUTPUT_HBROOTFS_DIR}/include/hb_disp_interface.h; \
		ln -sf ${SRC_PATH}/inc/idu_interface.h ${OUTPUT_HBROOTFS_DIR}/include/idu_interface.h;	\
	fi \

	$(foreach name, $(SUB_DIRS),\
		${MAKE} install -C $(name) || { echo $$?; echo "Make $(name) failed!"; exit 1; };\
	)