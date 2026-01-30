OUT_DIR = ${MODULE_OUT_DIR}/src/

.PHONY: build install clean

VDSP_API_VERSION_MAJOR := 1
VDSP_API_VERSION_MINOR := 0
VDSP_API_VERSION_PATCH := 0

DEFINES += -DVDSP_API_VERSION_MAJOR=${VDSP_API_VERSION_MAJOR}
DEFINES += -DVDSP_API_VERSION_MINOR=${VDSP_API_VERSION_MINOR}
DEFINES += -DVDSP_API_VERSION_PATCH=${VDSP_API_VERSION_PATCH}

LINKNAME = libvdsp.so
SONAME = $(LINKNAME).$(VDSP_API_VERSION_MAJOR)
RELNAME = $(SONAME).$(VDSP_API_VERSION_MINOR).$(VDSP_API_VERSION_PATCH)
LIB_SO = ${OUT_DIR}/$(RELNAME)
H_FILE = ../inc/hb_vdsp_mgr.h

CFLAGS += $(DEFINES)
LDFLAGS := -L${OUT_DIR} -L${OUT_DIR}/.. -L${SRC_PATH}/src/ ${LDFLAGS}
INCS := -I${SRC_PATH}/inc -I${SRC_PATH}/../libhbmem/inc ${INCS}
LIBS += -lalog -lhbmem

SUB_DIRS  := utils
SRCS	 = $(wildcard *.c)
SRCS	 += $(foreach subdir, $(SUB_DIRS), $(wildcard $(subdir)/*.c))
OBJS	 = $(addprefix ${OUT_DIR}/, $(patsubst %.c, %.o, ${SRCS}))

build: SUB_DIR $(LIB_SO)

SUB_DIR:
	$(foreach name, $(SUB_DIRS),\
		${MAKE} -C $(name) ||\
		{ echo $$?; echo "Make $(name) failed!"; exit 1; };\
	)

$(LIB_SO): $(OBJS)
	$(Q)mkdir -p $(abspath $(dir $@))
	$(Q)echo CC $@
	$(Q)$(CC) $(CFLAGS_DYNAMIC) $(INCS) $^ $(LDFLAGS) $(LIBS) -Wl,-soname,$(SONAME) -o $@
	ln -rsf $@ ${OUT_DIR}/$(LINKNAME)

${OUT_DIR}/%.o: %.c
	$(Q)mkdir -p $(abspath $(dir $@))
	$(Q)echo CC $@
	$(Q)${CC} $(INCS) $(CFLAGS) -fPIC -c $< -o $@

clean:
	rm -rf ${OUT_DIR}/*.o $(LIB_SO)

install:
ifeq ($(HB_PKG_LIBVDSP_RUNTIME_DEB), y)
	$(Q)install -d ${MODULE_RUNTIME_DIR}/usr/hobot/lib/
	install $(LIB_SO) -m 644 ${MODULE_RUNTIME_DIR}/usr/hobot/lib/
	ln -srf ${MODULE_RUNTIME_DIR}/usr/hobot/lib/$(RELNAME) \
		${MODULE_RUNTIME_DIR}/usr/hobot/lib/$(SONAME)
endif

ifeq ($(HB_PKG_LIBVDSP_DEV_DEB), y)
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
		ln -sf $(LIB_SO) ${OUTPUT_HBROOTFS_DIR}/usr/lib/${LINKNAME}; \
		ln -sf ${SRC_PATH}/inc/hb_vdsp_mgr.h ${OUTPUT_HBROOTFS_DIR}/include/hb_vdsp_mgr.h; \
	fi \
