OUT_DIR = ${MODULE_OUT_DIR}/src

.PHONY: build install clean

BIN_NAME = test_acore_crypto
SRCS = $(wildcard ./*.cpp)
SRCS += $(wildcard ../../common/src/*.cpp)
SRCS += $(wildcard ../../../../../common/src/*.cpp)
OBJS = $(addprefix ${OUT_DIR}/, $(patsubst %.cpp, %.o, ${SRCS}))
BIN_TEST = ${OUT_DIR}/${BIN_NAME}
OBJECT = ${BIN_TEST}

USER_API_VERSION_MAJOR := 1
USER_API_VERSION_MINOR := 0
USER_API_VERSION_PATCH := 0

DEFINES += -DUSER_API_VERSION_MAJOR=${USER_API_VERSION_MAJOR}
DEFINES += -DUSER_API_VERSION_MINOR=${USER_API_VERSION_MINOR}
DEFINES += -DUSER_API_VERSION_PATCH=${USER_API_VERSION_PATCH}

CFLAGS += -Wall -g 
CFLAGS  += $(DEFINES)
CFLAGS += -Wno-int-to-pointer-cast -Wno-pointer-to-int-cast -Wno-sizeof-pointer-memaccess -Wno-error

CXXFLAGS  += $(DEFINES)
CXXFLAGS += -Wall -g -Wno-error
LDFLAGS := -L${OUTPUT_HBROOTFS_DIR}/usr/lib -L${OUTPUT_HBROOTFS_DIR}/usr/lib/aarch64-linux-gnu ${LDFLAGS}

INCS := -I${OUTPUT_HBROOTFS_DIR}/include ${INCS}
INCS += -I${OUTPUT_TARGET_DIR}/deploy/rootfs-dev/usr/include
INCS += -I${SRC_HBRE_DIR}/secure_storage/include/
INCS += -I${SRC_HBRE_DIR}/secure_storage/include/optee/
INCS += -I../../../../../common/include
INCS += -I../../common/inc

LIBS += -lpthread -ldl -lgtest -lgtest_main
LIBS +=  -lhsm_engine -lhsm_crypto -lsecure_storage -lteec -lcrypto -lkcapi -lalog -lhb_crypto -lhbmem

ifeq ($(HR_TARGET_PROJECT), j6e)
    CFLAGS += -DJ6E_SOC
endif

ifeq ($(HR_TARGET_PROJECT), j6p)
    CFLAGS += -DJ6P_SOC
endif

build: ${OBJECT}

$(OBJECT): $(OBJS)
	$(Q)mkdir -p $(abspath $(dir $@))
	$(Q)echo CC $@
	$(Q)$(CXX) $(CFLAGS) $(INCS) $^ $(LDFLAGS) $(LIBS) -o $@
	rm -rf ${OUT_DIR}/*.o

${OUT_DIR}/%.o: %.c
		$(Q)mkdir -p $(abspath $(dir $@))
		$(Q)echo CC $@
		$(Q)$(CC) $(INCS) -c $< -o $@

${OUT_DIR}/%.o : %.cpp
		$(Q)mkdir -p $(abspath $(dir $@))
		$(Q)echo CXX $@
		$(CXX) $(INCS) $(CXXFLAGS) -c $< $(LDFLAGS) $(LIBS) -o $@


clean :
		rm -rf *.o $(OBJECT)

install:
		$(Q)install -d ${TEST_INSTALL_DIR}/testcase/S06_Security_System/S06E02_Crypto/bin/
		install -m 0755 $(OBJECT) ${TEST_INSTALL_DIR}/testcase/S06_Security_System/S06E02_Crypto/bin/

