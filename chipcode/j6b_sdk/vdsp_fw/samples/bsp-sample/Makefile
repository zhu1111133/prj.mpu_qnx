
include $(TOP_PATH)/scripts/Makefile.common

SRC_PATH=$(shell pwd)

INCS += -I$(TOP_PATH)/include
INCS += -I$(TOP_PATH)/bsp_project
INCS += -I$(TOP_PATH)/bsp_project/hardware
INCS += -I$(TOP_PATH)/bsp_project/stllib
INCS += -I$(TOP_PATH)/bsp_project/rpmsg/include
INCS += -I$(TOP_PATH)/bsp_project/driver/watchdog
INCS += -I$(TOP_PATH)/bsp_project/driver/uart
INCS += -I$(TOP_PATH)/bsp_project/driver/timesync

ifeq ("$(HR_TARGET_PROJECT)","j6b")
LDFLAGS += -l$(BNAME)
else
LDFLAGS += -Wl,--whole-archive -l$(BNAME) -Wl,--no-whole-archive
endif

ifeq ("$(VDSP_TARGET_TEST_CASE)","yes")
VDSP_TC_PATH ?= $(TOP_PATH)/test
REALPATH_TOP_PATH:=$(realpath $(TOP_PATH))
REALPATH_VDSP_TC_PATH:=$(realpath $(VDSP_TC_PATH))
VDSP_TC_PATH:=$(REALPATH_TOP_PATH)/$(shell realpath --relative-to=$(REALPATH_TOP_PATH) $(REALPATH_VDSP_TC_PATH))
DIRS += $(shell find $(VDSP_TC_PATH) -type d)

# dir filter
ifeq ("$(HR_TARGET_PROJECT)","j6b")
DIRS := $(filter-out %_Q8, $(DIRS))
else
DIRS := $(filter-out %_V130, $(DIRS))
endif

INCS += -I$(VDSP_TC_PATH)
INCS += -I$(VDSP_TC_PATH)/inc
INCS += -I$(VDSP_TC_PATH)/autotest/flip_ivp_test
INCS += -I$(TOP_PATH)/external
INCS += -I$(TOP_PATH)/external/libxi/include
INCS += -I$(TOP_PATH)/external/libxi_ref/include
INCS += -I$(TOP_PATH)/external/xcvFrameLib/inc
INCS += -I$(TOP_PATH)/external/xcvFrameLibRef/inc
INCS += -I$(TOP_PATH)/external/TileManager/inc
INCS += -I$(TOP_PATH)/external/TileManager_FIK/inc
CFLAGS += -DXI_XV_TILE_COMPATIBILITY
INCS += -I$(VDSP_TC_PATH)
INCS += -I$(VDSP_TC_PATH)/inc
INCS += -I$(VDSP_TC_PATH)/autotest/flip_ivp_test
INCS += -I$(EXTERNAL_PATH)
INCS += -I$(EXTERNAL_PATH)/libxi/include
INCS += -I$(EXTERNAL_PATH)/libxi_ref/include
INCS += -I$(EXTERNAL_PATH)/xcvFrameLib/inc
INCS += -I$(EXTERNAL_PATH)/xcvFrameLibRef/inc
INCS += -I$(EXTERNAL_PATH)/TileManager/inc
INCS += -I$(EXTERNAL_PATH)/TileManager_FIK/inc
LDFLAGS += -L$(EXTERNAL_PATH)/libxi_ref/lib
LDFLAGS += -L$(EXTERNAL_PATH)/xcvFrameLibRef/lib
LDFLAGS += -lxcv_frame_ref
LDFLAGS += -lxi_ref
endif

TARGET_TYPE=bin

include $(TOP_PATH)/scripts/Makefile.build
