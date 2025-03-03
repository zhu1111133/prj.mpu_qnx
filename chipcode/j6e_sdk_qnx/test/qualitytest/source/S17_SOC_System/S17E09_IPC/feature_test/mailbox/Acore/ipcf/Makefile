OUT_DIR = ${MODULE_OUT_DIR}/feature_test/mailbox/Acore/ipcf

.PHONY: build install clean

BIN_NAME = ipcf_mailbox_test

#INCS := -I${SRC_PATH}/src ${INCS}

SRCS += $(wildcard ./*.cpp)
SRCS += $(wildcard ../common/*.cpp)

OBJS = $(addprefix ${OUT_DIR}/, $(patsubst %.cpp, %.o, ${SRCS}))

BIN_TEST1 = ${OUT_DIR}/${BIN_NAME}
OBJECT = ${BIN_TEST1}
JSON_FILE += ipcf_config.json

USER_API_VERSION_MAJOR := 1
USER_API_VERSION_MINOR := 0
USER_API_VERSION_PATCH := 0

DEFINES += -DUSER_API_VERSION_MAJOR=${USER_API_VERSION_MAJOR}
DEFINES += -DUSER_API_VERSION_MINOR=${USER_API_VERSION_MINOR}
DEFINES += -DUSER_API_VERSION_PATCH=${USER_API_VERSION_PATCH}

CFLAGS += -Wall
CFLAGS  += $(DEFINES)
CFLAGS += -Wno-int-to-pointer-cast -Wno-pointer-to-int-cast -Wno-sizeof-pointer-memaccess

CXXFLAGS  += $(DEFINES)
CXXFLAGS += -Wall
LDFLAGS := -L${OUT_DIR}  ${LDFLAGS}
LDFLAGS += -L/data-1/danlei.wang/j6_workspace/linux_build/test/qualitytest/common/lib

INCS := -I${SRC_PATH}/src/include  ${INCS}
INCS += -I../common
LIBS += -lpthread -ldl -lgtest -lgtest_main
LIBS += -lalog -lhbipcfhal -lstdc++ -lhbmem

all: build
build: ${OBJECT}

$(OBJECT): $(OBJS)
	$(info $(LDFLAGS))
	$(info $(INCS))
	$(Q)mkdir -p $(abspath $(dir $@))
	$(Q)echo CC $@
	$(CC) $(CFLAGS) $(INCS) $^ $(LDFLAGS) $(LIBS) -o $@

${OUT_DIR}/%.o: %.c
	$(Q)mkdir -p $(abspath $(dir $@))
	$(Q)echo CC $@
	$(Q)$(CC) $(INCS) -c $< -o $@

${OUT_DIR}/%.o : %.cpp
	$(info $(LDFLAGS))
	$(info $(INCS))
	$(Q)mkdir -p $(abspath $(dir $@))
	$(Q)echo CXX $@
	$(CXX) $(INCS) $(CXXFLAGS) -c $< $(LDFLAGS) $(LIBS) -o $@

clean :
	rm -rf *.o $(OBJECT)

install:
	$(Q)install -d ${TEST_INSTALL_DIR}/testcase/S17_SOC_System/S17E09_IPC/bin/
	install -m 0755 $(OBJECT) ${TEST_INSTALL_DIR}/testcase/S17_SOC_System/S17E09_IPC/bin/
	$(Q)install -d ${TEST_INSTALL_DIR}/testcase/S17_SOC_System/S17E09_IPC/bin/
	install -m 0755 ${JSON_FILE} ${TEST_INSTALL_DIR}/testcase/S17_SOC_System/S17E09_IPC/bin/
