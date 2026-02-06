OUT_DIR = ${MODULE_OUT_DIR}/src

.PHONY: build install clean

USER_API_VERSION_MAJOR := 1
USER_API_VERSION_MINOR := 2
USER_API_VERSION_PATCH := 0

DEFINEVER += -DUSER_API_VERSION_MAJOR=${USER_API_VERSION_MAJOR}
DEFINEVER += -DUSER_API_VERSION_MINOR=${USER_API_VERSION_MINOR}
DEFINEVER += -DUSER_API_VERSION_PATCH=${USER_API_VERSION_PATCH}

# DEFINEUIO += -DDEBUG
DEFINEUIO +=

LINKNAME = librpmsg.so
SONAME = $(LINKNAME).$(USER_API_VERSION_MAJOR)
RELNAME = $(SONAME).$(USER_API_VERSION_MINOR).$(USER_API_VERSION_PATCH)


SRCS := $(wildcard ./*.c)
OBJS = $(addprefix ${OUT_DIR}/, $(patsubst %.c, %.o, ${SRCS}))

OBJECT += ${OUT_DIR}/$(RELNAME)
H_FILE += ../include/rpmsg_lib.h 
H_FILE += ../include/hb_rpmsg_interface.h

CFLAGS += -Wall $(DEFINEVER) $(DEFINEUIO)
CXXFLAGS += -Wall $(DEFINEVER) $(DEFINEUIO)
LDFLAGS := -L${OUT_DIR} ${LDFLAGS}
INCS := -I${SRC_PATH}/include $(INCS)
LIBS += -lalog -lpthread

build: ${OBJECT}

${OUT_DIR}/$(RELNAME): $(OBJS)
	$(Q)mkdir -p $(abspath $(dir $@))
	$(Q)echo CC $@
	$(Q)$(CC) $(CFLAGS_DYNAMIC) $(INCS) $^ $(LDFLAGS) $(LIBS) -Wl,-soname,$(SONAME) -o $@
	ln -rsf $@ ${OUT_DIR}/$(LINKNAME)

$(LIB_NAME_A): $(OBJS)
	$(Q)mkdir -p $(abspath $(dir $@))
	$(Q)echo AR $@
	$(Q)$(AR) $(CFLAGS_STATIC) $@ $<

${OUT_DIR}/%.o: %.c
	$(Q)mkdir -p $(abspath $(dir $@))
	$(Q)echo CC $@
	$(Q)${CC} $(INCS) $(CFLAGS) -c $< -o $@ -fPIC

clean:
	rm -rf ${OUT_DIR}/*.o $(OBJECT)

install:
ifeq ($(HB_PKG_LIBRPMSG_RUNTIME_DEB), y)
	$(Q)install -d ${MODULE_RUNTIME_DIR}/usr/hobot/lib/
	install $(OBJECT) -m 0755 $${MODULE_RUNTIME_DIR}/usr/hobot/lib/
	ln -srf ${MODULE_RUNTIME_DIR}/usr/hobot/lib/$(RELNAME) \
		${MODULE_RUNTIME_DIR}/usr/hobot/lib/$(SONAME)
endif

ifeq ($(HB_PKG_LIBRPMSG_DEV_DEB), y)
	$(Q)install -d ${MODULE_DEV_DIR}/usr/hobot/lib/
	install $(OBJECT) -m 0755 ${MODULE_DEV_DIR}/usr/hobot/lib/
	ln -srf ${MODULE_DEV_DIR}/usr/hobot/lib/$(RELNAME) \
		${MODULE_DEV_DIR}/usr/hobot/lib/$(SONAME)
	ln -srf ${MODULE_DEV_DIR}/usr/hobot/lib/$(RELNAME) \
		${MODULE_DEV_DIR}/usr/hobot/lib/$(LINKNAME)

	$(Q)install -d ${MODULE_DEV_DIR}/usr/hobot/include/
	install ${H_FILE} ${MODULE_DEV_DIR}/usr/hobot/include/

endif

	@if [ -n "${OUTPUT_HBROOTFS_DIR}" ]; then \
		mkdir -p ${OUTPUT_HBROOTFS_DIR}/usr/lib/; \
		ln -srf $(OBJECT) ${OUTPUT_HBROOTFS_DIR}/usr/lib/${LINKNAME}; \
		ln -srf ${SRC_PATH}/include/rpmsg_lib.h ${OUTPUT_HBROOTFS_DIR}/include/rpmsg_lib.h; \
		ln -srf ${SRC_PATH}/include/hb_rpmsg_interface.h ${OUTPUT_HBROOTFS_DIR}/include/hb_rpmsg_interface.h; \
	fi
