ROOT_DIR := $(notdir $(CURDIR))
ifndef QCONFIG
QCONFIG=qconfig.mk
endif
include $(QCONFIG)

HOST_MKIFS := mkifs

SUFFIXES := .build .ifs .bin

.PHONY: all clean j6 install

all: clean j6


j6: ifs-hobot-j6e.bin ifs-hobot-j6e-recovery.bin


ifs-hobot-j6e.bin: hobot_j6e.build
	$(HOST_MKIFS) -vvvv -r../../../install $(MKIFSFLAGS) $^ $@

ifs-hobot-j6e-recovery.bin: hobot_j6e_recovery.build
	$(HOST_MKIFS) -vvvv -r../../../install $(MKIFSFLAGS) $^ $@

clean:
	$(RM_HOST) *.bin *.sym ssh_host_*_key*

install:
	@echo
