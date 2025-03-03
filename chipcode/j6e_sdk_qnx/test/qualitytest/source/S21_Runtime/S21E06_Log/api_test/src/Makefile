MODULE_OUT_DIR_LOG = ${MODULE_OUT_DIR}/src
$(shell mkdir -p ${MODULE_OUT_DIR_LOG})

SRCS_C = $(wildcard *.c)
OBJS = $(addprefix ${MODULE_OUT_DIR_LOG}/, $(patsubst %.c, %.o, ${SRCS_C}))
OBJECT = $(addprefix ${MODULE_OUT_DIR_LOG}/, $(patsubst %.c, %, ${SRCS_C}))

INCS := -I./ $(INCS)
LIBS += -lalog -lpthread

.PHONY: all clean install
all: $(OBJECT) install

${MODULE_OUT_DIR_LOG}/%:${MODULE_OUT_DIR_LOG}/%.o
	@echo CC $@
	$(Q)$(CC) $(CFLAGS) $< $(INCS) $(LDFLAGS) $(LIBS) -o $@

${MODULE_OUT_DIR_LOG}/%.o:%.c
	$(Q)$(CC) $(CFLAGS) -c $< $(INCS) $(LDFLAGS) $(LIBS) -o $@

install: $(OBJECT)
	$(Q)install -d ${TEST_INSTALL_DIR}/testcase/S21_Runtime/S21E06_Log/bin/
	install -m 0755 $(OBJECT) ${TEST_INSTALL_DIR}/testcase/S21_Runtime/S21E06_Log/bin/

clean:
	rm -rf ${MODULE_OUT_DIR_LOG}/*
