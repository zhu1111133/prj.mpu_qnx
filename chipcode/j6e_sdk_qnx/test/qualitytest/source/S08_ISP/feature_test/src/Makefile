OUT_DIR = ${MODULE_OUT_DIR}/src

.PHONY: build install clean

ENABLE_HBPLAYER  = yes

BIN_NAME = isp_os_test

SRCS = $(wildcard ./*.c)
SRCS += $(wildcard ../../../../common/src/isp_test/*.c)
SRCS += $(wildcard ../../../../common/src/vio_test/vio_test_utilities.c)
OBJS = $(addprefix ${OUT_DIR}/, $(patsubst %.c, %.o, ${SRCS}))

CHECK_INFO = yes

BIN_TEST1 = ${OUT_DIR}/${BIN_NAME}
OBJECT = ${BIN_TEST1}

USER_API_VERSION_MAJOR := 1
USER_API_VERSION_MINOR := 0
USER_API_VERSION_PATCH := 0

DEFINES += -DUSER_API_VERSION_MAJOR=${USER_API_VERSION_MAJOR}
DEFINES += -DUSER_API_VERSION_MINOR=${USER_API_VERSION_MINOR}
DEFINES += -DUSER_API_VERSION_PATCH=${USER_API_VERSION_PATCH}
DEFINES += -DTEST_USE_ALOG=1

CFLAGS += -Wall -g
CFLAGS += $(DEFINES)-DENABLE_HBPLAYER
CFLAGS += -Wno-int-to-pointer-cast -Wno-pointer-to-int-cast -Wno-sizeof-pointer-memaccess
CFLAGS += -DTEST_USE_ALOG -DLOG_TAG=\"ISP_TEST\"

CXXFLAGS  += $(DEFINES)
CXXFLAGS += -Wall -g
CXXFLAGS += -DTEST_USE_ALOG -DLOG_TAG=\"ISP_TEST\"
LDFLAGS := -L${OUTPUT_HBROOTFS_DIR}/usr/lib -L${OUTPUT_HBROOTFS_DIR}/usr/lib/aarch64-linux-gnu ${LDFLAGS}

INCS := -I${OUTPUT_HBROOTFS_DIR}/include ${INCS}
INCS += -I../include
INCS += -I../../../../common/include/

LIBS += -lcjson
LIBS += -lpthread -ldl
LIBS += -lvio -lcam -lvpf -lgdcbin
LIBS += -lalog -lhbmem
ifeq ($(HR_TARGET_PROJECT), j6e)
	CFLAGS += -DJ6E_SOC
endif

ifeq ($(HR_TARGET_PROJECT), j6p)
        CFLAGS += -DJ6P_SOC
endif

ifeq ($(ENABLE_HBPLAYER), yes)
    CFLAGS += -DENABLE_HBPLAYER
    CXXFLAGS += -DENABLE_HBPLAYER
    LIBS   += -lhbplayer
endif


build: ${OBJECT}

Q:= 

$(OBJECT): $(OBJS)
	echo $(CFLAGS) >test.log
	$(Q)mkdir -p $(abspath $(dir $@))
	$(Q)echo CC $@
	$(Q)$(CXX) $(CFLAGS) $(INCS) $^ $(LDFLAGS) $(LIBS) -o $@

${OUT_DIR}/%.o: %.c
	$(Q)mkdir -p $(abspath $(dir $@))
	$(Q)echo CC $@
	$(CXX) $(INCS) $(CXXFLAGS) -c $< $(LDFLAGS) $(LIBS) -o $@

${OUT_DIR}/%.o : %.cpp
	$(Q)mkdir -p $(abspath $(dir $@))
	$(Q)echo CXX $@
	$(CXX) $(INCS) $(CXXFLAGS) -c $< $(LDFLAGS) $(LIBS) -o $@


clean :
	rm -rf *.o $(OBJECT)

install:
	$(Q)install -d ${TEST_INSTALL_DIR}/testcase/S08_ISP/feature_test/bin/
	install -m 0755 $(OBJECT) ${TEST_INSTALL_DIR}/testcase/S08_ISP/feature_test/bin/

