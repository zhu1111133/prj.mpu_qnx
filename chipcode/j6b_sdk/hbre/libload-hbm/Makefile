include Makefile.in
$(shell mkdir -p ${MODULE_OUT_DIR})
$(shell mkdir -p ${MODULE_OUT_DIR}/src)
HBLOADHBM_VERSION_MAJOR := 1
HBLOADHBM_VERSION_MINOR := 0
HBLOADHBM_VERSION_PATCH := 0

SONAME = libload-hbm.so.$(HBLOADHBM_VERSION_MAJOR).$(HBLOADHBM_VERSION_MINOR).$(HBLOADHBM_VERSION_PATCH)
SOVERSION = libload-hbm.so.$(HBLOADHBM_VERSION_MAJOR)
LIBNAME = libload-hbm.so

CFLAGS += -g
CFLAGS_DYNAMIC += -g
INCS := -I${SRC_PATH}/include -I${SRC_HIJACK_ROOTFS_DIR}/host_dev/usr/include -I${OUTPUT_HBROOTFS_DIR}/include $(INCS)
LIBS += -lteec -l:libhbmem.so.1.0.0  -lalog
LDFLAGS += -L${SRC_HIJACK_ROOTFS_DIR}/tmp-files/usr/lib/aarch64-linux-gnu -L ${OUTPUT_BUILD_DIR}/hbre/libhbmem/src/
SRCS = $(wildcard src/*.c)

OBJS = $(addprefix ${MODULE_OUT_DIR}/,$(SRCS:.c=.o))
LIB_OBJECT = ${MODULE_OUT_DIR}/$(SONAME)
LIB_OBJECT_STC = ${MODULE_OUT_DIR}/libload-hbm.a

.PHONY: all clean install deb
all: $(OBJS) $(LIB_OBJECT) $(LIB_OBJECT_STC) install deb

$(LIB_OBJECT): $(OBJS)
	@echo CC $@
	@echo $(Q)$(CC) $(CFLAGS) $(CFLAGS_DYNAMIC) $(INCS) $^ $(LDFLAGS) $(LIBS) -Wl,-soname,$(SOVERSION) -o $@
	$(Q)$(CC) $(CFLAGS) $(CFLAGS_DYNAMIC) $(INCS) $^ $(LDFLAGS) $(LIBS) -Wl,-soname,$(SOVERSION) -o $@

$(OBJS): $(SRCS)
	$(Q)$(CC) $(CFLAGS) $(INCS) -o $@ -fPIC -c $<

$(LIB_OBJECT_STC): $(OBJS)
	@echo AR $@
	$(Q)$(AR) $(CFLAGS_STATIC) $@ $(OBJS)

install:
	@echo INSTALL package
ifeq ($(HB_PKG_LIBLOAD_HBM_RUNTIME_DEB), y)
	$(Q)install -d ${MODULE_RUNTIME_DIR}/usr/lib/aarch64-linux-gnu/
	install $(LIB_OBJECT) -m 644 ${MODULE_RUNTIME_DIR}/usr/lib/aarch64-linux-gnu/
	ln -srf ${MODULE_RUNTIME_DIR}/usr/lib/aarch64-linux-gnu/$(SONAME) ${MODULE_RUNTIME_DIR}/usr/lib/aarch64-linux-gnu/$(SOVERSION)
endif

ifeq ($(HB_PKG_LIBLOAD_HBM_DEV_DEB), y)
	$(Q)install -d ${MODULE_DEV_DIR}/usr/lib/aarch64-linux-gnu/
	install $(LIB_OBJECT) -m 644 ${MODULE_DEV_DIR}/usr/lib/aarch64-linux-gnu/
	ln -srf ${MODULE_DEV_DIR}/usr/lib/aarch64-linux-gnu/$(SONAME) ${MODULE_DEV_DIR}/usr/lib/aarch64-linux-gnu/$(SOVERSION)
	ln -srf ${MODULE_DEV_DIR}/usr/lib/aarch64-linux-gnu/$(SONAME) ${MODULE_DEV_DIR}/usr/lib/aarch64-linux-gnu/$(LIBNAME)

	install $(LIB_OBJECT_STC) -m 644 ${MODULE_DEV_DIR}/usr/lib/aarch64-linux-gnu/

	$(Q)install -d ${MODULE_DEV_DIR}/usr/include/
	install ${SRC_PATH}/include/platform_hbm.h ${MODULE_DEV_DIR}/usr/include/
endif

	@if [ -n "${OUTPUT_HBROOTFS_DIR}" ]; then \
		mkdir -p ${OUTPUT_HBROOTFS_DIR}/usr/lib/; \
		mkdir -p ${OUTPUT_HBROOTFS_DIR}/include/; \
		ln -srf $(LIB_OBJECT) ${OUTPUT_HBROOTFS_DIR}/usr/lib/$(LIBNAME); \
		ln -srf ${SRC_PATH}/include/platform_hbm.h ${OUTPUT_HBROOTFS_DIR}/include/platform_hbm.h; \
	fi

clean:
	rm -rf ${MODULE_OUT_DIR}/*
	rm -f ${PRODUCT_DEB_DIR}/*/${MODULE_NAME}*.deb
	rm -f ${PRODUCT_DEB_DIR}/*/${MODULE_NAME}*.tar.xz
