OUT_DIR = ${MODULE_OUT_DIR}/timesync_hal

.PHONY: build install clean

CXXLDFLAGS := ${LDFLAGS}
ifneq (${ROOTFS_LIBCPP_MAKEFILE_PATH},)
include ${ROOTFS_LIBCPP_MAKEFILE_PATH}/Makefile.libcpp
endif

USER_API_VERSION_MAJOR := 1
USER_API_VERSION_MINOR := 0
USER_API_VERSION_PATCH := 0

DEFINEVER += -DUSER_API_VERSION_MAJOR=${USER_API_VERSION_MAJOR}
DEFINEVER += -DUSER_API_VERSION_MINOR=${USER_API_VERSION_MINOR}
DEFINEVER += -DUSER_API_VERSION_PATCH=${USER_API_VERSION_PATCH}

# DEFINEUIO += -DDEBUG

LINKNAME = libhbtimesynchal.so
SONAME = $(LINKNAME).$(USER_API_VERSION_MAJOR)
RELNAME = $(SONAME).$(USER_API_VERSION_MINOR).$(USER_API_VERSION_PATCH)


SRCS := $(wildcard ./*.c)
OBJS = $(addprefix ${OUT_DIR}/, $(patsubst %.c, %.o, ${SRCS}))

OBJECT += ${OUT_DIR}/$(RELNAME)
H_FILE += ../include/hobot_clock_hal.h

CXXFLAGS += -Wall $(DEFINEVER) $(DEFINEUIO) -DJ6 -D_GNU_SOURCE -fPIC
CXXLDFLAGS += -L${OUT_DIR} -L${SRC_PATH}/third_party/json/lib
LIBS += -lm -lalog -lhbpcie
INCS := -I${SRC_PATH}/include -I${DEPLOY_ROOTFS_DEV_DIR}/usr/include $(INCS)
DFLAGS += -DJ6=1
build: ${OBJECT}

$(OBJECT): $(OBJS)
	$(Q)mkdir -p $(abspath $(dir $@))
	$(Q)echo CXX $@
	$(Q)$(CXX) ${CXXFLAGS} $(CFLAGS_DYNAMIC) $(INCS) $^ $(LIBS) -Wl,-soname,$(SONAME) -o $@ $(CXXLDFLAGS)
	ln -rsf $@ ${OUT_DIR}/$(LINKNAME)

${OUT_DIR}/%.o: %.c
	$(Q)mkdir -p $(abspath $(dir $@))
	$(Q)echo CXX $@
	$(Q)${CXX} ${CXXFLAGS} $(INCS) -c $< -o $@

clean:

	rm -rf ${OUT_DIR}/*.o $(OBJECT)

install:
ifeq ($(HB_PKG_LIBTIMESYNCHAL_RUNTIME_DEB), y)
	install -d ${MODULE_RUNTIME_DIR}/usr/hobot/lib/
	install $(OBJECT) -m 0755 $${MODULE_RUNTIME_DIR}/usr/hobot/lib/
	ln -srf ${MODULE_RUNTIME_DIR}/usr/hobot/lib/$(RELNAME) \
		${MODULE_RUNTIME_DIR}/usr/hobot/lib/$(SONAME)
endif

ifeq ($(HB_PKG_LIBTIMESYNCHAL_DEV_DEB), y)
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
		ln -srf ${SRC_PATH}/include/hobot_clock_hal.h ${OUTPUT_HBROOTFS_DIR}/include/hobot_clock_hal.h; \
	fi
