ROOT_DIR := $(notdir $(CURDIR))
ifndef QCONFIG
QCONFIG=qconfig.mk
endif
include $(QCONFIG)

HOST_MKIFS := mkifs

SUFFIXES := .build .ifs .bin

.PHONY: all clean j6 install force_rebuild_buildfile

all: clean recovery j6


j6: ifs-hobot-j6b.bin

recovery: ifs-hobot-j6b-r.bin


# Set RELEASE_ONLY: empty string in release (lines active), '#' in debug/develop (lines commented out)
# Prefer HR_TARGET_MODE/TARGET_MODE from SDK build env, but also accept wrapper-exported
# RB_BUILD_TYPE/BUILD_TYPE for external build orchestration scripts.
ifneq (,$(filter release,$(HR_TARGET_MODE) $(TARGET_MODE) $(RB_BUILD_TYPE) $(BUILD_TYPE)))
RELEASE_ONLY :=
else
RELEASE_ONLY := \#
endif

force_rebuild_buildfile:

hobot_j6b.build: hobot_j6b.build.in force_rebuild_buildfile
	sed 's|@RELEASE_ONLY@|$(RELEASE_ONLY)|g' $< > $@

ifs-hobot-j6b.bin: hobot_j6b.build
	$(HOST_MKIFS) -vvvv $(MKIFSFLAGS) $^ $@

ifs-hobot-j6b-r.bin: hobot_j6b_r.build
	$(HOST_MKIFS) -vvvv $(MKIFSFLAGS) $^ $@

clean:
	$(RM_HOST) *.bin *.sym ssh_host_*_key*

install:
	@echo
