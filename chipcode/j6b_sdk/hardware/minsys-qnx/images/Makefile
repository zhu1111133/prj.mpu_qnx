ROOT_DIR := $(notdir $(CURDIR))
ifndef QCONFIG
QCONFIG=qconfig.mk
endif
include $(QCONFIG)

HOST_MKIFS := mkifs

SUFFIXES := .build .ifs .bin

.PHONY: all clean j6 install

all: clean recovery j6


j6: ifs-hobot-j6b.bin

recovery: ifs-hobot-j6b-r.bin


ifs-hobot-j6b.bin: hobot_j6b.build
	$(HOST_MKIFS) -vvvv $(MKIFSFLAGS) $^ $@

ifs-hobot-j6b-r.bin: hobot_j6b_r.build
	$(HOST_MKIFS) -vvvv $(MKIFSFLAGS) $^ $@

clean:
	$(RM_HOST) *.bin *.sym ssh_host_*_key*

install:
	@echo
