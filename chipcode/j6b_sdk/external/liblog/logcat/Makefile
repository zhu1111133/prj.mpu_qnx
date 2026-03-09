SUB_MODULE_OUT_DIR = ${MODULE_OUT_DIR}/logcat
$(shell mkdir -p ${SUB_MODULE_OUT_DIR})

SRCS_C = $(wildcard *.c)
SRCS_CPP = $(wildcard *.cpp)
OBJS = $(addprefix ${SUB_MODULE_OUT_DIR}/, $(patsubst %.c, %.o, ${SRCS_C}) $(patsubst %.cpp, %.o, ${SRCS_CPP}))
BIN_OBJECT = ${SUB_MODULE_OUT_DIR}/logcat


.PHONY: all clean install
all: install

$(BIN_OBJECT):$(OBJS)
	@echo CXX $@
	@$(CXX) $(CXXFLAGS) $^ -o $@ ${CXXLDFLAGS}

${SUB_MODULE_OUT_DIR}/%.o:%.c
	@echo CC $@
	$(Q)$(CC) $(CFLAGS) $(INCS) -c $< -o $@

${SUB_MODULE_OUT_DIR}/%.o:%.cpp
	@echo CXX $@
	$(Q)$(CXX) $(CXXFLAGS) $(INCS) -c $< -o $@

clean:
	rm -rf $(OBJS) $(BIN_OBJECT)

install: $(BIN_OBJECT)
ifeq ($(HB_PKG_LIBLOG_RUNTIME_DEB), y)
	$(Q)install -d ${MODULE_RUNTIME_DIR}/usr/hobot/bin/
	install $(BIN_OBJECT) ${MODULE_RUNTIME_DIR}/usr/hobot/bin/
endif
