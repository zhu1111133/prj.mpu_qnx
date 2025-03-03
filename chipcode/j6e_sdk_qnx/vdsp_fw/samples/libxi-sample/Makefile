
SRC_PATH=$(shell pwd)

INCS += -I$(TOP_PATH)/include
INCS += -I$(TOP_PATH)/bsp_project
INCS += -I$(TOP_PATH)/bsp_project/hardware
LDFLAGS += -Wl,--whole-archive -l$(MNAME) -Wl,--no-whole-archive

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

TARGET_TYPE=bin
BNAME_SUFFIX=_libxi

include $(TOP_PATH)/scripts/Makefile.common
