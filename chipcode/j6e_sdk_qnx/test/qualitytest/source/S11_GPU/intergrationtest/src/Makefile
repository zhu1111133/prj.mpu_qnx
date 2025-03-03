OUT_DIR = ${MODULE_OUT_DIR}/src

.PHONY: build install clean

BIN_NAME = gpu_test

SRCS += $(wildcard ./*.cpp)
SRCS += $(wildcard ./test_case/common/*.cpp)
SRCS += $(wildcard ./test_case/driver/*.cpp)
SRCS += $(wildcard ./test_case/egl/*.cpp)
SRCS += $(wildcard ./test_case/gbm/*.cpp)
SRCS += $(wildcard ./test_case/gles/*.cpp)
SRCS += $(wildcard ./test_case/opencl/*.cpp)
SRCS += $(wildcard ./test_case/vulkan/*.cpp)
SRCS += $(wildcard ./test_case/wsi/*.cpp)
OBJS = $(addprefix ${OUT_DIR}/, $(patsubst %.cpp, %.o, ${SRCS}))

BIN_PATH = ${SRC_PATH}/src/bin/
OBJECT = ${OUT_DIR}/${BIN_NAME}
DATA_PATH = ${SRC_PATH}/src/data/
SCRIPT_PATH = ${SRC_PATH}/src/test_script/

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

INCS := -I${SRC_PATH}/src/include \
	${INCS}

LIBS += -lpthread -lgtest -lgtest_main
LIBS += -lalog -lhbmem -lstdc++ -lEGL -lgbm -lGLESv2 -lOpenCL

build: ${OBJECT}

$(OBJECT): $(OBJS)
	$(Q)mkdir -p $(abspath $(dir $@))
	$(Q)echo CC $@
	$(Q)$(CC) $(CFLAGS) $(INCS) $^ $(LDFLAGS) $(LIBS) -o $@

${OUT_DIR}/%.o: %.c
	$(Q)mkdir -p $(abspath $(dir $@))
	$(Q)echo CC $@
	$(Q)$(CC) $(INCS) -c $< -o $@

${OUT_DIR}/%.o : %.cpp
	$(Q)mkdir -p $(abspath $(dir $@))
	$(Q)echo CXX $@
	$(CXX) $(INCS) $(CXXFLAGS) -c $< $(LDFLAGS) $(LIBS) -o $@

clean :
	rm -rf $(OUT_DIR)

install:
	$(Q)install -d ${TEST_INSTALL_DIR}/testcase/S11_GPU/bin/
	install -m 0755 $(OBJECT) ${TEST_INSTALL_DIR}/testcase/S11_GPU/bin/
	$(Q)install -d ${TEST_INSTALL_DIR}/testcase/S11_GPU/testsuit/
	cp -r $(DATA_PATH)/* ${TEST_INSTALL_DIR}/testcase/S11_GPU/testsuit/
	$(Q)install -d ${TEST_INSTALL_DIR}/testcase/S11_GPU/testsuit/test_script/
	cp -r ${SCRIPT_PATH}/* ${TEST_INSTALL_DIR}/testcase/S11_GPU/testsuit/test_script/
	chmod -R a+rx ${TEST_INSTALL_DIR}/testcase/S11_GPU/testsuit/
	$(Q)install -d ${TEST_INSTALL_DIR}/testcase/S11_GPU/bin/
	cp -r ${BIN_PATH}/* ${TEST_INSTALL_DIR}/testcase/S11_GPU/bin/