ROOT_DIR := $(notdir $(CURDIR))
ifndef QCONFIG
QCONFIG=qconfig.mk
endif
include $(QCONFIG)

HOST_MKIFS := mkifs

SUFFIXES := .build .ifs .bin

PROCESSOR = aarch64
BUILD_TEMPLATE = $(CURDIR)/../../Templates_build_sdp800
BOARD=hobotj6x
INSTALL=../install

.PHONY: all clean

all:  ifs-$(BOARD).bin ifs-$(BOARD)-graphics.bin

ifs-$(BOARD).bin: $(BOARD).build
	$(HOST_MKIFS) -vvv -r $(INSTALL) $(MKIFSFLAGS) $^ $@

ifs-$(BOARD)-graphics.bin: $(BOARD)-graphics.build
	$(HOST_MKIFS) -vvv -r $(INSTALL) $(MKIFSFLAGS) $^ $@

clean:
	$(RM_HOST) *.bin *.sym

-include $(BUILD_TEMPLATE)/template.mk

