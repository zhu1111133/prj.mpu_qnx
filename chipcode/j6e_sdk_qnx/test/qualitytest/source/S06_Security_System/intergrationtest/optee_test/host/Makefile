#OUT_DIR = ${MODULE_OUT_DIR}/test
OUT_DIR = ${MODULE_OUT_DIR}
USE_PTHREAD      = yes

LDFLAGS += -L${MODULE_OUT_DIR}/../hsm_engine_test/test/lib

INCS += -I./inc
INCS += -I../../hsm_engine_test/openssl_engine_test_lib

LIBS  += -lgtest -lgtest_main
LIBS  += -lengine_test -lhsm_engine -lhsm_crypto -lsecure_storage -lteec -lcrypto -lalog
CFLAGS += -g

ifeq ($(USE_PTHREAD), yes)
    LIBS  += -lpthread
endif

ifneq ($(QEMU),)
	CFLAGS += -DQEMU_ENV=10
endif

BIN_NAME = crypto_ta_test
BIN_TEST1 = ${OUT_DIR}/${BIN_NAME}
OBJECT = ${BIN_TEST1}

SRCS = $(wildcard src/*.cpp)
SRCS += $(wildcard src/*.c)
OBJS = $(addprefix ${OUT_DIR}/, $(patsubst %.c, %.o, $(patsubst %.cpp, %.o, ${SRCS})))

.PHONY: all clean install
all:  build install

build: ${OBJECT}

$(OBJECT): $(OBJS)
	$(Q)mkdir -p $(abspath $(dir $@))
	$(Q)echo CC $@
	$(Q)$(CXX) $(CFLAGS) $(INCS) $^ $(LDFLAGS) $(LIBS) -o $@

${OUT_DIR}/%.o: %.c
	$(Q)mkdir -p $(abspath $(dir $@))
	$(Q)echo CC $@
	$(CC) $(INCS) $(CXXFLAGS) -c $< $(LDFLAGS) $(LIBS) -o $@

${OUT_DIR}/%.o : %.cpp
	$(Q)mkdir -p $(abspath $(dir $@))
	$(Q)echo CXX $@
	$(CXX) $(INCS) $(CXXFLAGS) -c $< $(LDFLAGS) $(LIBS) -o $@

clean:
	rm -f $(OBJS) $(OBJECT)

install:
	$(Q)install -d ${TEST_INSTALL_DIR}/testcase/S06_Security_System/bin/
	install -m 0755 $(OBJECT) ${TEST_INSTALL_DIR}/testcase/S06_Security_System/bin/