OUT_DIR = ${MODULE_OUT_DIR}/src

.PHONY: build install clean

BIN_NAME = lpwm_dynamic_sample
SRCS = $(wildcard ./*.c)
OBJS = $(addprefix ${OUT_DIR}/, $(patsubst %.c, %.o, ${SRCS}))
OBJECT := ${MODULE_OUT_DIR}/$(BIN_NAME)

USER_API_VERSION_MAJOR := 1
USER_API_VERSION_MINOR := 0
USER_API_VERSION_PATCH := 0

DEFINES += -DUSER_API_VERSION_MAJOR=${USER_API_VERSION_MAJOR}
DEFINES += -DUSER_API_VERSION_MINOR=${USER_API_VERSION_MINOR}
DEFINES += -DUSER_API_VERSION_PATCH=${USER_API_VERSION_PATCH}

ENABLE_HBPLAYER  = yes

CFLAGS += -Wall $(DEFINES)
CXXFLAGS += -Wall $(DEFINES)
LDFLAGS := -L${SRC_PATH}/third_party/json/lib -L${OUTPUT_HBROOTFS_DIR}/usr/lib ${LDFLAGS}
INCS := -I${OUTPUT_HBROOTFS_DIR}/../../../hbre/camsys/libvio/include/ $(INCS)
LIBS += -lvio -lpthread -lalog -lhbmem

ifeq ($(ENABLE_HBPLAYER), yes)
    CFLAGS += -DENABLE_HBPLAYER
    CXXFLAGS += -DENABLE_HBPLAYER
    LIBS   += -lhbplayer
endif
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
	$(Q)install -d ${TEST_INSTALL_DIR}/sample/S83_Sample/S83E04_Module/lpwm_dynamic_sample/bin/
	$(Q)install -m 0755 $(OBJECT) ${TEST_INSTALL_DIR}/sample/S83_Sample/S83E04_Module/lpwm_dynamic_sample/bin/

	$(Q)cp -rf ../cfg ${TEST_INSTALL_DIR}/sample/S83_Sample/S83E04_Module/lpwm_dynamic_sample
