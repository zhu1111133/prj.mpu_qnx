
ifeq ($(OUTPUT_BUILD_DIR),)
HBRE_CAM=${TOPDIR}/hbre/camera/libcam
HBRE_VPF=${TOPDIR}/hbre/libvps/camsys/libvpf
HBRE_MEM=${TOPDIR}/hbre/libhbmem
HBRE_HBPLAYERI=$(HBRE_CAM)/../../../tools/viotool/j5/dump_server/server/include/interface/
else
HBRE_CAM=${SRC_HBRE_DIR}/camsys/libcam
HBRE_VPF=${SRC_HBRE_DIR}/camsys/libvpf
HBRE_MEM=${SRC_HBRE_DIR}/libhbmem
BUILD_OUTPUT_PATH=$(MODULE_OUT_DIR)/src
HBRE_HBPLAYERI=$(HBRE_CAM)/../../../tools/viotool/libhbplayer/include/
endif

ifneq ($(new)$(upd)$(upv),)
# make for new/upd sub module

SUB_NEW = $(addsuffix .new,$(new))
SUB_UPD = $(addsuffix .upd,$(upd))
SUB_UPV = $(addsuffix .upv,$(upv))

.PHONY: all all_32 $(SUB_NEW) $(SUB_UPD)
all all_32: $(SUB_NEW) $(SUB_UPD) $(SUB_UPV)

# call in this dir
$(SUB_NEW):
	$(Q)echo NEW $(basename $@) $(version)
	$(Q)./new $(basename $@) '$(version)' '$(force)'

# call in this dir
$(SUB_UPD):
	$(Q)[ -f "$(basename $@)/version.mk"  ] || (echo "$(basename $@) not exist for upd" && exit 1)
	$(Q)[ ! -z "$(version)"  ] || (echo "version need for upd" && exit 1)
	$(Q)echo UPD $(basename $@) $(version)
	$(Q)./new $(basename $@) '$(version)' '$(force)'

# call in sub dir
$(SUB_UPV):
	$(Q)[ -f "./version.mk"  ] || (echo "version.mk not exist for $(basename $@)" && exit 1)
	$(Q)[ ! -z "$(version)"  ] || (echo "version need for upv" && exit 1)
	$(Q)echo UPV $(basename $@) $(version)
	$(Q)cd ../; ./new $(basename $@) '$(version)' '$(force)'
else
# make for build
ifeq (${BUILD_OUTPUT_PATH},)
export BUILD_OUTPUT_PATH=$(shell pwd)
endif

ifeq ($(TARGET),)
# make for all sub list

SUB_IGNORE = $(notdir $(shell find . -mindepth 1 -maxdepth 1 -type d -name "host_*"))
SUB_ALL = $(filter-out $(SUB_IGNORE),$(notdir $(shell find . -mindepth 1 -maxdepth 1 -type d)))
ifeq ($(SUB_USEALL),)
# filter notuse sub
SUB_NOTUSE = $(shell [ -f notuse ] && cat notuse |grep -v "^\#")
SUB_LIST = $(filter-out $(SUB_NOTUSE),$(SUB_ALL))
else
SUB_LIST = $(SUB_ALL)
endif
SUB_CLEAN  = $(addsuffix _clean,$(SUB_LIST))
SUB_INSTALL = $(addsuffix _install,$(SUB_LIST))
SUB_VER  = $(addsuffix _version,$(SUB_LIST))

# depend?
SUB_DEPEND =
SUB_NOMAL = $(filter-out $(SUB_DEPEND),$(SUB_LIST))

.PHONY: build all all_32 clean install version $(SUB_LIST) $(SUB_CLEAN) $(SUB_VER)

all all_32: $(SUB_LIST)
	$(Q)[ -z "$(SUB_NOTUSE)" ] || echo "** NOTUSE: $(SUB_NOTUSE)"
	$(Q)[ -z "$(SUB_NOTUSE)" ] || echo "---> USED: $(SUB_LIST)"

build: all

clean: $(SUB_CLEAN)

install: $(SUB_INSTALL)

version: $(SUB_VER)

$(SUB_DEPEND):
	$(Q)echo MK bin: $@
	$(Q)$(MAKE) BUILD_OUTPUT_PATH=${BUILD_OUTPUT_PATH}/$@ -C ./$@

$(SUB_NOMAL): $(SUB_DEPEND)
	$(Q)echo MK bin: $@
	$(Q)$(MAKE) BUILD_OUTPUT_PATH=${BUILD_OUTPUT_PATH}/$@ -C ./$@

$(SUB_CLEAN):
	$(Q)echo CL bin: $(subst _clean,,$(notdir $@))
	$(Q)$(MAKE) BUILD_OUTPUT_PATH=${BUILD_OUTPUT_PATH}/$(subst _clean,,$@) -C ./$(subst _clean,,$@) clean

