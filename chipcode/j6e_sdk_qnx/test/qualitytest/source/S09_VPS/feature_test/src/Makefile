OUT_DIR = ${MODULE_OUT_DIR}/src

.PHONY: build install clean

BIN_NAME = vps_test

COMMON_PATH = ../../../../common/
BPU_PATH = ../../../S04_BPU/feature_test/
SRCS = $(wildcard ./*.c)
SRCS += $(wildcard ./*.cpp)
SRCS += $(wildcard $(COMMON_PATH)/src/vio_test/buf_queue.c)
SRCS += $(wildcard $(COMMON_PATH)/src/vio_test/gdc_json_parser.c)
SRCS += $(wildcard $(COMMON_PATH)/src/vio_test/list_vio.c)
SRCS += $(wildcard $(COMMON_PATH)/src/vio_test/stitch_test_utilities.c)
SRCS += $(wildcard $(COMMON_PATH)/src/vio_test/vio_test_utilities.c)
OBJS = $(addprefix ${OUT_DIR}/, $(patsubst %.cpp, %.o, $(patsubst %.c, %.o, ${SRCS})))

BIN_TEST1 = ${OUT_DIR}/${BIN_NAME}
OBJECT = ${BIN_TEST1}

USER_API_VERSION_MAJOR := 1
USER_API_VERSION_MINOR := 0
USER_API_VERSION_PATCH := 0

DEFINES += -DUSER_API_VERSION_MAJOR=${USER_API_VERSION_MAJOR}
DEFINES += -DUSER_API_VERSION_MINOR=${USER_API_VERSION_MINOR}
DEFINES += -DUSER_API_VERSION_PATCH=${USER_API_VERSION_PATCH}

CFLAGS  += $(DEFINES)
CFLAGS += -Wno-int-to-pointer-cast -Wno-pointer-to-int-cast -Wno-sizeof-pointer-memaccess
CFLAGS += -DTEST_USE_ALOG -DLOG_TAG=\"VPS_TEST\"

CXXFLAGS  += $(DEFINES)
CXXFLAGS += -DTEST_USE_ALOG -DLOG_TAG=\"VPS_TEST\" 
LDFLAGS := -L${OUTPUT_HBROOTFS_DIR}/usr/lib -L${OUTPUT_HBROOTFS_DIR}/usr/lib/aarch64-linux-gnu ${LDFLAGS}
LDFLAGS += -L${OUTPUT_HBROOTFS_DIR}/usr/hobot/lib

INCS := -I${OUTPUT_HBROOTFS_DIR}/include -I${OUTPUT_HBROOTFS_DIR}/usr/include ${INCS}
INCS += -I../include -I${COMMON_PATH}/include -I${OUTPUT_HBROOTFS_DIR}/usr/hobot/include

LIBS += -lpthread -ldl 
LIBS += -lvpf -lvio -lcam -lvpfhl -lalog -lgdcbin -lhbmem -lcjson -lhbplayer -lidu -lpowerctl

ifeq ($(HR_TARGET_PROJECT), j6e)
	CFLAGS += -DJ6E_SOC
endif

ifeq ($(HR_TARGET_PROJECT), j6p)
        CFLAGS += -DJ6P_SOC
endif

# build.sh docker sys "export MULTI_PROCESS_EN=yes && build.sh module vps-featuretest"
ifeq ($(MULTI_PROCESS_EN), yes)
	CFLAGS += -w
	CXXFLAGS += -w
	SRCS += ${BPU_PATH}/dnn_src/bpu_os_dnn.cpp
	SRCS += ${BPU_PATH}/src/bpu_os_src.cpp
	SRCS += ${BPU_PATH}/src/bpu_os_libbpu.cpp
	SRCS += $(wildcard $(COMMON_PATH)/src/vio_test/multi_process.cpp)
	SRCS += $(wildcard $(COMMON_PATH)/src/vio_test/video_codec.c)
	SRCS += $(wildcard $(COMMON_PATH)/src/vio_test/yuv_draw_rect.c)
	CXXFLAGS += -DMULTI_PROCESS
	LDFLAGS += -L${BPU_PATH}/lib
	INCS += -I${BPU_PATH}/include -I${BPU_PATH}/include/hbdk -I${BPU_PATH}/include/ucp/include
	LIBS += -lbpu -lhbrt4 -ldnn -lopencv_world -lhlog -lhbucp -lhbtl_ext_dnn -lhbtl -lperfetto_sdk #-lhbrt_bayes_aarch64
	LIBS += -lmultimedia 
else
	CFLAGS += -Wall
	CXXFLAGS += -Wall
endif

build: ${OBJECT}

Q:= 

$(OBJECT): $(OBJS)
	$(Q)mkdir -p $(abspath $(dir $@))
	$(Q)echo CC $@
	$(Q)$(CXX) $(CFLAGS) $(INCS) $^ $(LDFLAGS) $(LIBS) -o $@

${OUT_DIR}/%.o: %.c
	$(Q)mkdir -p $(abspath $(dir $@))
	$(Q)echo CC $@
	$(Q)$(CC) $(CFLAGS) $(INCS) -c $< $(LDFLAGS) $(LIBS) -o $@

${OUT_DIR}/%.o : %.cpp
	$(Q)mkdir -p $(abspath $(dir $@))
	$(Q)echo CXX $@
	$(CXX) $(INCS) $(CXXFLAGS) -c $< $(LDFLAGS) $(LIBS) -o $@


clean :
	rm -rf *.o $(OBJECT)

install:
	$(Q)install -d ${TEST_INSTALL_DIR}/testcase/S09_VPS/feature_test/bin/
	install -m 0755 $(OBJECT) ${TEST_INSTALL_DIR}/testcase/S09_VPS/feature_test/bin/

