OUT_DIR = ${MODULE_OUT_DIR}/src

.PHONY: build install clean

BIN_NAME = timesync_sample
SRCS = $(wildcard ./*.c)
OBJS = $(addprefix ${OUT_DIR}/, $(patsubst %.c, %.o, ${SRCS}))
OBJECT := ${MODULE_OUT_DIR}/$(BIN_NAME)

USER_API_VERSION_MAJOR := 1
USER_API_VERSION_MINOR := 0
USER_API_VERSION_PATCH := 0

DEFINES += -DUSER_API_VERSION_MAJOR=${USER_API_VERSION_MAJOR}
DEFINES += -DUSER_API_VERSION_MINOR=${USER_API_VERSION_MINOR}
DEFINES += -DUSER_API_VERSION_PATCH=${USER_API_VERSION_PATCH}

JSON = ./timesync_ipcf_config.json
CFLAGS += -Wall $(DEFINES)
CXXFLAGS += -Wall $(DEFINES)
LDFLAGS := -L${OUTPUT_HBROOTFS_DIR}/usr/lib ${LDFLAGS}
INCS := -I${DEPLOY_ROOTFS_DEV_DIR}/usr/include -I${OUTPUT_HBROOTFS_DIR}/../../../hbre/libipc/libipcfhal/include/ -I${OUTPUT_HBROOTFS_DIR}/../../../hbre/timesync/include/ $(INCS)
LIBS += -lhbipcfhal -lhbtimesynchal -lpthread -lalog
build: ${OBJECT}

$(OBJECT): $(OBJS)
	$(Q)mkdir -p $(abspath $(dir $@))
	$(Q)echo CXX $@
	$(Q)${CXX} ${CFLAGS} ${INCS} $^ ${LDFLAGS} $(LIBS) -o $@

${OUT_DIR}/%.o: %.c
	$(Q)mkdir -p $(abspath $(dir $@))
	$(Q)echo CXX $@
	$(Q)${CXX} $(INCS) $(CFLAGS) -c $< -o $@

clean:
	rm -rf ${OUT_DIR}/*.o $(OBJECT)


install:
	$(Q)install -d ${TEST_INSTALL_DIR}/sample/S83_Sample/S83E10_Timesync/timesync_sample/bin/
	$(Q)install -m 0755 $(OBJECT) ${TEST_INSTALL_DIR}/sample/S83_Sample/S83E10_Timesync/timesync_sample/bin/
	install $(JSON) -m 0755 ${TEST_INSTALL_DIR}/sample/S83_Sample/S83E10_Timesync/timesync_sample/bin/
	install -d ${TEST_INSTALL_DIR}/sample/S83_Sample/S83E10_Timesync/timesync_sample/third_party/bin/
	install -d ${TEST_INSTALL_DIR}/sample/S83_Sample/S83E10_Timesync/timesync_sample/third_party/etc/
	install -m 0755 ./third_party/bin/* ${TEST_INSTALL_DIR}/sample/S83_Sample/S83E10_Timesync/timesync_sample/third_party/bin/
	install -m 0755 ./third_party/etc/* ${TEST_INSTALL_DIR}/sample/S83_Sample/S83E10_Timesync/timesync_sample/third_party/etc/

