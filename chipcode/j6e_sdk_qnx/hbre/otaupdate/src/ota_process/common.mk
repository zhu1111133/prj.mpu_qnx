ifndef QCONFIG
QCONFIG=qconfig.mk
endif
include $(QCONFIG)
EXTRA_SRCVPATH += $(PROJECT_ROOT)/../inc
EXTRA_SRCVPATH += $(PROJECT_ROOT)/../../include
EXTRA_INCVPATH += $(PROJECT_ROOT)/../../../../external/liblog/include/
EXTRA_INCVPATH += $(PROJECT_ROOT)/../../../../external/minizip/
EXTRA_INCVPATH += $(PROJECT_ROOT)/../../../../external/cjson/
# EXTRA_LIBVPATH += $(PROJECT_ROOT)/../../lib
EXTRA_LIBVPATH += $(PROJECT_ROOT)/../../../../install/aarch64le/lib/
LIBS += ccjson update ota_common z minizip alog c hpatchz
CCFLAGS += -D_LARGEFILE64_SOURCE -DSIGN_PUBKEY_FILE="/usr/hobot/share/ota/public_key.pem"
include $(MKFILES_ROOT)/qtargets.mk

