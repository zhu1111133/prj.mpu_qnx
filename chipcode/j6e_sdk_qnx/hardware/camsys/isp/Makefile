#
# Copyright (C) 2022 Horizon Robotics Co,.Ltd.
# Makefile for ISP driver.
# Notice: compile isp driver
# Modify: 2023.07.20.
#
	CONFIG_HOBOT_ISP_STL_J6=y
	INC_DIR := $(srctree)/../hobot-drivers/camsys
	OUT_DIR := ${OUTPUT_BUILD_DIR}/kernel
	ccflags-y +=  -I$(srctree)/../hobot-drivers/osal/linux/inc/
	ccflags-y +=  -I$(srctree)/../hobot-drivers/ion/
	ccflags-y +=  -I$(srctree)/../hobot-drivers/camsys/vpf/
	ccflags-y +=  -I$(srctree)/../hobot-drivers/smmu/
	ccflags-y +=  -I$(srctree)/../hobot-drivers/camsys/sensor/inc/
	ccflags-y +=  -I$(srctree)/../hobot-drivers/include/linux/

	ISP_DIR := $(srctree)/../hobot-drivers/camsys/isp

	SRC_DIR = $(shell find "$(ISP_DIR)/" -type d)
	ISP_SUB_SFS_STREAMER := $(shell find "$(ISP_DIR)/isp_base/frame_streamer/sfs_streamer" -type d)
	ISP_SUB_STL := $(shell find "$(ISP_DIR)/isp_stl" -type d)

	# remove useless dir
	SRC_DIR := $(subst $(ISP_SUB_V4L2),,$(SRC_DIR))
	SRC_DIR := $(subst $(ISP_SUB_V4L2_STREAMER),,$(SRC_DIR))
	SRC_DIR := $(subst $(ISP_SUB_SFS_STREAMER),,$(SRC_DIR))

	ifneq ($(CONFIG_HOBOT_ISP_STL_J6),y)
		SRC_DIR := $(subst $(ISP_SUB_STL),,$(SRC_DIR))
	else
	ccflags-y +=-D ISP_STL
	# ccflags-y +=-D ISP_PIXEL_CONSIS
	endif

	ISP_SRC := $(foreach dir,$(SRC_DIR),$(wildcard $(dir)/*.c))
	ISP_EXCLUDE := $(foreach dir,$(SRC_DIR),$(wildcard $(dir)/*_qnx.c))
	ISP_SRC := $(filter-out $(ISP_EXCLUDE), $(ISP_SRC))
	ISP_EXCLUDE := $(foreach dir,$(SRC_DIR),$(wildcard $(dir)/*_freertos.c))
	ISP_SRC := $(filter-out $(ISP_EXCLUDE), $(ISP_SRC))

	INC_FOLDERS := $(shell find "$(ISP_DIR)/" -type d)

	# Compiler flags
	ccflags-y += -Wno-declaration-after-statement -std=gnu11 -D _LINUX_KERNEL_MODE -D ISP_DEBUG -D ISP_J6
	ccflags-y += $(addprefix -I,$(INC_FOLDERS))
	ccflags-y += -I$(INC_DIR)/sensor/inc/
	ccflags-y += -I$(INC_DIR)/ynr/
	ccflags-y += -I$(INC_DIR)/j6_cim/
	ccflags-y += -I$(INC_DIR)/vpf/

	target = hobot_isp

	# object
	ISP_OBJ := $(patsubst %.c,%.o,$(subst $(ISP_DIR)/,,$(ISP_SRC)))

	obj-$(CONFIG_HOBOT_ISP) += $(target).o
	$(target)-objs += $(ISP_OBJ)

all: FORCE
	make -C $(OUT_DIR) M=$(PWD) modules  -j${N}

clean: FORCE
	make -C $(OUT_DIR) M=$(PWD) clean  -j${N}

FORCE:
