OUT_DIR = ${MODULE_OUT_DIR}/imu_test

.PHONY: build install clean

BIN_NAME = spi_imu_test
SH_FILE = ./imu_test.sh
#SRCS = $(wildcard ./*.c)
SRCS = $(wildcard ./spi_imu_test.c)
OBJS = $(addprefix ${OUT_DIR}/, $(patsubst %.c, %.o, ${SRCS}))

BIN_TEST1 = ${OUT_DIR}/${BIN_NAME}
OBJECT = ${BIN_TEST1}

build: ${OBJECT}

Q:=

$(OBJECT): $(OBJS)
	$(Q)mkdir -p $(abspath $(dir $@))
	$(Q)echo CC $@
	$(Q)${CC} ${CFLAGS} ${INCS} $^ ${LDFLAGS} $(LIBS) -o $@

${OUT_DIR}/%.o: %.c
	$(Q)mkdir -p $(abspath $(dir $@))
	$(Q)echo CC $@
	$(Q)${CC} $(INCS) -c $< -o $@

clean :
	rm -rf *.o $(OBJECT)

install:
	$(Q)install -d ${TEST_INSTALL_DIR}/testcase/S16_Peripheral/S16E03_SPI/bin/
	install -m 0755 $(OBJECT) ${TEST_INSTALL_DIR}/testcase/S16_Peripheral/S16E03_SPI/bin/
	$(Q)install -d ${TEST_INSTALL_DIR}/testcase/S16_Peripheral/S16E03_SPI/testsuite/
	install -m 0755 ${SH_FILE} ${TEST_INSTALL_DIR}/testcase/S16_Peripheral/S16E03_SPI/testsuite/

