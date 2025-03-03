OUT_DIR = ${MODULE_OUT_DIR}/src

.PHONY: build install clean

BIN_NAME = test_codec_api
OBJECT = ${OUT_DIR}/$(BIN_NAME)

PRODUCT := J6

DEFINES += -D$(PRODUCT)

CFLAGS  += $(DEFINES)
CFLAGS  += -g -Wno-format -Wl,--fatal-warning -ffunction-sections -fdata-sections $(INCLUDES) -Wno-strict-aliasing -w
ifneq ($(ASAN), )
    CFLAGS += -fsanitize=address -fsanitize=leak -fsanitize-recover=address
endif

CXXFLAGS  += $(DEFINES)
CXXFLAGS += -Wall
LDFLAGS := -L${OUT_DIR} ${LDFLAGS}
#LDFLAGS += -L./lib/gtest
#LDFLAGS += -L./lib/

USE_PTHREAD      = yes
USE_RTL_SIM      = no
LINT_HOME        = etc/lint

INCS := -I${SRC_PATH}/src ${INCS}
INCS += -I${DEPLOY_ROOTFS_DEV_DIR}/usr/include/
INCS += -I${DEPLOY_ROOTFS_DEV_DIR}/include/
INCS += -I${SRC_PATH}/src/include

LIBS  += -lgtest -lgtest_main
#LIBS  += -lcjson -lcjson_utils

ifeq ($(USE_PTHREAD), yes)
    LIBS  += -lpthread
endif

LIBS  += -lmultimedia -lavformat -lavcodec -lavutil -lswresample -lvio
LIBS  += -lffmedia
LIBS  += -lvpf

SOURCES = main.cpp \
          common.cpp \
	#   aacenc.c \
    #       aacdec.c

SOURCES += $(wildcard ./**/*.cpp)
SOURCES += $(wildcard ./**/*.c)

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
	$(Q)install -d ${TEST_INSTALL_DIR}/testcase/S07_Codec/testsuite/
