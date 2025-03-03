OUT_DIR = ${MODULE_OUT_DIR}/src

.PHONY: build install clean

BIN_NAME = hbcanhaltest

SRCS = $(wildcard *.c)
OBJS = $(addprefix ${OUT_DIR}/, $(patsubst %.c, %.o, ${SRCS}))

OBJECT = ${OUT_DIR}/${BIN_NAME}
SCRIPTS = ./scripts/canhal_test.sh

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

LDFLAGS := -L${OUTPUT_HBROOTFS_DIR}/usr/lib/ -L${OUT_DIR} ${LDFLAGS}

INCS := -I${OUTPUT_HBROOTFS_DIR}/include/canhal/ ${INCS}

LIBS += -lhbcanhal

build: ${OBJECT}

$(OBJECT): $(OBJS)
	$(Q)mkdir -p $(abspath $(dir $@))
	$(Q)echo CC $@
	$(CC) $(CFLAGS) $(INCS) $^ $(LDFLAGS) $(LIBS) -o $@

${OUT_DIR}/%.o: %.c
	$(Q)mkdir -p $(abspath $(dir $@))
	$(Q)echo CC $@
	$(CC) $(INCS) -c $< -o $@

${OUT_DIR}/%.o : %.cpp
	$(Q)mkdir -p $(abspath $(dir $@))
	$(Q)echo CXX $@
	$(Q)$(CXX) $(INCS) $(CXXFLAGS) -c $< $(LDFLAGS) $(LIBS) -o $@

clean :
	rm -rf *.o $(OBJECT)

install:
	$(Q)install -d ${TEST_INSTALL_DIR}/testcase/S21_Runtime/S21E08/S21E08C01_Virtual_CAN/bin/
	install -m 0755 $(OBJECT) ${TEST_INSTALL_DIR}/testcase/S21_Runtime/S21E08/S21E08C01_Virtual_CAN/bin/

	$(Q)install -d ${TEST_INSTALL_DIR}/testcase/S21_Runtime/S21E08/S21E08C01_Virtual_CAN/testsuit/
	install -m 0755 ${SCRIPTS} ${TEST_INSTALL_DIR}/testcase/S21_Runtime/S21E08/S21E08C01_Virtual_CAN/testsuit/

	$(Q)install -d ${TEST_INSTALL_DIR}/testcase/S21_Runtime/S21E08/S21E08C01_Virtual_CAN/testsuit/chassis_test/config
	install -m 0755 ./scripts/chassis_test/config/*.json ${TEST_INSTALL_DIR}/testcase/S21_Runtime/S21E08/S21E08C01_Virtual_CAN/testsuit/chassis_test/config

	$(Q)install -d ${TEST_INSTALL_DIR}/testcase/S21_Runtime/S21E08/S21E08C01_Virtual_CAN/testsuit/pnc_test/config
	install -m 0755 ./scripts/pnc_test/config/*.json ${TEST_INSTALL_DIR}/testcase/S21_Runtime/S21E08/S21E08C01_Virtual_CAN/testsuit/pnc_test/config

	$(Q)install -d ${TEST_INSTALL_DIR}/testcase/S21_Runtime/S21E08/S21E08C01_Virtual_CAN/testsuit/radar_test/config
	install -m 0755 ./scripts/radar_test/config/*.json ${TEST_INSTALL_DIR}/testcase/S21_Runtime/S21E08/S21E08C01_Virtual_CAN/testsuit/radar_test/config
