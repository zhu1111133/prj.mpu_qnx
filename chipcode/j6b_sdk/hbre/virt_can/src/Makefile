OUT_DIR = ${MODULE_OUT_DIR}/src

CXXLDFLAGS := ${LDFLAGS}
ifneq (${ROOTFS_LIBCPP_MAKEFILE_PATH},)
include ${ROOTFS_LIBCPP_MAKEFILE_PATH}/Makefile.libcpp
endif

.PHONY: build install clean

USER_API_VERSION_MAJOR := 1
USER_API_VERSION_MINOR := 0
USER_API_VERSION_PATCH := 0

DEFINEVER += -DUSER_API_VERSION_MAJOR=${USER_API_VERSION_MAJOR}
DEFINEVER += -DUSER_API_VERSION_MINOR=${USER_API_VERSION_MINOR}
DEFINEVER += -DUSER_API_VERSION_PATCH=${USER_API_VERSION_PATCH}

# DEFINEUIO += -DDEBUG

LINKNAME = libhbcanhal.so
SONAME = $(LINKNAME).$(USER_API_VERSION_MAJOR)
RELNAME = $(SONAME).$(USER_API_VERSION_MINOR).$(USER_API_VERSION_PATCH)

SRCS += $(wildcard ./*.cpp)
SRCS += $(wildcard ./basic_comp/*.cpp)
SRCS += $(wildcard ./basic_comp/channel_impl/ipcf_dev.cpp)
SRCS += $(wildcard ./basic_comp/channel_impl/channel_ctor.cpp)
SRCS += $(wildcard ./basic_comp/protocol_impl/*.cpp)

OBJS = $(addprefix ${OUT_DIR}/, $(patsubst %.cpp, %.o, ${SRCS}))

OBJECT += ${OUT_DIR}/$(RELNAME)
JSON = ../config/*
H_FILE += ../include/canhal/can_hal.h
H_FILE += ../include/canhal/can_hal_type_def.h
H_FILE += ../include/canhal/hobot_can_hal.h
H_FILE += ../include/canhal/msg_type.h

CXXFLAGS += -Wall $(DEFINEVER) $(DEFINEUIO) -D J6E -D linux -fPIC -Wall -Wextra -Wno-type-limits
LIBS += -lpthread -ldl
INCS := -I${SRC_PATH}/include -I../include/canhal -I../src/basic_comp/channel_impl -I../src/basic_comp/protocol_impl -I../src/basic_comp -I../src/utils -I../src -I.. $(INCS)

build: ${OBJECT}
	$(info,$(OBJS) )
	$(info,$(SRCS) )

$(OBJECT): $(OBJS)
	$(Q)mkdir -p $(abspath $(dir $@))
	$(Q)echo CXX $@
	$(CXX) $(CXXFLAGS) $(CFLAGS_DYNAMIC) $(INCS) $^ $(LIBS) -Wl,-soname,$(SONAME) -o $@ $(CXXLDFLAGS)
	ln -rsf $@ ${OUT_DIR}/$(LINKNAME)

${OUT_DIR}/%.o: %.cpp
	$(Q)mkdir -p $(abspath $(dir $@))
	$(Q)echo CXX $@
	${CXX} $(CXXFLAGS) $(INCS) -c $< -o $@ $(CXXLDFLAGS)

clean:
	rm -rf $(OBJS)
	rm -rf $(OBJECT)
	rm -rf ${OUT_DIR}/$(LINKNAME)

install:
ifeq ($(HB_PKG_LIBHBCANHAL_RUNTIME_DEB), y)
	$(Q)install -d ${MODULE_RUNTIME_DIR}/usr/hobot/lib/
	$(Q)install -d ${MODULE_RUNTIME_DIR}/usr/hobot/etc/
	install $(OBJECT) -m 0755 $${MODULE_RUNTIME_DIR}/usr/hobot/lib/
	install $(JSON) -m 0755 ${MODULE_RUNTIME_DIR}/usr/hobot/etc/
	ln -srf ${MODULE_RUNTIME_DIR}/usr/hobot/lib/$(RELNAME) \
		${MODULE_RUNTIME_DIR}/usr/hobot/lib/$(SONAME)
endif

ifeq ($(HB_PKG_LIBHBCANHAL_DEV_DEB), y)
	$(Q)install -d ${MODULE_DEV_DIR}/usr/hobot/lib/
	$(Q)install -d ${MODULE_DEV_DIR}/usr/hobot/etc/
	$(Q)install -d ${MODULE_DEV_DIR}/usr/hobot/include/canhal/
	install $(OBJECT) -m 0755 ${MODULE_DEV_DIR}/usr/hobot/lib/
	install $(JSON) -m 0755 ${MODULE_DEV_DIR}/usr/hobot/etc/
	install $(H_FILE) -m 0755 ${MODULE_DEV_DIR}/usr/hobot/include/canhal/
	ln -srf ${MODULE_DEV_DIR}/usr/hobot/lib/$(RELNAME) \
		${MODULE_DEV_DIR}/usr/hobot/lib/$(SONAME)
	ln -srf ${MODULE_DEV_DIR}/usr/hobot/lib/$(RELNAME) \
		${MODULE_DEV_DIR}/usr/hobot/lib/$(LINKNAME)
endif

#	ln -srf $(OBJECT) ${OUTPUT_HBROOTFS_DIR}/usr/lib/${LINKNAME}; \
#	install -d ${OUTPUT_HBROOTFS_DIR}/include/canhal;\
#	install $(H_FILE)  ${OUTPUT_HBROOTFS_DIR}/include/canhal;\

	@if [ -n "${OUTPUT_HBROOTFS_DIR}" ]; then \
		mkdir -p ${OUTPUT_HBROOTFS_DIR}/usr/lib/; \
		mkdir -p ${OUTPUT_HBROOTFS_DIR}/include/; \
		ln -srf $(OBJECT) ${OUTPUT_HBROOTFS_DIR}/usr/lib/${LINKNAME}; \
		ln -srf ../include/canhal  ${OUTPUT_HBROOTFS_DIR}/include/; \
	fi
