OUT_DIR = ${MODULE_OUT_DIR}

.PHONY: build install clean

BIN_NAME = isp_api_test

COMMON_PATH = ../../../../common/
SRCS = $(wildcard ./*.cpp)
# SRCS += $(wildcard $(COMMON_PATH)/src/vio_test/*.c)
SRCS += $(wildcard ../../../../common/src/vio_test/vio_test_utilities.c)
OBJS = $(addprefix ${OUT_DIR}/, $(patsubst %.c,%.o,$(patsubst %.cpp,%.o,$(SRCS))))

BIN_TEST1 = ${OUT_DIR}/${BIN_NAME}
OBJECT = ${BIN_TEST1}

USER_API_VERSION_MAJOR := 1
USER_API_VERSION_MINOR := 0
USER_API_VERSION_PATCH := 0

DEFINES += -DUSER_API_VERSION_MAJOR=${USER_API_VERSION_MAJOR}
DEFINES += -DUSER_API_VERSION_MINOR=${USER_API_VERSION_MINOR}
DEFINES += -DUSER_API_VERSION_PATCH=${USER_API_VERSION_PATCH}
DEFINES += -DTEST_USE_ALOG=1 -DLOG_TAG=\"ISP_API_TEST\"

CFLAGS += -Wall
CFLAGS += $(DEFINES)
CFLAGS += -Wno-int-to-pointer-cast -Wno-pointer-to-int-cast -Wno-sizeof-pointer-memaccess

CXXFLAGS += $(DEFINES)
CXXFLAGS += -Wall
LDFLAGS := -L${OUTPUT_HBROOTFS_DIR}/usr/lib -L${OUTPUT_HBROOTFS_DIR}/usr/lib/aarch64-linux-gnu ${LDFLAGS}
# LDFLAGS += -L../../../../common/libcjson
# LDFLAGS += -L../../../../common/libmd5

INCS := -I${OUTPUT_HBROOTFS_DIR}/include ${INCS}
INCS += -I../include
INCS += -I../../../../common/include

# LIBS += -lcjson -lmd5
LIBS += -lpthread -ldl -lgtest -lgtest_main
LIBS += -lvio -lcam -lvpf -lgdcbin 
LIBS += -lalog -lhbmem
ifeq ($(HR_TARGET_PROJECT), j6e)
	CFLAGS += -DJ6E_SOC
endif

ifeq ($(HR_TARGET_PROJECT), j6p)
    CFLAGS += -DJ6P_SOC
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
	$(CC) $(INCS) $(CFLAGS) -c $< $(LDFLAGS) $(LIBS) -o $@

# ${OUT_DIR}/%.o: ../../../../common/src/isp_test/%.c
# 	$(Q)mkdir -p $(abspath $(dir $@))
# 	$(Q)echo CC $@
# 	$(CXX) $(INCS) $(CXXFLAGS) -c $< $(LDFLAGS) $(LIBS) -o $@

${OUT_DIR}/%.o : %.cpp
	$(Q)mkdir -p $(abspath $(dir $@))
	$(Q)echo CXX $@
	$(CXX) $(INCS) $(CXXFLAGS) -c $< $(LDFLAGS) $(LIBS) -o $@


clean :
	rm -rf *.o $(OBJECT)

install:
	$(Q)install -d ${TEST_INSTALL_DIR}/testcase/S08_ISP/api_test/bin/
	install -m 0755 $(OBJECT) ${TEST_INSTALL_DIR}/testcase/S08_ISP/api_test/bin/
