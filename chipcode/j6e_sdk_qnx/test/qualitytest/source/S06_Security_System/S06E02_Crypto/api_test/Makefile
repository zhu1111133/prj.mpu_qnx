include ../Makefile.in

BUILD_OUTPUT_PATH = ${MODULE_OUT_DIR}


USER_API_VERSION_MAJOR := 1
USER_API_VERSION_MINOR := 0
USER_API_VERSION_PATCH := 0

DEFINES += -DUSER_API_VERSION_MAJOR=${USER_API_VERSION_MAJOR}
DEFINES += -DUSER_API_VERSION_MINOR=${USER_API_VERSION_MINOR}
DEFINES += -DUSER_API_VERSION_PATCH=${USER_API_VERSION_PATCH}

CXXFLAGS  += $(DEFINES)
CXXFLAGS += -g -fPIC
LDFLAGS := -L${BUILD_OUTPUT_PATH} ${LDFLAGS}

INCS := -I${DEPLOY_ROOTFS_DEV_DIR}/usr/include/aarch64-linux-gnu -I${OUTPUT_HBROOTFS_DIR}/include/ -I./inc ${INCS}

# Set lib files name and path
#LDFLAGS += -L../lib
LIBS  += -lgtest -lgtest_main
LIBS  += -lhb_crypto -lhsm_engine -lhsm_crypto -lsecure_storage -lteec -lcrypto -lalog -lpthread
CFLAGS += -g -fPIC

CFILES = $(wildcard src/*.c)
COBJS = $(addprefix ${BUILD_OUTPUT_PATH}/, $(patsubst %.c, %.o, ${CFILES}))

CPPFILES = $(wildcard src/*.cpp)
CPPOBJS = $(addprefix ${BUILD_OUTPUT_PATH}/, $(patsubst %.cpp, %.o, ${CPPFILES}))

TARGETS = $(addprefix ${BUILD_OUTPUT_PATH}/, $(patsubst %.cpp, %, ${CPPFILES}))

.PHONY: build clean install
build: $(TARGETS)

$(TARGETS): ${BUILD_OUTPUT_PATH}/%:%.cpp $(COBJS)
	mkdir -p $(abspath $(dir $@))
	echo CXX $@
	$(CXX) $(CXXFLAGS) $(INCS) $^ $(LDFLAGS) $(LIBS) -o $@

$(COBJS) : $(CFILES)
	mkdir -p $(abspath $(dir $@))
	echo CC $@
	$(CC) $(CFLAGS) $(INCS) -c $< $(LDFLAGS) $(LIBS)  -o $@

$(CPPOBJS) : $(CPPFILES)
	mkdir -p $(abspath $(dir $@))
	echo CXX $@
	$(CXX) $(INCS) $(CXXFLAGS) -c $< $(LDFLAGS) $(LIBS) -o $@

.PHONY : clean
clean:
	rm -rf $(COBJS) $(CPPOBJS) $(TARGETS)

install:
	$(Q)install -d ${TEST_INSTALL_DIR}/testcase/S06_Security_System/bin/
	install -m 0755 $(TARGETS) ${TEST_INSTALL_DIR}/testcase/S06_Security_System/bin/
	install -m 0755 ./crypto_api_test.sh ${TEST_INSTALL_DIR}/testcase/S06_Security_System/bin/