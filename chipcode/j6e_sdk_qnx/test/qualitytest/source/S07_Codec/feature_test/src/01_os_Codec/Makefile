OUT_DIR = ${MODULE_OUT_DIR}/src/01_os_Codec

.PHONY: build install clean

BIN_NAME = test_codec

OBJCPP = $(addprefix ${OUT_DIR}/, $(patsubst %.cpp, %.o, $(wildcard *.cpp ../common/*.cpp)))
#OBJC = $(addprefix ${OUT_DIR}/, $(patsubst %.c, %.o, ../common/aacenc.c ../common/aacdec.c ))
OBJC = $(addprefix ${OUT_DIR}/, $(patsubst %.c, %.o, ../common/aacenc.c ../common/aacdec.c ../../../../../common/src/vio_test/vio_test_utilities.c  ../../../../../common/src/vio_test/stitch_test_utilities.c))
OBJS = $(OBJCPP) $(OBJC)


BIN_TEST1 = ${OUT_DIR}/${BIN_NAME}
OBJECT = ${BIN_TEST1}

USER_API_VERSION_MAJOR := 1
USER_API_VERSION_MINOR := 0
USER_API_VERSION_PATCH := 0

DEFINES += -DUSER_API_VERSION_MAJOR=${USER_API_VERSION_MAJOR}
DEFINES += -DUSER_API_VERSION_MINOR=${USER_API_VERSION_MINOR}
DEFINES += -DUSER_API_VERSION_PATCH=${USER_API_VERSION_PATCH}
DEFINES += -DTEST_USE_ALOG=1 -DLOG_TAG=\"CODEC_TEST\"

CFLAGS += -Wall
CFLAGS += $(DEFINES)
CFLAGS += -Wno-int-to-pointer-cast -Wno-pointer-to-int-cast -Wno-sizeof-pointer-memaccess -Wno-format -Wno-format-truncation


CXXFLAGS  += $(DEFINES) -Wno-format -Wno-format-truncation
#CXXFLAGS += -Wall
LDFLAGS := -L${OUTPUT_HBROOTFS_DIR}/usr/lib -L${OUTPUT_HBROOTFS_DIR}/usr/lib/aarch64-linux-gnu ${LDFLAGS}

INCS := -I${OUTPUT_HBROOTFS_DIR}/include ${INCS}
INCS += -I${DEPLOY_ROOTFS_DEV_DIR}/usr/include/
INCS += -I${DEPLOY_ROOTFS_DEV_DIR}/include/
INCS += -I../../include -I../..
INCS += -I../../../../../common/include/
INCS += -I../../../../S09_VPS/feature_test/include/

LIBS += -lpthread -ldl -lgtest -lgtest_main -lstdc++
LIBS += -lalog -lhbmem
LIBS += -lmultimedia -lavformat -lavcodec -lavutil -lswresample -lcam -lvio -lgdcbin -lffmedia -lrt -lcjson
LIBS += -lvpf  -lgdcbin 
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
	$(Q)$(CC) $(CFLAGS) $(INCS) -c $< $(LDFLAGS) $(LIBS)  -o $@

${OUT_DIR}/%.o: %.cpp
	$(Q)mkdir -p $(abspath $(dir $@))
	$(Q)echo CXX $@
	$(CXX) $(INCS) $(CXXFLAGS) -c $< $(LDFLAGS) $(LIBS) -o $@


clean :
	rm -rf *.o $(OBJECT)

install:
	$(Q)install -d ${TEST_INSTALL_DIR}/testcase/S07_Codec/feature_test/bin/
	install -m 0755 $(OBJECT) ${TEST_INSTALL_DIR}/testcase/S07_Codec/feature_test/bin/

