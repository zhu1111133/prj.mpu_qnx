ROOT_DIR := $(notdir $(CURDIR))
ifndef QCONFIG
QCONFIG=qconfig.mk
endif
include $(QCONFIG)

# Check QNX environment
ifndef QNX_HOST
$(error QNX_HOST is not set. Please source envsetup.sh first)
endif

HOST_MKIFS := $(QNX_HOST)/usr/bin/mkifs

SUFFIXES := .build .ifs .bin

.PHONY: all clean j6 install

all: clean j6 recovery


j6: ifs-hobot-j6b.bin

recovery: ifs-hobot-j6b-r.bin


ifs-hobot-j6b.bin: hobot_j6b.build
	$(HOST_MKIFS) -vvvv -r../../../install $(MKIFSFLAGS) $^ $@

ifs-hobot-j6b-r.bin: hobot_j6b_r.build
	$(HOST_MKIFS) -vvvv -r../../../install $(MKIFSFLAGS) $^ $@

clean:
	$(RM_HOST) *.bin *.sym ssh_host_*_key*

install:
	@echo
