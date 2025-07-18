ifdef KERNEL_VER
OUT_DIR = ${MODULE_OUT_DIR}/src

.PHONY: all clean build install deb
all: build install deb

LIBFUSA_VERSION_MAJOR := 1
LIBFUSA_VERSION_MINOR := 0
LIBFUSA_VERSION_PATCH := 1

LINKNAME = libstlservice.so
SONAME = $(LINKNAME).$(LIBFUSA_VERSION_MAJOR)
RELNAME = $(SONAME).$(LIBFUSA_VERSION_MINOR).$(LIBFUSA_VERSION_PATCH)

SRCS = $(filter-out ./stl_service_qnx.c ./hobot-uio.c, $(wildcard ./*.c))
OBJS     = $(addprefix ${OUT_DIR}/, $(patsubst %.c, %.o, ${SRCS}))

LIB_SO = ${OUT_DIR}/$(RELNAME)
OBJECT = $(LIB_SO)

CFLAGS += -Wall
CXXFLAGS += -Wall
CFLAGS_DYNAMIC += -fPIC -shared
CFLAGS_STATIC += -rcs
LDFLAGS := -L${MODULE_OUT_DIR}/lib  -L${MODULE_OUT_DIR}/../diaglib/src -L${OUTPUT_HBROOTFS_DIR}/usr/lib ${LDFLAGS} \
			-L${MODULE_OUT_DIR}/../../stl/sample_stl/ \
			-L${MODULE_OUT_DIR}/../../stl/vdsp_stl/ \
			-L${MODULE_OUT_DIR}/../../stl/apbtimer_stl/ \
			-L${MODULE_OUT_DIR}/../../stl/mmc_stl/ \
			-L${MODULE_OUT_DIR}/../../stl/hwspinlock_stl/ \
			-L${MODULE_OUT_DIR}/../../stl/mailbox_stl/ \
			-L${MODULE_OUT_DIR}/../../stl/mdma_stl/ \
			-L${MODULE_OUT_DIR}/../../stl/eth_stl/ \
			-L${MODULE_OUT_DIR}/../../stl/spi_stl/ \
			-L${MODULE_OUT_DIR}/../../stl/xpcs_stl/ \
			-L${MODULE_OUT_DIR}/../../stl/gpio_stl/

INCS := -I${OUTPUT_HBROOTFS_DIR}/include \
		-I${SRC_PATH}/diaglib/include ${INCS} -I$(MODULE_OUT_DIR)/inc/ -I$(shell pwd)/../inc/ \
		-I$(MODULE_OUT_DIR)/../../stl/sample_stl/ \
		-I$(MODULE_OUT_DIR)/../../stl/vdsp_stl/ \
		-I$(MODULE_OUT_DIR)/../../stl/apbtimer_stl/ \
		-I$(MODULE_OUT_DIR)/../../stl/mmc_stl/ \
		-I$(MODULE_OUT_DIR)/../../stl/hwspinlock_stl/ \
		-I$(MODULE_OUT_DIR)/../../stl/mailbox_stl/ \
		-I${MODULE_OUT_DIR}/../../stl/mdma_stl/ \
		-I${MODULE_OUT_DIR}/../../stl/eth_stl/ \
		-I${MODULE_OUT_DIR}/../../stl/spi_stl/ \
		-I${MODULE_OUT_DIR}/../../stl/xpcs_stl/ \
		-I${MODULE_OUT_DIR}/../../stl/gpio_stl/

LIBS := -lsample_stl \
 		-lvdsp_stl \
 		-lapbtimer_stl \
 		-lmmc_stl \
 		-lhwspinlock_stl \
 		-lmailbox_stl \
		-lmdma_stl \
		-leth_stl \
		-lspi_stl \
		-lxpcs_stl \
		-lgpio_stl \

LIBS += -ldiaglib -lpthread -lalog -lrt -pthread

build:	$(OBJECT)
$(LIB_SO): $(OBJS)
	$(Q)mkdir -p $(abspath $(dir $@))
	$(Q)echo CC $@
	$(Q)$(CC) $(CFLAGS_DYNAMIC) $(INCS) $^ $(LDFLAGS) $(LIBS) -Wl,-soname,$(SONAME) -o $@
	ln -rsf $@ ${OUT_DIR}/$(LINKNAME)

${OUT_DIR}/%.o: %.c
	$(Q)mkdir -p $(abspath $(dir $@))
	$(Q)echo CC $@
	$(Q)${CC} -c $< -o $@  $(CFLAGS) $(INCS) -fPIC

install:
ifeq ($(HB_PKG_STL_SERVICE_RUNTIME_DEB), y)
	$(Q)install -d ${MODULE_RUNTIME_DIR}/usr/lib/aarch64-linux-gnu/
	install $(LIB_SO) -m 644 ${MODULE_RUNTIME_DIR}/usr/lib/aarch64-linux-gnu/
	ln -srf ${MODULE_RUNTIME_DIR}/usr/lib/aarch64-linux-gnu/$(RELNAME) \
		${MODULE_RUNTIME_DIR}/usr/lib/aarch64-linux-gnu/$(SONAME)
endif

ifeq ($(HB_PKG_STL_SERVICE_DEV_DEB), y)
	$(Q)install -d ${MODULE_DEV_DIR}/usr/lib/aarch64-linux-gnu/
	install $(LIB_SO) -m 644 ${MODULE_DEV_DIR}/usr/lib/aarch64-linux-gnu/
	ln -srf ${MODULE_DEV_DIR}/usr/lib/aarch64-linux-gnu/$(RELNAME) ${MODULE_DEV_DIR}/usr/lib/aarch64-linux-gnu/$(SONAME)
	ln -srf ${MODULE_DEV_DIR}/usr/lib/aarch64-linux-gnu/$(RELNAME) ${MODULE_DEV_DIR}/usr/lib/aarch64-linux-gnu/$(LINKNAME)

	$(Q)install -d ${MODULE_DEV_DIR}/usr/include/android/
endif

	@if [ -n "${OUTPUT_HBROOTFS_DIR}" ]; then \
		mkdir -p ${OUTPUT_HBROOTFS_DIR}/usr/lib/; \
		mkdir -p ${OUTPUT_HBROOTFS_DIR}/include/android/; \
		ln -srf $(LIB_SO) ${OUTPUT_HBROOTFS_DIR}/usr/lib/$(SONAME); \
		ln -srf ${SRC_PATH}/inc/stl_service.h ${OUTPUT_HBROOTFS_DIR}/include/stl_service.h; \
	fi

clean:
	rm -rf ${MODULE_OUT_DIR}/*
	rm -f ${PRODUCT_DEB_DIR}/*/${MODULE_NAME}*.deb
	rm -f ${PRODUCT_DEB_DIR}/*/${MODULE_NAME}*.tar.xz
endif
