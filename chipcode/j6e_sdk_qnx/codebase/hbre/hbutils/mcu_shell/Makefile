MODULE_OUT_DIR_MCU_SHELL = ${MODULE_OUT_DIR}/mcu_shell
$(shell mkdir -p ${MODULE_OUT_DIR_MCU_SHELL})

SRCS_C = $(wildcard *.c)
OBJS = $(addprefix ${MODULE_OUT_DIR_MCU_SHELL}/, $(patsubst %.c, %.o, ${SRCS_C}))
OBJECT = $(addprefix ${MODULE_OUT_DIR_MCU_SHELL}/, $(patsubst %.c, %, ${SRCS_C}))

INCS := -I./ $(INCS)
CFLAGS += ${CFLAGS_EXEC}

.PHONY: all clean
all: $(OBJECT)

${MODULE_OUT_DIR_MCU_SHELL}/%:${MODULE_OUT_DIR_MCU_SHELL}/%.o
	@echo CC $@
	$(Q)$(CC) $(CFLAGS) $< $(INCS) $(LDFLAGS) $(LIBS) -o $@

${MODULE_OUT_DIR_MCU_SHELL}/%.o:%.c
	$(Q)$(CC) $(CFLAGS) -c $< $(INCS) $(LDFLAGS) $(LIBS) -o $@

clean:
	rm -rf ${MODULE_OUT_DIR_MCU_SHELL}/*
