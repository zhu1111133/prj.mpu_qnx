OUT_DIR = ${MODULE_OUT_DIR}/src

.PHONY: build install clean

BIN_NAME = multimedia_test
OBJECT = ${OUT_DIR}/$(BIN_NAME)
SH_FILE = ./multimedia_sw_test.sh ./multimedia_test.sh ./exit_test.sh ../res ../scripts

PRODUCT := J6

DEFINES += -D$(PRODUCT)

CFLAGS  += $(DEFINES)
CFLAGS += -Wno-int-to-pointer-cast -Wno-pointer-to-int-cast -Wno-sizeof-pointer-memaccess

CXXFLAGS  += $(DEFINES)
CXXFLAGS += -Wall
LDFLAGS := -L${OUT_DIR} ${LDFLAGS}
#LDFLAGS += -L./lib/gtest
#LDFLAGS += -L./lib/

USE_PTHREAD      = yes
USE_RTL_SIM      = no
LINT_HOME        = etc/lint
ENABLE_JPEG      = yes
ENABLE_AUDIO     = yes
ENABLE_MUXER     = yes
ENABLE_RECODER   = yes
ENABLE_VIO_CAM   = yes
ENABLE_DISPLAY   = no
ENABLE_WRITE_FILE = yes

INCS := -I${SRC_PATH}/src ${INCS}
INCS += -I${DEPLOY_ROOTFS_DEV_DIR}/usr/include/
INCS += -I${DEPLOY_ROOTFS_DEV_DIR}/include/

LIBS  += -lgtest -lgtest_main
#LIBS  += -lcjson -lcjson_utils

ifeq ($(USE_PTHREAD), yes)
    LIBS  += -lpthread
endif

LIBS  += -lmultimedia -lavformat -lavcodec -lavutil -lswresample
LIBS  += -lffmedia
LIBS  += -lvpf

SOURCES = main.cpp \
          common.cpp

SOURCES += media_codec/mediaCodecTest.cpp
SOURCES += media_codec/mediaCodecNodeTest.cpp
ifeq ($(ENABLE_JPEG), yes)
    CFLAGS += -DENABLE_JPEG
    CXXFLAGS += -DENABLE_JPEG
    SOURCES += media_codec/mediaCodecJpegTest.cpp
endif

ifeq ($(ENABLE_AUDIO), yes)
    CFLAGS += -DENABLE_AUDIO
    CXXFLAGS += -DENABLE_AUDIO
    SOURCES += media_codec/mediaCodecAudioTest.cpp aac/aacenc.c aac/aacdec.c
#               smoke_test/smokeAudioTest.cpp 
    LIBS  += -lvio -lffmedia
#-ltinyalsa
endif

ifeq ($(ENABLE_MUXER), yes)
    CFLAGS += -DENABLE_MUXER
    CXXFLAGS += -DENABLE_MUXER
    SOURCES += media_muxer/mediaMuxerTest.cpp
endif

ifeq ($(ENABLE_RECODER), yes)
    CFLAGS += -DENABLE_RECODER
    CXXFLAGS += -DENABLE_RECODER
    SOURCES += media_recorder/mediaRecorderTest.cpp
    LIBS  += -lvio
endif

ifeq ($(ENABLE_VIO_CAM), yes)
    CFLAGS += -DENABLE_VIO_CAM
    SOURCES += smoke_test/smokeTest.cpp
    LIBS  += -lvio -lcam
endif

ifeq ($(ENABLE_DISPLAY), yes)
    CFLAGS += -DENABLE_DISPLAY
    CXXFLAGS += -DENABLE_DISPLAY
    LIBS  += -lidu
endif

ifeq ($(ENABLE_WRITE_FILE), yes)
    CFLAGS += -DENABLE_WRITE_FILE
    CXXFLAGS += -DENABLE_WRITE_FILE
endif

#LIBS  += -ldiaglib -lvio_client -lvpm -lhb_api_isp -lgdcbin -lm
LIBS += -lstdc++ -lhbmem -lalog

OBJS=$(patsubst %.c,${OUT_DIR}/%.o,$(patsubst %.cpp,${OUT_DIR}/%.o,$(SOURCES)))

$(info $(OBJS))

build: $(OBJECT)

$(OBJECT): $(OBJS)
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
	rm -rf ${OUT_DIR}/*.o $(OBJECT)

install:
	$(Q)install -d ${TEST_INSTALL_DIR}/testcase/S07_Codec/bin/
	install -m 0755 $(OBJECT) ${TEST_INSTALL_DIR}/testcase/S07_Codec/bin/
	$(Q)install -d ${TEST_INSTALL_DIR}/testcase/S07_Codec/testsuite/out/
	cp -r ${SH_FILE} ${TEST_INSTALL_DIR}/testcase/S07_Codec/testsuite/
