OUT_DIR = ${MODULE_OUT_DIR}/src/

.PHONY: build install clean

USER_API_VERSION_MAJOR := 1
USER_API_VERSION_MINOR := 0
USER_API_VERSION_PATCH := 0

DEFINES += -DUSER_API_VERSION_MAJOR=${USER_API_VERSION_MAJOR}
DEFINES += -DUSER_API_VERSION_MINOR=${USER_API_VERSION_MINOR}
DEFINES += -DUSER_API_VERSION_PATCH=${USER_API_VERSION_PATCH}

LINKNAME = libhbmem.so
SONAME = $(LINKNAME).$(USER_API_VERSION_MAJOR)
RELNAME = $(SONAME).$(USER_API_VERSION_MINOR).$(USER_API_VERSION_PATCH)
LIB_SO = ${OUT_DIR}/$(RELNAME)
H_FILE = ../inc/hb_mem_mgr.h ../inc/hbmem.h ../inc/hb_mem_pc_alloc.h

CFLAGS += $(DEFINES) -fPIC
LDFLAGS := -L${OUT_DIR} -L${OUT_DIR}/.. -L${SRC_PATH}/src/ ${LDFLAGS}
INCS := -I${SRC_PATH}/inc -I${SRC_PATH}/src/utils -I${SRC_PATH}/src/mem_allocator/linux -I${SRC_PATH}/src/mem_queue	\
	-I${SRC_PATH}/src/mem_pool -I${SRC_PATH}/src -I${SRC_PATH}/src/mem_allocator ${INCS}
LIBS += -lalog -lpthread

SUB_DIRS  := mem_allocator/linux mem_pool mem_queue utils
SRCS	 = $(wildcard *.c)
SRCS	 += $(foreach subdir, $(SUB_DIRS), $(wildcard $(subdir)/*.c))
SRCS	 := $(filter-out hb_mem_allocator_qnx.c, $(SRCS))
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
	$(Q)${CC} $(INCS) $(CFLAGS) -c $< -o $@

clean:
	rm -rf ${OUT_DIR}/*.o $(LIB_SO)

install:
ifeq ($(HB_PKG_LIBHBMEM_RUNTIME_DEB), y)
	$(Q)install -d ${MODULE_RUNTIME_DIR}/usr/hobot/lib/
	install $(LIB_SO) -m 644 ${MODULE_RUNTIME_DIR}/usr/hobot/lib/
	ln -srf ${MODULE_RUNTIME_DIR}/usr/hobot/lib/$(RELNAME) \
		${MODULE_RUNTIME_DIR}/usr/hobot/lib/$(SONAME)
endif

ifeq ($(HB_PKG_LIBHBMEM_DEV_DEB), y)
	$(Q)install -d ${MODULE_DEV_DIR}/usr/hobot/lib/
	install $(LIB_SO) -m 644 ${MODULE_DEV_DIR}/usr/hobot/lib/
	ln -srf ${MODULE_DEV_DIR}/usr/hobot/lib/$(RELNAME) \
		${MODULE_DEV_DIR}/usr/hobot/lib/$(SONAME)
	ln -srf ${MODULE_DEV_DIR}/usr/hobot/lib/$(RELNAME) \
		${MODULE_DEV_DIR}/usr/hobot/lib/$(LINKNAME)

	$(Q)install -d ${MODULE_DEV_DIR}/usr/hobot/include/
	install ${H_FILE} ${MODULE_DEV_DIR}/usr/hobot/include/

    # sample
endif

	@if [ -n "${OUTPUT_HBROOTFS_DIR}" ]; then \
		mkdir -p ${OUTPUT_HBROOTFS_DIR}/usr/lib/; \
		ln -sf $(LIB_SO) ${OUTPUT_HBROOTFS_DIR}/usr/lib/${LINKNAME}; \
		ln -sf ${SRC_PATH}/inc/hb_mem_mgr.h ${OUTPUT_HBROOTFS_DIR}/include/hb_mem_mgr.h; \
		ln -sf ${SRC_PATH}/inc/hbmem.h ${OUTPUT_HBROOTFS_DIR}/include/hbmem.h; \
		ln -sf ${SRC_PATH}/inc/hb_mem_pc_alloc.h ${OUTPUT_HBROOTFS_DIR}/include/hb_mem_pc_alloc.h; \
		ln -sf ${SRC_PATH}/inc/hb_mem_err.h ${OUTPUT_HBROOTFS_DIR}/include/hb_mem_err.h; \
	fi \