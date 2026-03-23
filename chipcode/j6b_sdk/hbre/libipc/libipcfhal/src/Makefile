OUT_DIR = ${MODULE_OUT_DIR}/src

CXXLDFLAGS := ${LDFLAGS}
ifneq (${ROOTFS_LIBCPP_MAKEFILE_PATH},)
include ${ROOTFS_LIBCPP_MAKEFILE_PATH}/Makefile.libcpp
endif

.PHONY: build install clean

USER_API_VERSION_MAJOR := 1
USER_API_VERSION_MINOR := 1
USER_API_VERSION_PATCH := 0

DEFINEVER += -DUSER_API_VERSION_MAJOR=${USER_API_VERSION_MAJOR}
DEFINEVER += -DUSER_API_VERSION_MINOR=${USER_API_VERSION_MINOR}
DEFINEVER += -DUSER_API_VERSION_PATCH=${USER_API_VERSION_PATCH}

# DEFINEUIO += -DDEBUG

LINKNAME = libhbipcfhal.so
SONAME = $(LINKNAME).$(USER_API_VERSION_MAJOR)
RELNAME = $(SONAME).$(USER_API_VERSION_MINOR).$(USER_API_VERSION_PATCH)


SRCS := $(wildcard ./*.cpp)
OBJS = $(addprefix ${OUT_DIR}/, $(patsubst %.cpp, %.o, ${SRCS}))

OBJECT += ${OUT_DIR}/$(RELNAME)
H_FILE += ../include/hb_ipcf_hal.h
H_FILE += ../include/ipcf_hal_errno.h
H_FILE += ../include/hb_ipcfhal_interface.h

CFLAGS += -Wall $(DEFINEVER) $(DEFINEUIO) -fPIC
CXXFLAGS += -Wall $(DEFINEVER) $(DEFINEUIO) -fPIC
LDFLAGS := -L${OUT_DIR} -L${SRC_PATH}/third_party/json/lib ${LDFLAGS}
CXXLDFLAGS := -L${OUT_DIR} -L${SRC_PATH}/third_party/json/lib ${CXXLDFLAGS}
LIBS += -lpthread -lalog -ljsoncpp
INCS := -I${SRC_PATH}/include -I${DEPLOY_ROOTFS_DEV_DIR}/usr/include/jsoncpp $(INCS)

build: ${OBJECT}

$(OBJECT): $(OBJS)
	$(Q)mkdir -p $(abspath $(dir $@))
	$(Q)echo CC $@
	$(Q)$(CXX) $(CFLAGS_DYNAMIC) $(INCS) $^ $(CXXLDFLAGS) $(LIBS) -Wl,-soname,$(SONAME) -o $@
	ln -rsf $@ ${OUT_DIR}/$(LINKNAME)

${OUT_DIR}/%.o: %.cpp
	$(Q)mkdir -p $(abspath $(dir $@))
	$(Q)echo CXX $@
	$(Q)${CXX} $(CXXFLAGS) $(INCS) $(CXXLDFLAGS) -c $< -o $@

clean:

	rm -rf ${OUT_DIR}/*.o $(OBJECT)

install:
ifeq ($(HB_PKG_LIBIPCFHAL_RUNTIME_DEB), y)
	$(Q)install -d ${MODULE_RUNTIME_DIR}/usr/hobot/lib/
	install $(OBJECT) -m 0755 $${MODULE_RUNTIME_DIR}/usr/hobot/lib/
	ln -srf ${MODULE_RUNTIME_DIR}/usr/hobot/lib/$(RELNAME) \
		${MODULE_RUNTIME_DIR}/usr/hobot/lib/$(SONAME)
endif

ifeq ($(HB_PKG_LIBIPCFHAL_DEV_DEB), y)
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
		ln -srf ${SRC_PATH}/include/hb_ipcf_hal.h ${OUTPUT_HBROOTFS_DIR}/include/hb_ipcf_hal.h; \
		ln -srf ${SRC_PATH}/include/ipcf_hal_errno.h ${OUTPUT_HBROOTFS_DIR}/include/ipcf_hal_errno.h; \
		ln -srf ${SRC_PATH}/include/hb_ipcfhal_interface.h ${OUTPUT_HBROOTFS_DIR}/include/hb_ipcfhal_interface.h; \
	fi
