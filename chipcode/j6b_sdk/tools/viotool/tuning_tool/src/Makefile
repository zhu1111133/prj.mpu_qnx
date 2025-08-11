OUT_DIR = ${MODULE_OUT_DIR}/src
.PHONY: build install clean

target = ${OUT_DIR}/tuning_bin
SH_FILE = ${SRC_PATH}/res/
SH_FILE += ${SRC_PATH}/cfg/
SH_FILE += ${SRC_PATH}/scripts/
SH_FILE += ${SRC_PATH}/../control_tool/control_tool
ACT_SERVER_BIN = $(SRC_PATH)/../control_tool/act-server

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
LIBS += -lhbmem -lvio -lcam -lvpf -lalog -lpthread -ldl -lgdcbin -lm -lmultimedia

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
	cp $(ACT_SERVER_BIN) ${DEPLOY_APP_DIR}/utils/tuning_tool/control_tool/
