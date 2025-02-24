OUT_DIR = ${MODULE_OUT_DIR}/src

.PHONY: build install clean

BIN_NAME = libipc_apitest
SRCS = $(wildcard ./*.cpp)
OBJS = $(addprefix ${OUT_DIR}/, $(patsubst %.cpp, %.o, ${SRCS}))
OBJECT := ${MODULE_OUT_DIR}/$(BIN_NAME)
SH_FILE += res/ipcf_config.json

USER_API_VERSION_MAJOR := 1
USER_API_VERSION_MINOR := 0
USER_API_VERSION_PATCH := 0

DEFINES += -DUSER_API_VERSION_MAJOR=${USER_API_VERSION_MAJOR}
DEFINES += -DUSER_API_VERSION_MINOR=${USER_API_VERSION_MINOR}
DEFINES += -DUSER_API_VERSION_PATCH=${USER_API_VERSION_PATCH}

CFLAGS += -Wall $(DEFINES)
CXXFLAGS += -Wall $(DEFINES)
LDFLAGS := -L${OUTPUT_HBROOTFS_DIR}/usr/lib ${LDFLAGS}
INCS := $(INCS)
LIBS += -lrpmsg -lpthread -lalog -lgtest -lgtest_main -lhbipcfhal -lvdsp -lhbmem

build: ${OBJECT}

$(OBJECT): $(OBJS)
	$(Q)mkdir -p $(abspath $(dir $@))
	$(Q)echo CXX $@
	$(Q)${CXX} ${CFLAGS} ${INCS} $^ ${LDFLAGS} $(LIBS) -o $@

${OUT_DIR}/%.o: %.cpp
	$(Q)mkdir -p $(abspath $(dir $@))
	$(Q)echo CXX $@
	$(Q)${CXX} $(INCS) $(CFLAGS) -c $< -o $@

clean:
	rm -rf ${OUT_DIR}/*.o $(OBJECT)

install:
	$(Q)install -d ${TEST_INSTALL_DIR}/testcase/S17_SOC_System/S17E09_IPC/api_test/bin/
	install -m 0755 $(OBJECT) ${TEST_INSTALL_DIR}/testcase/S17_SOC_System/S17E09_IPC/api_test/bin/
	$(Q)install -d ${TEST_INSTALL_DIR}/testcase/S17_SOC_System/S17E09_IPC/api_test/testsuite/
	install -m 0755 ${SH_FILE} ${TEST_INSTALL_DIR}/testcase/S17_SOC_System/S17E09_IPC/api_test/testsuite/


