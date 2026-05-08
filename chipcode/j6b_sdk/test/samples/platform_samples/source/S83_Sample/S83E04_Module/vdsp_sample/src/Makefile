OUT_DIR = ${MODULE_OUT_DIR}/src

.PHONY: build install clean

BIN_NAME = vdsp_sample
SRCS = $(wildcard ./*.c)
OBJS = $(addprefix ${OUT_DIR}/, $(patsubst %.c, %.o, ${SRCS}))
OBJECT := ${MODULE_OUT_DIR}/$(BIN_NAME)

USER_API_VERSION_MAJOR := 1
USER_API_VERSION_MINOR := 0
USER_API_VERSION_PATCH := 0

DEFINES += -DUSER_API_VERSION_MAJOR=${USER_API_VERSION_MAJOR}
DEFINES += -DUSER_API_VERSION_MINOR=${USER_API_VERSION_MINOR}
DEFINES += -DUSER_API_VERSION_PATCH=${USER_API_VERSION_PATCH}

CFLAGS += -Wall $(DEFINES)
CXXFLAGS += -Wall $(DEFINES)
LDFLAGS := -L${OUTPUT_HBROOTFS_DIR}/usr/lib ${LDFLAGS}
LIBS += -lvdsp -lrpmsg -lhbmem -lalog -lpthread

build: ${OBJECT}

$(OBJECT): $(OBJS)
	$(Q)mkdir -p $(abspath $(dir $@))
	$(Q)echo CC $@
	$(Q)${CC} ${CFLAGS} ${INCS} $^ ${LDFLAGS} $(LIBS) -o $@

${OUT_DIR}/%.o: %.c
	$(Q)mkdir -p $(abspath $(dir $@))
	$(Q)echo CC $@
	$(Q)${CC} $(INCS) $(CFLAGS) -c $< -o $@

clean:
	rm -rf ${OUT_DIR}/*.o $(OBJECT)

install:
	$(Q)install -d ${TEST_INSTALL_DIR}/sample/S83_Sample/S83E04_Module/vdsp_sample/bin/
	$(Q)install -d ${TEST_INSTALL_DIR}/sample/S83_Sample/S83E04_Module/vdsp_sample/res/
	$(Q)install -m 0755 $(OBJECT) ${TEST_INSTALL_DIR}/sample/S83_Sample/S83E04_Module/vdsp_sample/bin/
	$(Q)install -m 0644 ${OUTPUT_BUILD_DIR}/vdsp_fw/vdsp0_libxi ${TEST_INSTALL_DIR}/sample/S83_Sample/S83E04_Module/vdsp_sample/res/

	ln -sfv vdsp0_libxi ${TEST_INSTALL_DIR}/sample/S83_Sample/S83E04_Module/vdsp_sample/res/q8sample
	ln -sfv vdsp0_libxi ${TEST_INSTALL_DIR}/sample/S83_Sample/S83E04_Module/vdsp_sample/res/vdsp0
