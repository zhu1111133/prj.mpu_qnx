ifeq (${BUILD_OUTPUT_PATH},)
export BUILD_OUTPUT_PATH=$(shell pwd)
endif

OUT_DIR = ${MODULE_OUT_DIR}/src
SUB_MODULE_OUT_DIR = $(OUT_DIR)

.PHONY: build install clean

LIB_VERSION_MAJOR := 1
LIB_VERSION_MINOR := 0
LIB_VERSION_PATCH := 0

LINKNAME = libtxser_adapter.so
SONAME = $(LINKNAME).$(LIB_VERSION_MAJOR)
RELNAME = $(SONAME).$(LIB_VERSION_MINOR).$(LIB_VERSION_PATCH)

LIB_NAME_A = libtxser_adapter.a

H_FILE = ${SRC_PATH}/inc/public/hbn_txser_adapter_interface.h

SRCS = $(wildcard ./*.c)
SRCS += $(wildcard ./common/*.c)

OBJS = $(addprefix ${OUT_DIR}/, $(patsubst %.c, %.o, ${SRCS}))

OBJECT := ${OUT_DIR}/hbpkg

LIB_SO = ${OUT_DIR}/$(RELNAME)

OBJECT = $(LIB_SO)
ifeq (${J6E}, y)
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
INCS += -I${SRC_PATH}/inc/public/ \
	-I${SRC_PATH}/inc/private/ \
	-I${SRC_PATH}/../libcam/src/inc/private/ \
	-I${SRC_PATH}/../libcam/src/inc/develop/ \
	-I${SRC_PATH}/../libcam/include/ \
	-I${SRC_PATH}/../libvpf/include/ \
	-I${SRC_PATH}/../libvpf/src/vpf/ \
	-I${SRC_PATH}/../libvpf/src/vpf/utils/ \
	-I${SRC_PATH}/../libvpf/src/vpf/gdc/ \
	-I${SRC_PATH}/../libvpf/src/vpf/idu/ \
	-I${SRC_PATH}/../include/ \


ifneq ($(DEPLOY_ROOTFS_DEV_DIR),)
INCS += -I$(DEPLOY_ROOTFS_DEV_DIR)/usr/include/cjson
endif

LIBS += -lvpf -lcam -lalog -ldl -lpthread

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
ifeq ($(HB_PKG_TXSER_ADAPTER_RUNTIME_DEB), y)
	$(Q)install -d ${MODULE_RUNTIME_DIR}/usr/hobot/lib/
	install $(LIB_SO) -m 644 ${MODULE_RUNTIME_DIR}/usr/hobot/lib/
	ln -srf ${MODULE_RUNTIME_DIR}/usr/hobot/lib/$(RELNAME) \
		${MODULE_RUNTIME_DIR}/usr/hobot/lib/$(SONAME)
	ln -srf ${MODULE_RUNTIME_DIR}/usr/hobot/lib/$(RELNAME) \
		${MODULE_RUNTIME_DIR}/usr/hobot/lib/$(LINKNAME)
endif


ifeq ($(HB_PKG_TXSER_ADAPTER_DEV_DEB), y)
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
		ln -sf ${SRC_PATH}/inc/public/hbn_txser_adapter_interface.h ${OUTPUT_HBROOTFS_DIR}/include/hbn_txser_adapter_interface.h; \
	fi \

	$(foreach name, $(SUB_DIRS),\
		${MAKE} install -C $(name) || { echo $$?; echo "Make $(name) failed!"; exit 1; };\
	)