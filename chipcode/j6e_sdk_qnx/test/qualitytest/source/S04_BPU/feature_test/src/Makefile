OUT_DIR = ${MODULE_OUT_DIR}/src

.PHONY: build install clean

BIN_NAME = bpu_os_test

QUALITYTEST = ../../../../
COMMON_DIR = ../../../../common

SRCS = $(wildcard ./*.cpp)
SRCS += $(wildcard ${COMMON_DIR}/src/isp_test/md5.c)
OBJS = $(addprefix ${OUT_DIR}/, $(patsubst %.c, %.o, $(patsubst %.cpp, %.o, ${SRCS})))

BIN_TEST1 = ${OUT_DIR}/${BIN_NAME}
OBJECT = ${BIN_TEST1}

USER_API_VERSION_MAJOR := 1
USER_API_VERSION_MINOR := 0
USER_API_VERSION_PATCH := 0

DEFINES += -DUSER_API_VERSION_MAJOR=${USER_API_VERSION_MAJOR}
DEFINES += -DUSER_API_VERSION_MINOR=${USER_API_VERSION_MINOR}
DEFINES += -DUSER_API_VERSION_PATCH=${USER_API_VERSION_PATCH}
DEFINES += -DTEST_USE_ALOG=1

CFLAGS += -std=c11 -D_POSIX_C_SOURCE=199309L -D_GNU_SOURCE -Wall -O0 -g3
CFLAGS += $(DEFINES)
CFLAGS += -Wno-int-to-pointer-cast -Wno-pointer-to-int-cast -Wno-sizeof-pointer-memaccess

CXXFLAGS  += $(DEFINES)
CXXFLAGS += -std=c++17 -Wall -O0 -g3

LDFLAGS := -L${OUTPUT_HBROOTFS_DIR}/usr/lib -L${OUTPUT_HBROOTFS_DIR}/usr/lib/aarch64-linux-gnu ${LDFLAGS}
LDFLAGS += -L../lib

INCS := -I${OUTPUT_HBROOTFS_DIR}/include ${INCS}
INCS += -I../include
INCS += -I../include/hbdk
INCS += -I${COMMON_DIR}/include
INCS += -I${QUALITYTEST}

LIBS += -lpthread -ldl 
LIBS += -lbpu -lhbrt4 -lhbtl 
LIBS += -lalog -lhbmem -lhb_crypto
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

${OUT_DIR}/%.o : %.cpp
	$(Q)mkdir -p $(abspath $(dir $@))
	$(Q)echo CXX $@
	$(CXX) $(INCS) $(CXXFLAGS) -c $< $(LDFLAGS) $(LIBS) -o $@


clean :
	rm -rf *.o $(OBJECT)

install:
	$(Q)install -d ${TEST_INSTALL_DIR}/testcase/S04_BPU/feature_test/bin/
	install -m 0755 $(OBJECT) ${TEST_INSTALL_DIR}/testcase/S04_BPU/feature_test/bin/

