.PHONY: build clean install

SUB_MODULE_OUT_DIR = ${MODULE_OUT_DIR}/test
$(shell mkdir -p ${SUB_MODULE_OUT_DIR})

SRCS = $(wildcard *.c)
OBJS = $(addprefix ${SUB_MODULE_OUT_DIR}/, $(patsubst %.c, %.o, ${SRCS}))
# SRCS_CPP = $(wildcard *.cpp)
# OBJS_CPP = $(addprefix ${SUB_MODULE_OUT_DIR}/, $(patsubst %.cpp, %.o, ${SRCS_CPP}))
BIN_OBJECT = ${SUB_MODULE_OUT_DIR}/gnss_test

LDFLAGS := ${LDFLAGS}
INCS := -I../ -I./ $(INCS) -I${OUTPUT_HBROOTFS_DIR}/../../../hbre/timesync/include/
LIBS += -lhbtimesynchal -lalog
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
ifeq ($(HB_PKG_GNSS_FW_TOOLS_RUNTIME_DEB), y)
	$(Q)install -d ${MODULE_RUNTIME_DIR}/test/bin/
	$(Q)install -d ${MODULE_RUNTIME_DIR}/test/gnss_fw/
	install $(BIN_OBJECT) ${MODULE_RUNTIME_DIR}/test/bin/
	cp ../firmware/*.bin ${MODULE_RUNTIME_DIR}/test/gnss_fw/
endif
ifeq ($(HB_PKG_GNSS_FW_TOOLS_DEV_DEB), y)
	$(Q)install -d ${MODULE_DEV_DIR}/test/bin/
	$(Q)install -d ${MODULE_DEV_DIR}/test/gnss_fw/
	install $(BIN_OBJECT) ${MODULE_DEV_DIR}/test/bin/
	cp ../firmware/*.bin ${MODULE_DEV_DIR}/test/gnss_fw/
endif