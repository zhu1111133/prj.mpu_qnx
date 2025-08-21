OUT_DIR = ${MODULE_OUT_DIR}/src

.PHONY: build install clean

BIN_NAME = libipcf_hal_sample
SRCS = $(wildcard ./*.cpp)
OBJS = $(addprefix ${OUT_DIR}/, $(patsubst %.cpp, %.o, ${SRCS}))
OBJECT := ${MODULE_OUT_DIR}/$(BIN_NAME)
JSON_FILE += ipcfhal_sample_config.json

USER_API_VERSION_MAJOR := 1
USER_API_VERSION_MINOR := 0
USER_API_VERSION_PATCH := 0

DEFINES += -DUSER_API_VERSION_MAJOR=${USER_API_VERSION_MAJOR}
DEFINES += -DUSER_API_VERSION_MINOR=${USER_API_VERSION_MINOR}
DEFINES += -DUSER_API_VERSION_PATCH=${USER_API_VERSION_PATCH}

CFLAGS += -Wall $(DEFINES)
CXXFLAGS += -Wall $(DEFINES)
LDFLAGS := -L${OUTPUT_HBROOTFS_DIR}/usr/lib ${LDFLAGS}
INCS := -I${DEPLOY_ROOTFS_DEV_DIR}/usr/include -I${OUTPUT_HBROOTFS_DIR}/../../../hbre/timesync/include/ $(INCS)
LIBS += -lhbipcfhal -lhbtimesynchal -lpthread -lalog 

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
	$(Q)install -d ${TEST_INSTALL_DIR}/sample/S83_Sample/S83E02_Communication/ipc_sample/bin/
	$(Q)install -m 0755 $(OBJECT) ${TEST_INSTALL_DIR}/sample/S83_Sample/S83E02_Communication/ipc_sample/bin/
	$(Q)install -d ${TEST_INSTALL_DIR}/sample/S83_Sample/S83E02_Communication/ipc_sample/testsuite/
	$(Q)install -m 0755 ${JSON_FILE} ${TEST_INSTALL_DIR}/sample/S83_Sample/S83E02_Communication/ipc_sample/testsuite/
