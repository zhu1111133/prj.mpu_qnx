OUT_DIR = ${MODULE_OUT_DIR}/test_pcie_os

.PHONY: build install clean

BIN_NAME = test_pcie_hal_os 
COMMON_DIR = ../../../../../common/

SRCS = $(wildcard ./*.cpp)
SRCS += $(wildcard ./*.c)

OBJS=$(addprefix ${OUT_DIR}/,$(patsubst %.c,%.o,$(patsubst %.cpp,%.o,$(SRCS))))
# OBJS=$(addprefix ${OUT_DIR}/,$(patsubst %.c,%.o,$(patsubst %.cpp,%.o,$(SOURCES))))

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
LDFLAGS := -L${OUTPUT_HBROOTFS_DIR}/usr/lib -L${OUTPUT_HBROOTFS_DIR}/usr/lib/aarch64-linux-gnu ${LDFLAGS}

INCS += -I${OUTPUT_HBROOTFS_DIR}/include
INCS += -I${COMMON_DIR}/include
INCS += -I../include

LIBS += -lpthread -ldl -lgtest -lgtest_main -lalog -lcjson
LIBS += -lhbpciehl -lhbpcie -lhbmem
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

${OUT_DIR}/%.o : %.cpp
	$(Q)mkdir -p $(abspath $(dir $@))
	$(Q)echo CXX $@
	$(CXX) $(INCS) $(CXXFLAGS) -c $< $(LDFLAGS) $(LIBS) -o $@


clean :
	rm -rf *.o $(OBJECT)

install:
	$(Q)install -d ${TEST_INSTALL_DIR}/testcase/S13_HSIS/S13E01_PCIe/bin/
	install -m 0755 $(OBJECT) ${TEST_INSTALL_DIR}/testcase/S13_HSIS/S13E01_PCIe/bin/