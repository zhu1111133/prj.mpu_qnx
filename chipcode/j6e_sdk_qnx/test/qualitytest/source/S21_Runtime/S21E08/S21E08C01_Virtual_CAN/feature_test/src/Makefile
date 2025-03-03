OUT_DIR = ${MODULE_OUT_DIR}/src

.PHONY: build install clean

BIN_NAME = canhal_test

SRCS = $(wildcard *.c)
OBJS = $(addprefix ${OUT_DIR}/, $(patsubst %.c, %.o, ${SRCS}))

OBJECT = ${OUT_DIR}/${BIN_NAME}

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

INCS := -I${OUTPUT_HBROOTFS_DIR}/include/canhal/ -I${OUTPUT_HBROOTFS_DIR}/include/ ${INCS}

LIBS += -lhbcanhal -lpthread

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
	$(Q)install -d ${TEST_INSTALL_DIR}/testcase/S21_Runtime/S21E08/S21E08C01_Virtual_CAN/chassis_test/bin
	$(Q)install -d ${TEST_INSTALL_DIR}/testcase/S21_Runtime/S21E08/S21E08C01_Virtual_CAN/radar_test/bin
	$(Q)install -d ${TEST_INSTALL_DIR}/testcase/S21_Runtime/S21E08/S21E08C01_Virtual_CAN/FCradar_test/bin
	$(Q)install -d ${TEST_INSTALL_DIR}/testcase/S21_Runtime/S21E08/S21E08C01_Virtual_CAN/RCradar_test/bin
	$(Q)install -d ${TEST_INSTALL_DIR}/testcase/S21_Runtime/S21E08/S21E08C01_Virtual_CAN/BDCAN1_test/bin
	$(Q)install -d ${TEST_INSTALL_DIR}/testcase/S21_Runtime/S21E08/S21E08C01_Virtual_CAN/BDCAN2_test/bin
	$(Q)install -d ${TEST_INSTALL_DIR}/testcase/S21_Runtime/S21E08/S21E08C01_Virtual_CAN/CHCAN1_test/bin
	$(Q)install -d ${TEST_INSTALL_DIR}/testcase/S21_Runtime/S21E08/S21E08C01_Virtual_CAN/CHCAN2_test/bin
	$(Q)install -d ${TEST_INSTALL_DIR}/testcase/S21_Runtime/S21E08/S21E08C01_Virtual_CAN/ECAN_test/bin
	$(Q)install -d ${TEST_INSTALL_DIR}/testcase/S21_Runtime/S21E08/S21E08C01_Virtual_CAN/ICAN_test/bin
	$(Q)install -d ${TEST_INSTALL_DIR}/testcase/S21_Runtime/S21E08/S21E08C01_Virtual_CAN/RDCAN1_test/bin
	$(Q)install -d ${TEST_INSTALL_DIR}/testcase/S21_Runtime/S21E08/S21E08C01_Virtual_CAN/RDCAN2_test/bin
	$(Q)install -d ${TEST_INSTALL_DIR}/testcase/S21_Runtime/S21E08/S21E08C01_Virtual_CAN/chassis_test/bin/config
	$(Q)install -d ${TEST_INSTALL_DIR}/testcase/S21_Runtime/S21E08/S21E08C01_Virtual_CAN/radar_test/bin/config
	$(Q)install -d ${TEST_INSTALL_DIR}/testcase/S21_Runtime/S21E08/S21E08C01_Virtual_CAN/FCradar_test/bin/config
	$(Q)install -d ${TEST_INSTALL_DIR}/testcase/S21_Runtime/S21E08/S21E08C01_Virtual_CAN/RCradar_test/bin/config
	$(Q)install -d ${TEST_INSTALL_DIR}/testcase/S21_Runtime/S21E08/S21E08C01_Virtual_CAN/BDCAN1_test/bin/config
	$(Q)install -d ${TEST_INSTALL_DIR}/testcase/S21_Runtime/S21E08/S21E08C01_Virtual_CAN/BDCAN2_test/bin/config
	$(Q)install -d ${TEST_INSTALL_DIR}/testcase/S21_Runtime/S21E08/S21E08C01_Virtual_CAN/CHCAN1_test/bin/config
	$(Q)install -d ${TEST_INSTALL_DIR}/testcase/S21_Runtime/S21E08/S21E08C01_Virtual_CAN/CHCAN2_test/bin/config
	$(Q)install -d ${TEST_INSTALL_DIR}/testcase/S21_Runtime/S21E08/S21E08C01_Virtual_CAN/ECAN_test/bin/config
	$(Q)install -d ${TEST_INSTALL_DIR}/testcase/S21_Runtime/S21E08/S21E08C01_Virtual_CAN/ICAN_test/bin/config
	$(Q)install -d ${TEST_INSTALL_DIR}/testcase/S21_Runtime/S21E08/S21E08C01_Virtual_CAN/RDCAN1_test/bin/config
	$(Q)install -d ${TEST_INSTALL_DIR}/testcase/S21_Runtime/S21E08/S21E08C01_Virtual_CAN/RDCAN2_test/bin/config

	install -m 0755 $(OBJECT) ${TEST_INSTALL_DIR}/testcase/S21_Runtime/S21E08/S21E08C01_Virtual_CAN/chassis_test/bin
	install -m 0755 $(OBJECT) ${TEST_INSTALL_DIR}/testcase/S21_Runtime/S21E08/S21E08C01_Virtual_CAN/radar_test/bin
	install -m 0755 $(OBJECT) ${TEST_INSTALL_DIR}/testcase/S21_Runtime/S21E08/S21E08C01_Virtual_CAN/FCradar_test/bin
	install -m 0755 $(OBJECT) ${TEST_INSTALL_DIR}/testcase/S21_Runtime/S21E08/S21E08C01_Virtual_CAN/RCradar_test/bin
	install -m 0755 $(OBJECT) ${TEST_INSTALL_DIR}/testcase/S21_Runtime/S21E08/S21E08C01_Virtual_CAN/BDCAN1_test/bin
	install -m 0755 $(OBJECT) ${TEST_INSTALL_DIR}/testcase/S21_Runtime/S21E08/S21E08C01_Virtual_CAN/BDCAN2_test/bin
	install -m 0755 $(OBJECT) ${TEST_INSTALL_DIR}/testcase/S21_Runtime/S21E08/S21E08C01_Virtual_CAN/CHCAN1_test/bin
	install -m 0755 $(OBJECT) ${TEST_INSTALL_DIR}/testcase/S21_Runtime/S21E08/S21E08C01_Virtual_CAN/CHCAN2_test/bin
	install -m 0755 $(OBJECT) ${TEST_INSTALL_DIR}/testcase/S21_Runtime/S21E08/S21E08C01_Virtual_CAN/ECAN_test/bin
	install -m 0755 $(OBJECT) ${TEST_INSTALL_DIR}/testcase/S21_Runtime/S21E08/S21E08C01_Virtual_CAN/ICAN_test/bin
	install -m 0755 $(OBJECT) ${TEST_INSTALL_DIR}/testcase/S21_Runtime/S21E08/S21E08C01_Virtual_CAN/RDCAN1_test/bin
	install -m 0755 $(OBJECT) ${TEST_INSTALL_DIR}/testcase/S21_Runtime/S21E08/S21E08C01_Virtual_CAN/RDCAN2_test/bin

	install -m 0755 ./etc/chassis_test/config/*.json ${TEST_INSTALL_DIR}/testcase/S21_Runtime/S21E08/S21E08C01_Virtual_CAN/chassis_test/bin/config
	install -m 0755 ./etc/radar_test/config/*.json ${TEST_INSTALL_DIR}/testcase/S21_Runtime/S21E08/S21E08C01_Virtual_CAN/radar_test/bin/config
	install -m 0755 ./etc/FCradar_test/config/*.json ${TEST_INSTALL_DIR}/testcase/S21_Runtime/S21E08/S21E08C01_Virtual_CAN/FCradar_test/bin/config
	install -m 0755 ./etc/RCradar_test/config/*.json ${TEST_INSTALL_DIR}/testcase/S21_Runtime/S21E08/S21E08C01_Virtual_CAN/RCradar_test/bin/config
	install -m 0755 ./etc/BDCAN1_test/config/*.json ${TEST_INSTALL_DIR}/testcase/S21_Runtime/S21E08/S21E08C01_Virtual_CAN/BDCAN1_test/bin/config
	install -m 0755 ./etc/BDCAN2_test/config/*.json ${TEST_INSTALL_DIR}/testcase/S21_Runtime/S21E08/S21E08C01_Virtual_CAN/BDCAN2_test/bin/config
	install -m 0755 ./etc/CHCAN1_test/config/*.json ${TEST_INSTALL_DIR}/testcase/S21_Runtime/S21E08/S21E08C01_Virtual_CAN/CHCAN1_test/bin/config
	install -m 0755 ./etc/CHCAN2_test/config/*.json ${TEST_INSTALL_DIR}/testcase/S21_Runtime/S21E08/S21E08C01_Virtual_CAN/CHCAN2_test/bin/config
	install -m 0755 ./etc/ECAN_test/config/*.json ${TEST_INSTALL_DIR}/testcase/S21_Runtime/S21E08/S21E08C01_Virtual_CAN/ECAN_test/bin/config
	install -m 0755 ./etc/ICAN_test/config/*.json ${TEST_INSTALL_DIR}/testcase/S21_Runtime/S21E08/S21E08C01_Virtual_CAN/ICAN_test/bin/config
	install -m 0755 ./etc/RDCAN1_test/config/*.json ${TEST_INSTALL_DIR}/testcase/S21_Runtime/S21E08/S21E08C01_Virtual_CAN/RDCAN1_test/bin/config
	install -m 0755 ./etc/RDCAN2_test/config/*.json ${TEST_INSTALL_DIR}/testcase/S21_Runtime/S21E08/S21E08C01_Virtual_CAN/RDCAN2_test/bin/config
