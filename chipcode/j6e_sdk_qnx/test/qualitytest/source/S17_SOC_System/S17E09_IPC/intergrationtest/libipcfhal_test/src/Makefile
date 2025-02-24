OUT_DIR = ${MODULE_OUT_DIR}/src

.PHONY: build install clean

BIN_NAME = libipcfhal_case
SRCS = $(wildcard ./*.cpp)
OBJS = $(addprefix ${OUT_DIR}/, $(patsubst %.cpp, %.o, ${SRCS}))
OBJECT := ${MODULE_OUT_DIR}/$(BIN_NAME)
JSON_FILE += ipcf_config.json
SH_FILE = $(wildcard ./*.sh)

USER_API_VERSION_MAJOR := 1
USER_API_VERSION_MINOR := 0
USER_API_VERSION_PATCH := 0

DEFINES += -DUSER_API_VERSION_MAJOR=${USER_API_VERSION_MAJOR}
DEFINES += -DUSER_API_VERSION_MINOR=${USER_API_VERSION_MINOR}
DEFINES += -DUSER_API_VERSION_PATCH=${USER_API_VERSION_PATCH}

CFLAGS += -DDEBUG
CXXFLAGS += -DDEBUG
CFLAGS += -Wall $(DEFINES)
CXXFLAGS += -Wall $(DEFINES)
LDFLAGS := -L${OUTPUT_HBROOTFS_DIR}/usr/lib ${LDFLAGS}
INCS := $(INCS)
LIBS += -lhbipcfhal -lpthread -lalog -lgtest -lgtest_main

build: ${OBJECT}

$(OBJECT): $(OBJS)
	$(Q)mkdir -p $(abspath $(dir $@))
	$(Q)echo CXX $@
	$(Q)${CXX} ${CFLAGS} ${INCS} $^ ${LDFLAGS} $(LIBS) -o $@

${OUT_DIR}/%.o: %.cpp
	$(Q)mkdir -p $(abspath $(dir $@))
	$(Q)echo CC $@
	$(Q)${CC} $(INCS) $(CFLAGS) -c $< -o $@

clean:
	rm -rf ${OUT_DIR}/*.o $(OBJECT)

install:
	$(Q)install -d ${TEST_INSTALL_DIR}/testcase/S17_SOC_System/S17E09_IPC/libipcfhal_test/bin/
	install -m 0755 $(OBJECT) ${TEST_INSTALL_DIR}/testcase/S17_SOC_System/S17E09_IPC/libipcfhal_test/bin/
	$(Q)install -d ${TEST_INSTALL_DIR}/testcase/S17_SOC_System/S17E09_IPC/libipcfhal_test/testsuite/
	install -m 0755 ${JSON_FILE} ${TEST_INSTALL_DIR}/testcase/S17_SOC_System/S17E09_IPC/libipcfhal_test/testsuite/
	install -m 0755 ${SH_FILE} ${TEST_INSTALL_DIR}/testcase/S17_SOC_System/S17E09_IPC/libipcfhal_test/testsuite/
	$(Q)install -d ${TEST_INSTALL_DIR}/testcase/S17_SOC_System/S17E09_IPC/libipcfhal_test/testsuite/