$(SUB_INSTALL):
	$(Q)echo INS mod: $(subst _install,,$(notdir $@))
	$(Q)$(MAKE) BUILD_OUTPUT_PATH=${BUILD_OUTPUT_PATH}/$(subst _install,,$@) -C ./$(subst _install,,$@) install

$(SUB_VER):
	$(Q)$(MAKE) BUILD_OUTPUT_PATH=${BUILD_OUTPUT_PATH}/$(subst _clean,,$@) -C ./$(subst _version,,$@) version

else

# include .autoconfig.mk file
CONFIG_MK = ${HBRE_CAM}/src/.autoconfig.mk
include $(CONFIG_MK)

# make for one sub: version default
ifeq ($(BIN_VERSION_MAJOR),)
	BIN_VERSION_MAJOR := 1
	BIN_VERSION_MINOR := 0
	BIN_VERSION_PATCH := 0
endif

# source files
BIN_SRCS = $(wildcard ./*.c)
BIN_OBJS = $(patsubst ./%,${BUILD_OUTPUT_PATH}/%,$(BIN_SRCS:.c=.o))

# builid params
INCS += -I${HBRE_CAM}/include
INCS += -I${HBRE_VPF}/include
INCS += -I${HBRE_VPF}/../include
INCS += -I${HBRE_MEM}/inc

# use libvpf
ifeq ($(LIBVPF_EN), y)
LIBS += -lvpf -lgdcbin -lhbmem -lalog
else
CFLAGS += -DCAMERA_NOVPF
endif

# use libhbplayer
ifeq ($(LIBHBPLAYER_EN), y)
LIBS += -lhbplayer
INCS += -I${HBRE_HBPLAYERI}
CFLAGS += -DENABLE_HBPLAYER
endif

CFLAGS += -fPIC
LIBS += -lcam -lpthread -lm -lrt
LDFLAGS := -Wl,-rpath=/usr/lib/aarch64-linux-gnu/ $(LDFLAGS)

CFLAGS += -Wno-unused-variable
CFLAGS += -Wno-pointer-sign
#CFLAGS += -Wno-implicit-function-declaration
CFLAGS += -Wno-unused-function
CFLAGS += -Wno-unused-but-set-variable
CFLAGS += -Wno-sizeof-pointer-memaccess
CFLAGS += -fno-strict-aliasing

# common modules as bin.
# target files
BIN_TARGET = $(TARGET)
BIN_VERSION = $(BIN_VERSION_MAJOR).$(BIN_VERSION_MINOR).$(BIN_VERSION_PATCH)
BIN_NAME = ${BUILD_OUTPUT_PATH}/$(BIN_TARGET)

# output files for clean
OUTS = $(BIN_NAME) ${BIN_OBJS}

.PHONY: all all_32 clean install version upd

all all_32: $(BIN_NAME)

$(BIN_NAME): $(BIN_OBJS)
	$(Q)mkdir -p $(abspath $(dir $@))
	$(Q)echo CC $@
	$(Q)$(CC) $(CFLAGS) $^ $(LDFLAGS) $(LIBS) -o $@

# target macro
CFLAGS_THIS += -DTARGET=\"${TARGET}\"
CFLAGS_THIS += -DVERSION=\"${BIN_VERSION}\"
CFLAGS_THIS += -DBIN_VERSION_MAJOR=$(BIN_VERSION_MAJOR) -DBIN_VERSION_MINOR=$(BIN_VERSION_MINOR) -DBIN_VERSION_PATCH=$(BIN_VERSION_PATCH)

${BUILD_OUTPUT_PATH}/%.o: ./%.c
	$(Q)mkdir -p $(abspath $(dir $@))
	$(Q)echo CC $@
	$(Q)$(CC) $(CFLAGS) $(CFLAGS_THIS) $(INCS) -c $< -o $@

clean:
	$(Q)echo CLEAN $(notdir $(OUTS))
	$(Q)rm -fr ${OUTS}

install: $(BIN_NAME)
	$(Q)echo INS $(notdir $(BIN_NAME))
	$(Q)install -d ${TEST_INSTALL_DIR}/testcase/S10_Camera/bin/
	$(Q)install -m 0755 $(BIN_NAME) ${TEST_INSTALL_DIR}/testcase/S10_Camera/bin/
ifneq ($(TARGET_INS),)
	$(Q)install -d ${TEST_INSTALL_DIR}/testcase/S10_Camera/testsuite/
	$(Q)cp -fr $(TARGET_INS) ${TEST_INSTALL_DIR}/testcase/S10_Camera/testsuite/
endif

version:
	$(Q)echo VER $(TARGET): $(BIN_TARGET) $(BIN_VERSION)

endif
endif
