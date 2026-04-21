ifdef KERNEL_VER
OUT_DIR = ${MODULE_OUT_DIR}/src

.PHONY: all install clean deb
all: build install deb

LIBFUSA_VERSION_MAJOR := 1
LIBFUSA_VERSION_MINOR := 0
LIBFUSA_VERSION_PATCH := 1

LINKNAME = libdiaglib.so
SONAME = $(LINKNAME).$(LIBFUSA_VERSION_MAJOR)
RELNAME = $(SONAME).$(LIBFUSA_VERSION_MINOR).$(LIBFUSA_VERSION_PATCH)

SRCS     = $(wildcard ./*.c)
OBJS     = $(addprefix ${OUT_DIR}/, $(patsubst %.c, %.o, ${SRCS}))

LIB_SO = ${OUT_DIR}/$(RELNAME)
OBJECT = $(LIB_SO)

CFLAGS += -Wall
CXXFLAGS += -Wall
CFLAGS_DYNAMIC += -fPIC -shared
CFLAGS_STATIC += -rcs
LDFLAGS := -L${MODULE_OUT_DIR}/lib/ -L${OUT_DIR} -L${OUT_DIR}/.. -L${SRC_PATH}/lib/ ${LDFLAGS} -L${OUTPUT_HBROOTFS_DIR}/usr/lib
INCS := -I${MODULE_OUT_DIR}/include -I${MODULE_DEV_DIR}/usr/include/ -I$(shell pwd)/../../../../liblog/include ${INCS} -I$(shell pwd)/../include
LIBS += -lpthread -lrt -lalog -pthread

build:	$(OBJECT)
$(OBJECT): $(OBJS)
	$(Q)mkdir -p $(abspath $(dir $@))
	$(Q)echo CC $@
	$(Q)$(CC) $(CFLAGS_DYNAMIC) $(INCS) $^ $(LDFLAGS) $(LIBS) -Wl,-soname,$(SONAME) -o $@
	ln -rsf $@ ${OUT_DIR}/$(LINKNAME)

${OUT_DIR}/%.o: %.c
	$(Q)mkdir -p $(abspath $(dir $@))
	$(Q)echo CC $@
	$(Q)${CC} -c $< -o $@ $(INCS) -fPIC $(CFLAGS)

install:
ifeq ($(HB_PKG_DIAGLIB_RUNTIME_DEB), y)
	$(Q)install -d ${MODULE_RUNTIME_DIR}/usr/hobot/lib/
	install $(LIB_SO) -m 644 ${MODULE_RUNTIME_DIR}/usr/hobot/lib/
	ln -srf ${MODULE_RUNTIME_DIR}/usr/hobot/lib/$(RELNAME) \
		${MODULE_RUNTIME_DIR}/usr/hobot/lib/$(SONAME)
endif
ifeq ($(HB_PKG_DIAGLIB_DEV_DEB), y)
	$(Q)install -d ${MODULE_DEV_DIR}/usr/hobot/lib/
	install $(LIB_SO) -m 644 ${MODULE_DEV_DIR}/usr/hobot/lib/
	ln -srf ${MODULE_DEV_DIR}/usr/hobot/lib/$(RELNAME) ${MODULE_DEV_DIR}/usr/hobot/lib/$(SONAME)
	ln -srf ${MODULE_DEV_DIR}/usr/hobot/lib/$(RELNAME) ${MODULE_DEV_DIR}/usr/hobot/lib/$(LINKNAME)

	$(Q)install -d ${MODULE_DEV_DIR}/usr/hobot/include/
	install ${SRC_PATH}/include/diaglib.h ${MODULE_DEV_DIR}/usr/hobot/include/
	install ${SRC_PATH}/include/diag_lib.h ${MODULE_DEV_DIR}/usr/hobot/include/
	install ${SRC_PATH}/include/diag_lib_internal.h ${MODULE_DEV_DIR}/usr/hobot/include/
	install ${SRC_PATH}/include/diag_lib_id.h ${MODULE_DEV_DIR}/usr/hobot/include/
endif

	@if [ -n "${OUTPUT_HBROOTFS_DIR}" ]; then \
		mkdir -p ${OUTPUT_HBROOTFS_DIR}/usr/lib/; \
		mkdir -p ${OUTPUT_HBROOTFS_DIR}/include/; \
		ln -srf $(LIB_SO) ${OUTPUT_HBROOTFS_DIR}/usr/lib/$(LINKNAME); \
		ln -srf $(LIB_SO) ${OUTPUT_HBROOTFS_DIR}/usr/lib/$(SONAME); \
		ln -srf ${SRC_PATH}/include/diaglib.h ${OUTPUT_HBROOTFS_DIR}/include/diaglib.h; \
		ln -srf ${SRC_PATH}/include/diag_lib.h ${OUTPUT_HBROOTFS_DIR}/include/diag_lib.h; \
		ln -srf ${SRC_PATH}/include/diag_lib_internal.h ${OUTPUT_HBROOTFS_DIR}/include/diag_lib_internal.h; \
		ln -srf ${SRC_PATH}/include/diag_lib_id.h ${OUTPUT_HBROOTFS_DIR}/include/diag_lib_id.h; \
		ln -srf ${SRC_PATH}/include/diag_lib_osal.h ${OUTPUT_HBROOTFS_DIR}/include/diag_lib_osal.h; \
	fi

clean:
	rm -rf ${MODULE_OUT_DIR}/*
	rm -f ${PRODUCT_DEB_DIR}/*/${MODULE_NAME}*.deb
	rm -f ${PRODUCT_DEB_DIR}/*/${MODULE_NAME}*.tar.xz
endif
