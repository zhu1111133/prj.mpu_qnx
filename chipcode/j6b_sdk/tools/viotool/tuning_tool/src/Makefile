ifeq ($(OUTPUT_BUILD_DIR),)
$(info =======================use bugfix build for tuning tool=====================)

include ${SRC_BUILD_DIR}/core/Makefile

ifeq (${BUILD_OUTPUT_PATH},)
export BUILD_OUTPUT_PATH=$(shell pwd)
endif

ENABLE_HBPLAYER  = yes

CC = ${CROSS_COMPILE}gcc
LDFLAGS += -L${TARGET_TMPROOTFS_DIR}/lib
LDFLAGS += -L${TARGET_TMPROOTFS_DIR}/lib/hbmedia
LDFLAGS += -Wl,-rpath-link=${TARGET_PREROOTFS_DIR}/lib
LDFLAGS += -Wl,-rpath-link=${TARGET_PREROOTFS_DIR}/usr/lib

CFLAGS = -Wall -g

SRCS = $(wildcard *.c)
OBJS = $(SRCS:.c=.o)
TARGET = ${BUILD_OUTPUT_PATH}/tuning_bin

INCS += -I.  
INCS += -I ${TOPDIR}/hbre/camera/inc/
INCS += -I ${TOPDIR}/hbre/vio_service/common/
INCS += -I ${TOPDIR}/hbre/vio_service/vio_interface/
INCS += -I ${TOPDIR}/hbre/libvps/j5/vpm/inc/
INCS += -I ${TOPDIR}/hbre/libvps/camsys/libvpf/src/vpf/
INCS += -I ${TOPDIR}/hbre/libvps/camsys/libvpf/src/vpf/utils/
INCS += -I ${TOPDIR}/hbre/libvps/j5/vio_service/vio_interface/
INCS += -I ${TOPDIR}/hbre/libvps/j5/vpm/isp/interface/include
INCS += -I $(TOPDIR)/hbre/libhbmem/inc
INCS += -I ${TOPDIR}/hbre/libvps/camsys/libvpf/src/vpf/isp/include
INCS += -I ${TOPDIR}/hbre/libvps/camsys/libvpf/src/vpf/isp
INCS += -I ${TOPDIR}/hbre/libvps/j5/vpm/include
INCS += -I ${TOPDIR}/hbre/libvps/camsys/libvpf/src/vpf/vin/
INCS += -I ${TARGET_TMPROOTFS_DIR}/include/vio_tool/
LIBS += -lhbmem -lvio -lhbplayer -lmultimedia -lcam -lvpf -lalog -lpthread -ldl -lgdcbin -lm

ifeq ($(ENABLE_HBPLAYER), yes)
    CFLAGS += -DENABLE_HBPLAYER
    LIBS   += -lhbplayer
endif

.PHONY: all clean
all :$(TARGET)
$(TARGET): $(OBJS)
	@$(CC) $^ $(LDFLAGS) $(LIBS) -o $@
	@rm -rf $(OBJS)
%.o: %.c
	@$(CC) $(CFLAGS) $(INCS) -c $< -o $@

clean:
	rm -rf $(TARGET) $(OBJS)
###################################################
else
OUT_DIR = ${MODULE_OUT_DIR}/src
.PHONY: build install clean

target = ${OUT_DIR}/tuning_bin
SH_FILE = ${SRC_PATH}/res/
SH_FILE += ${SRC_PATH}/cfg/
SH_FILE += ${SRC_PATH}/scripts/
SH_FILE += ${SRC_PATH}/../control_tool/control_tool


ENABLE_HBPLAYER  = yes

LDFLAGS  += -L./lib -L./lib/v1.0 -L./lib/v2.0
LDFLAGS  += -L${TOPDIR}/hbre/libvps/j5/libvpsmm
LDFLAGS  += -L${TOPDIR}/hbre/libbpu/ver1/build

CFLAGS = -Wall -g

SOURCES = $(wildcard *.c)
# OBJS = $(SRCS:.c=.o)
OBJS=$(patsubst %.c,${OUT_DIR}/%.o,$(SOURCES))

INCS += -I .
INCS += -I${SRC_PATH}/../../../hbre/camsys/libvpf/src/vpf/
INCS += -I${SRC_PATH}/../../../hbre/camsys/libvpf/src/vpf/vin/
INCS += -I${SRC_PATH}/../../../hbre/camsys/libvpf/src/vpf/utils/
INCS += -I${SRC_PATH}/../../../hbre/camsys/libvpf/src/vpf/isp/
INCS += -I${SRC_PATH}/../../../hbre/camsys/libvio/include/
INCS += -I${SRC_PATH}/../../../hbre/camsys/libcam/include/
INCS += -I${SRC_PATH}/../../../hbre/camsys/libvpf/include/
INCS += -I${SRC_PATH}/../../../hbre/camsys/include
INCS += -I${SRC_PATH}/../../../hbre/libhbmem/inc/
LIBS += -lhbmem -lvio -lcam -lvpf -lalog -lpthread -ldl -lgdcbin -lm

ifeq ($(ENABLE_HBPLAYER), yes)
LIBS += -lhbplayer
CFLAGS += -DENABLE_HBPLAYER
endif

build: $(target)

$(target): $(OBJS)
	$(Q)mkdir -p $(abspath $(dir $@))
	$(Q)echo CC $@
	$(Q)$(CC) $(CFLAGS) $(INCS) $^ $(LDFLAGS) $(LIBS) -o $@

${OUT_DIR}/%.o: %.c
	$(Q)mkdir -p $(abspath $(dir $@))
	$(Q)echo CC $@
	$(Q)$(CC) $(INCS) $(CFLAGS) -c $< $(LDFLAGS) $(LIBS) -o $@

${OUT_DIR}/%.o : %.cpp
	$(Q)mkdir -p $(abspath $(dir $@))
	$(Q)echo CXX $@
	$(Q)$(CXX) $(INCS) $(CXXFLAGS) -c $< $(LDFLAGS) $(LIBS) -o $@


clean:
	rm -rf ${OUT_DIR}/*.o $(target)

install:
	$(Q)install -d ${DEPLOY_APP_DIR}/utils/tuning_tool/bin/
	install -m 0755 $(target) ${DEPLOY_APP_DIR}/utils/tuning_tool/bin/
	$(Q)install -d ${DEPLOY_APP_DIR}/utils/tuning_tool/
	cp -r   ${SH_FILE} ${DEPLOY_APP_DIR}/utils/tuning_tool/
endif
