OUT_DIR = ${MODULE_OUT_DIR}/src

.PHONY: build install clean

BIN_NAME = vin_os_test

ENABLE_HBPLAYER  = yes

COMMON_PATH = ../../../../common
SRCS = $(wildcard ./*.c)
SRCS += $(wildcard $(COMMON_PATH)/src/vio_test/buf_queue.c)
SRCS += $(wildcard $(COMMON_PATH)/src/vio_test/gdc_json_parser.c)
SRCS += $(wildcard $(COMMON_PATH)/src/vio_test/list_vio.c)
SRCS += $(wildcard $(COMMON_PATH)/src/vio_test/stitch_test_utilities.c)
SRCS += $(wildcard $(COMMON_PATH)/src/vio_test/vio_test_utilities.c)
SRCS += $(wildcard $(COMMON_PATH)/src/isp_test/hbplay_vin_isp.c)
OBJS = $(addprefix ${OUT_DIR}/, $(patsubst %.c, %.o, ${SRCS}))

BIN_TEST1 = ${OUT_DIR}/${BIN_NAME}
OBJECT = ${BIN_TEST1}

USER_API_VERSION_MAJOR := 1
USER_API_VERSION_MINOR := 0
USER_API_VERSION_PATCH := 0

DEFINES += -DUSER_API_VERSION_MAJOR=${USER_API_VERSION_MAJOR}
DEFINES += -DUSER_API_VERSION_MINOR=${USER_API_VERSION_MINOR}
DEFINES += -DUSER_API_VERSION_PATCH=${USER_API_VERSION_PATCH}
DEFINES += -DTEST_USE_ALOG -DLOG_TAG=\"VIN_TEST\"

CFLAGS += -Wall
CFLAGS  += $(DEFINES)
CFLAGS += -Wno-int-to-pointer-cast -Wno-pointer-to-int-cast -Wno-sizeof-pointer-memaccess

CXXFLAGS  += $(DEFINES)
CXXFLAGS += -Wall
LDFLAGS := -L${OUTPUT_HBROOTFS_DIR}/usr/lib -L${OUTPUT_HBROOTFS_DIR}/usr/lib/aarch64-linux-gnu ${LDFLAGS} 

INCS := -I../include -I${OUTPUT_HBROOTFS_DIR}/include -I${COMMON_PATH}/include ${INCS}

LIBS += -lpthread -ldl -lcjson 
LIBS += -lvpf -lvio -lcam -lalog -lgdcbin -lhbmem -lhbplayer
ifeq ($(HR_TARGET_PROJECT), j6e)
	CFLAGS += -DJ6E_SOC
endif

ifeq ($(HR_TARGET_PROJECT), j6p)
        CFLAGS += -DJ6P_SOC
endif

build: ${OBJECT}

Q:= 

$(OBJECT): $(OBJS)
	echo $(CFLAGS) > test.log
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
	$(Q)install -d ${TEST_INSTALL_DIR}/testcase/S10_Camera/feature_test/bin/
	install -m 0755 $(OBJECT) ${TEST_INSTALL_DIR}/testcase/S10_Camera/feature_test/bin/


