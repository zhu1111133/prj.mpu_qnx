
include $(TOP_PATH)/scripts/Makefile.common

SRC_PATH=$(shell pwd)

INCS += -I$(TOP_PATH)/include
INCS += -I$(TOP_PATH)/bsp_project
INCS += -I$(TOP_PATH)/bsp_project/hardware

ifeq ("$(HR_TARGET_PROJECT)","j6b")
LDFLAGS += -l$(MNAME)
else
LDFLAGS += -Wl,--whole-archive -l$(MNAME) -Wl,--no-whole-archive
endif

INCS += -I$(EXTERNAL_PATH)
INCS += -I$(EXTERNAL_PATH)/libxi/include
INCS += -I$(EXTERNAL_PATH)/libxi_ref/include
INCS += -I$(EXTERNAL_PATH)/xcvFrameLib/inc
INCS += -I$(EXTERNAL_PATH)/xcvFrameLibRef/inc
INCS += -I$(EXTERNAL_PATH)/TileManager/inc
INCS += -I$(EXTERNAL_PATH)/TileManager_FIK/inc
CFLAGS += -DXI_XV_TILE_COMPATIBILITY
LDFLAGS += -L$(EXTERNAL_PATH)/libxi_ref/lib
LDFLAGS += -L$(EXTERNAL_PATH)/xcvFrameLibRef/lib
LDFLAGS += -lxcv_frame_ref
LDFLAGS += -lxi_ref

TARGET_TYPE=bin
BNAME_SUFFIX=_libxi

DIRS += $(TOP_PATH)/test/autotest/benchmark/fpMatrixMultiply128x128_F32_$(VDSP_CORETYPE)

SRCS_C += $(TOP_PATH)/test/autotest/flip_stress_test.c
SRCS_C += $(TOP_PATH)/test/autotest/flip_ivp_test.c
SRCS_C += $(TOP_PATH)/test/autotest/flip_ivp_test/flip_ivp.c

include $(TOP_PATH)/scripts/Makefile.build
