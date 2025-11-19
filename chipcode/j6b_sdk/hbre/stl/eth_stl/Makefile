ifdef KERNEL_VER
OUT_DIR = ${MODULE_OUT_DIR}/eth_stl

.PHONY: all clean
all: build install

LIB_VERSION_MAJOR := 1
LIB_VERSION_MINOR := 0
LIB_VERSION_PATCH := 1

LIBNAME = libeth_stl.so
SONAME = $(LIBNAME).$(LIB_VERSION_MAJOR)
RELNAME = $(SONAME).$(LIB_VERSION_MINOR).$(LIB_VERSION_PATCH)

SRCS     = $(wildcard ./gmac_stl.c)
ifeq ($(J6P), y)
	SRCS     += $(wildcard ./xgmac_stl.c)
endif
OBJS     = $(addprefix ${OUT_DIR}/, $(patsubst %.c, %.o, ${SRCS}))

LIB_SO = ${OUT_DIR}/$(RELNAME)
OBJECT = $(LIB_SO)
H_FILE = $(wildcard ./*.h)

CFLAGS += -Wall
CXXFLAGS += -Wall
CFLAGS_DYNAMIC += -fPIC -shared
CFLAGS_STATIC += -rcs
LDFLAGS := -L${OUTPUT_HBROOTFS_DIR}/usr/lib ${LDFLAGS} -L${MODULE_OUT_DIR}/../libfusa/diaglib/src
INCS := -I${OUTPUT_HBROOTFS_DIR}/include -I${SRC_PATH}/../libfusa/diaglib/include ${INCS} -I${MODULE_OUT_DIR}/../libfusa/libfusa-dev/usr/include
LIBS := -ldiaglib -lalog

build:	$(OBJECT)
$(LIB_SO): $(OBJS)
	$(Q)mkdir -p $(abspath $(dir $@))
	$(Q)echo CC $@
	$(Q)$(CC) $(CFLAGS_DYNAMIC) $(INCS) $^ $(LDFLAGS) $(LIBS) -Wl,-soname,$(SONAME) -o $@
	ln -rsf $@ ${OUT_DIR}/$(LIBNAME)

${OUT_DIR}/%.o: %.c
	$(Q)mkdir -p $(abspath $(dir $@))
	$(Q)echo CC $@
	$(Q)${CC} -c $(CFLAGS_DYNAMIC) $(CFLAGS) $< -o $@ $(INCS)

install:
ifeq ($(HB_PKG_STL_RUNTIME_DEB), y)
	$(Q)install -d ${MODULE_RUNTIME_DIR}/usr/hobot/lib/
	install $(LIB_SO) -m 644 ${MODULE_RUNTIME_DIR}/usr/hobot/lib/
	ln -srf ${MODULE_RUNTIME_DIR}/usr/hobot/lib/$(RELNAME) \
		${MODULE_RUNTIME_DIR}/usr/hobot/lib/$(SONAME)
endif

ifeq ($(HB_PKG_STL_DEV_DEB), y)
	$(Q)install -d ${MODULE_DEV_DIR}/usr/hobot/lib/
	install $(LIB_SO) -m 644 ${MODULE_DEV_DIR}/usr/hobot/lib/
	ln -srf ${MODULE_DEV_DIR}/usr/hobot/lib/$(RELNAME) ${MODULE_DEV_DIR}/usr/hobot/lib/$(SONAME)
	ln -srf ${MODULE_DEV_DIR}/usr/hobot/lib/$(RELNAME) ${MODULE_DEV_DIR}/usr/hobot/lib/$(LIBNAME)

	$(Q)install -d ${MODULE_DEV_DIR}/usr/hobot/include/
	install ${H_FILE} ${MODULE_DEV_DIR}/usr/hobot/include/
endif

	@if [ -n "${OUTPUT_HBROOTFS_DIR}" ]; then \
		mkdir -p ${OUTPUT_HBROOTFS_DIR}/usr/lib/; \
		mkdir -p ${OUTPUT_HBROOTFS_DIR}/include/android/; \
		ln -srf $(LIB_SO) ${OUTPUT_HBROOTFS_DIR}/usr/lib/$(SONAME); \
		ln -srf ${SRC_PATH}/eth_stl/gmac_stl.h ${OUTPUT_HBROOTFS_DIR}/include/gmac_stl.h; \
	fi
ifeq ($(J6P), y)
	ln -srf ${SRC_PATH}/eth_stl/xgmac_stl.h ${OUTPUT_HBROOTFS_DIR}/include/xgmac_stl.h;
endif

clean:
	rm -rf ${MODULE_OUT_DIR}/*
	rm -f ${PRODUCT_DEB_DIR}/*/${MODULE_NAME}*.deb
	rm -f ${PRODUCT_DEB_DIR}/*/${MODULE_NAME}*.tar.xz
else
include Makefile.qnx
endif
