ROOT_DIR := $(notdir $(CURDIR))
ifndef QCONFIG
QCONFIG=qconfig.mk
endif
include $(QCONFIG)

HOST_MKIFS := mkifs

SUFFIXES := .build .ifs .bin

.PHONY: all clean j6 install

all: clean j6


j6: ifs-hobot-j6b.bin


ifs-hobot-j6b.bin: hobot_j6b.build
	$(HOST_MKIFS) -vvvv -r../../../install $(MKIFSFLAGS) $^ $@

clean:
	$(RM_HOST) *.bin *.sym ssh_host_*_key*

install:
	@echo
