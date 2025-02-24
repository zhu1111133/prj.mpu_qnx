OUT_DIR = ${MODULE_OUT_DIR}/api_test

.PHONY: build install clean

BIN_NAME = diagnose_kernel_api_test

SRCS = $(wildcard ./*.c)
OBJS = $(addprefix ${OUT_DIR}/, $(patsubst %.c, %.o, ${SRCS}))

BIN_TEST1 = ${OUT_DIR}/${BIN_NAME}
OBJECT = ${BIN_TEST1}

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
LDFLAGS := -L${OUTPUT_HBROOTFS_DIR}/usr/lib -L${OUTPUT_HBROOTFS_DIR}/usr/lib/aarch64-linux-gnu ${LDFLAGS} -L${MODULE_OUT_DIR}/../../../../hbre/libfusa/diaglib/src

INCS += -I../../../../common/include
INCS := -I${OUTPUT_HBROOTFS_DIR}/include ${INCS}

LIBS := -lpthread -ldl -lgtest -lgtest_main
LIBS += -lalog
ifeq ($(HR_TARGET_PROJECT), j6e)
	CFLAGS += -DJ6E_SOC
endif

ifeq ($(HR_TARGET_PROJECT), j6p)
        CFLAGS += -DJ6P_SOC
endif

build: ${OBJECT}

Q:= 

$(OBJECT): $(OBJS)
	$(Q)mkdir -p $(abspath $(dir $@))
	$(Q)echo CC $@
	$(Q)$(CXX) $(CFLAGS) $(INCS) $^ $(LDFLAGS) $(LIBS) -o $@

${OUT_DIR}/%.o: %.c
	$(Q)mkdir -p $(abspath $(dir $@))
	$(Q)echo CC $@
	$(Q)$(CC) $(INCS) -c $< -o $@

${OUT_DIR}/%.o : %.c
	$(Q)mkdir -p $(abspath $(dir $@))
	$(Q)echo CXX $@
	$(CXX) $(INCS) $(CXXFLAGS) -c $< $(LDFLAGS) $(LIBS) -o $@


clean :
	rm -rf *.o $(OBJECT)

install:
	$(Q)install -d ${TEST_INSTALL_DIR}/testcase/S20_Diagnose/bin/
	install -m 0755 $(OBJECT) ${TEST_INSTALL_DIR}/testcase/S20_Diagnose/bin/

