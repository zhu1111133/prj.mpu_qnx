
SRC_PATH=$(shell pwd)

INCS += -I$(TOP_PATH)/include
INCS += -I$(TOP_PATH)/bsp_project
INCS += -I$(TOP_PATH)/bsp_project/hardware
INCS += -I$(TOP_PATH)/bsp_project/stllib
INCS += -I$(TOP_PATH)/bsp_project/rpmsg/include
INCS += -I$(TOP_PATH)/bsp_project/driver/watchdog
INCS += -I$(TOP_PATH)/bsp_project/driver/uart
INCS += -I$(TOP_PATH)/bsp_project/driver/timesync
LDFLAGS += -Wl,--whole-archive -l$(BNAME) -Wl,--no-whole-archive

ifeq ("$(VDSP_TARGET_TEST_CASE)","yes")
DIRS += $(shell find $(TOP_PATH)/test -type d)
INCS += -I$(TOP_PATH)/test
INCS += -I$(TOP_PATH)/test/inc
INCS += -I$(TOP_PATH)/test/autotest/flip_ivp_test
INCS += -I$(TOP_PATH)/external
INCS += -I$(TOP_PATH)/external/libxi/include
INCS += -I$(TOP_PATH)/external/libxi_ref/include
INCS += -I$(TOP_PATH)/external/xcvFrameLib/inc
INCS += -I$(TOP_PATH)/external/xcvFrameLibRef/inc
INCS += -I$(TOP_PATH)/external/TileManager/inc
INCS += -I$(TOP_PATH)/external/TileManager_FIK/inc
CFLAGS += -DXI_XV_TILE_COMPATIBILITY
LDFLAGS += -L$(TOP_PATH)/external/libxi_ref/lib
LDFLAGS += -L$(TOP_PATH)/external/xcvFrameLibRef/lib
LDFLAGS += -lxcv_frame_ref
LDFLAGS += -lxi_ref
endif

TARGET_TYPE=bin

include $(TOP_PATH)/scripts/Makefile.common

