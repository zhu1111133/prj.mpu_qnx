ifdef KERNEL_VER

MODULE_OUT_DIR_RPTS = ${MODULE_OUT_DIR}/hrut_remoteproc_timesync
$(shell mkdir -p ${MODULE_OUT_DIR_RPTS})

SRCS_C = $(wildcard *.c)
OBJS = $(addprefix ${MODULE_OUT_DIR_RPTS}/, $(patsubst %.c, %.o, ${SRCS_C}))
OBJECT = $(addprefix ${MODULE_OUT_DIR_RPTS}/, $(patsubst %.c, %, ${SRCS_C}))

INCS := -I./ $(INCS)
LIBS += -lalog -lpthread
CFLAGS += ${CFLAGS_EXEC}

.PHONY: all clean install
all: $(OBJECT) install

${MODULE_OUT_DIR_RPTS}/%:${MODULE_OUT_DIR_RPTS}/%.o
	@echo CC $@
	$(Q)$(CC) $(CFLAGS) $< $(INCS) $(LDFLAGS) $(LIBS) -o $@

${MODULE_OUT_DIR_RPTS}/%.o:%.c
	$(Q)$(CC) $(CFLAGS) -c $< $(INCS) $(LDFLAGS) $(LIBS) -o $@

install: $(OBJECT)
ifeq ($(HB_PKG_HBUTILS_RUNTIME_DEB), y)
	$(Q)install -d ${MODULE_RUNTIME_DIR}/usr/hobot/bin/
	install $(OBJECT) ${MODULE_RUNTIME_DIR}/usr/hobot/bin/
endif

clean:
	rm -rf ${MODULE_OUT_DIR_RPTS}/*

else

ifndef QRECURSE
QRECURSE=recurse.mk
ifdef QCONFIG
QRDIR=$(dir $(QCONFIG))
endif
endif
include $(QRDIR)$(QRECURSE)

endif
