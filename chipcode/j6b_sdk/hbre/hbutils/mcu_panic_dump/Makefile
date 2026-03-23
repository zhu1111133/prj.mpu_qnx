MODULE_OUT_DIR_MCU_PANIC_DUMP = ${MODULE_OUT_DIR}/mcu_panic_dump
$(shell mkdir -p ${MODULE_OUT_DIR_MCU_PANIC_DUMP})

SRCS_C = $(wildcard *.c)
OBJS = $(addprefix ${MODULE_OUT_DIR_MCU_PANIC_DUMP}/, $(patsubst %.c, %.o, ${SRCS_C}))
OBJECT = $(addprefix ${MODULE_OUT_DIR_MCU_PANIC_DUMP}/, $(patsubst %.c, %, ${SRCS_C}))

INCS := -I./
LIBS += -lpthread
CFLAGS += ${CFLAGS_EXEC}

.PHONY: all clean install
all: $(OBJECT) install

${MODULE_OUT_DIR_MCU_PANIC_DUMP}/%:${MODULE_OUT_DIR_MCU_PANIC_DUMP}/%.o
	@echo CC $@
	$(Q)$(CC) $(CFLAGS) $< $(INCS) $(LDFLAGS) $(LIBS) -o $@

${MODULE_OUT_DIR_MCU_PANIC_DUMP}/%.o:%.c
	$(Q)$(CC) $(CFLAGS) -c $< $(INCS) $(LDFLAGS) $(LIBS) -o $@

install: $(OBJECT)
ifeq ($(HB_PKG_HBUTILS_RUNTIME_DEB), y)
	$(Q)install -d ${MODULE_RUNTIME_DIR}/usr/hobot/bin/
	install $(OBJECT) ${MODULE_RUNTIME_DIR}/usr/hobot/bin/
endif

clean:
	rm -rf ${MODULE_OUT_DIR_MCU_PANIC_DUMP}/*
