ifndef QCONFIG
QCONFIG=qconfig.mk
endif
include $(QCONFIG)
EXTRA_SRCVPATH += $(PROJECT_ROOT)/../..
EXTRA_SRCVPATH += $(PROJECT_ROOT)/../../libHDiffPatch/HPatch/
INSTALL_ROOT_nto = $(PROJECT_ROOT)/../../../../install
USE_INSTALL_ROOT=1
DEF_FLAGS := -Os -D_CompressPlugin_zlib -D_LARGEFILE_SOURCE -D_FILE_OFFSET_BITS=64
SRCS := ./hpatch.c ../../file_for_patch.c ../../file_for_patch.c ../libHDiffPatch/HPatch/patch.c
NAME=hpatchz
include $(MKFILES_ROOT)/qtargets.mk

