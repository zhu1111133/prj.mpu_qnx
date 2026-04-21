ifdef KERNEL_VER
MODULE_OUT_DIR_HRUT_IPFULL = ${MODULE_OUT_DIR}/hrut_ipfull
LDFLAGS := -L${MODULE_OUT_DIR_HRUT_IPFULL}/../veeprom ${LDFLAGS}
$(shell mkdir -p ${MODULE_OUT_DIR_HRUT_IPFULL})

SRCS_C = $(wildcard *.c)
OBJS = $(addprefix ${MODULE_OUT_DIR_HRUT_IPFULL}/, $(patsubst %.c, %.o, ${SRCS_C}))
OBJECT = $(addprefix ${MODULE_OUT_DIR_HRUT_IPFULL}/, $(patsubst %.c, %, ${SRCS_C}))

INCS := -I./ -I./../veeprom/include
LIBS += -lpthread -lveeprom
CFLAGS += ${CFLAGS_EXEC}

.PHONY: all clean install
all: $(OBJECT) install

${MODULE_OUT_DIR_HRUT_IPFULL}/%:${MODULE_OUT_DIR_HRUT_IPFULL}/%.o
	@echo CC $@
	$(Q)$(CC) $(CFLAGS) $< $(INCS) $(LDFLAGS) $(LIBS) -o $@

${MODULE_OUT_DIR_HRUT_IPFULL}/%.o:%.c
	$(Q)$(CC) $(CFLAGS) -c $< $(INCS) $(LDFLAGS) $(LIBS) -o $@

install: $(OBJECT)
ifeq ($(HB_PKG_HBUTILS_RUNTIME_DEB), y)
	$(Q)install -d ${MODULE_RUNTIME_DIR}/usr/hobot/bin/
	install $(OBJECT) ${MODULE_RUNTIME_DIR}/usr/hobot/bin/
endif

clean:
	rm -rf ${MODULE_OUT_DIR_HRUT_IPFULL}/*
else
include Makefile.qnx
endif
