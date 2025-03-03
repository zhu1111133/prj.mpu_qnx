.PHONY: build clean install

SUB_MODULE_OUT_DIR = ${MODULE_OUT_DIR}/src_a9
$(shell mkdir -p ${SUB_MODULE_OUT_DIR})

SRCS = $(wildcard *.c)
OBJS = $(addprefix ${SUB_MODULE_OUT_DIR}/, $(patsubst %.c, %.o, ${SRCS}))
# SRCS_CPP = $(wildcard *.cpp)
# OBJS_CPP = $(addprefix ${SUB_MODULE_OUT_DIR}/, $(patsubst %.cpp, %.o, ${SRCS_CPP}))
BIN_OBJECT = ${SUB_MODULE_OUT_DIR}/gnss_fw_update_a9_all

LDFLAGS := ${LDFLAGS}
INCS := -I../ -I./ $(INCS)
CFLAGS += -Wall
CXXFLAGS += -Wall
CXXFLAGS += -std=c++14 -fpermissive

build: $(BIN_OBJECT)

$(BIN_OBJECT): $(OBJS)
	$(Q)mkdir -p $(abspath $(dir $@))
	$(Q)echo CC $@
	$(Q)$(CC) $(CFLAGS) $(INCS) $^ $(LDFLAGS) $(LIBS) -o $@

${SUB_MODULE_OUT_DIR}/%.o:%.c
	$(Q)mkdir -p $(abspath $(dir $@))
	$(Q)echo CC $@
	${CC} $(CFLAGS) $(INCS) -c $< -o $@

# $(BIN_OBJECT):$(OBJS)
#       @echo CXX $@
#       @$(CXX) $(CXXFLAGS) $(LDFLAGS) $(INCS) $^ $(LIBS) -o $@

# ${SUB_MODULE_OUT_DIR}/%.o:%.cpp
#       @echo CXX $@
#       $(Q)$(CXX) $(CXXFLAGS) $(INCS) -c $< -o $@

clean:
	rm -rf $(OBJS) $(BIN_OBJECT) ${SUB_MODULE_OUT_DIR}

install: $(BIN_OBJECT)
	$(Q)install -d ${TEST_INSTALL_DIR}/sample/S83_Sample/S83E04_Module/gnss_sample/bin/
	$(Q)install -d ${TEST_INSTALL_DIR}/sample/S83_Sample/S83E04_Module/gnss_sample/gnss_fw/
	$(Q)install -m 0755 $(BIN_OBJECT) ${TEST_INSTALL_DIR}/sample/S83_Sample/S83E04_Module/gnss_sample/bin/
	$(Q)install ../firmware/UBX_A9_SME_010602FINAL00_L1L5_SBME1*.bin ${TEST_INSTALL_DIR}/sample/S83_Sample/S83E04_Module/gnss_sample/gnss_fw/
	$(Q)install ../firmware/UBX_A9_SME_010602FINAL00_L1L5_SBME2*.bin ${TEST_INSTALL_DIR}/sample/S83_Sample/S83E04_Module/gnss_sample/gnss_fw/