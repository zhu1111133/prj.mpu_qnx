
include $(TOP_PATH)/scripts/Makefile.common

SRC_PATH=$(shell pwd)

INCS += -I$(TOP_PATH)/include
INCS += -I$(SRC_PATH)
INCS += -I$(SRC_PATH)/include
INCS += -I$(SRC_PATH)/driver
INCS += -I$(SRC_PATH)/driver/mailbox/ipc/os
INCS += -I$(SRC_PATH)/driver/mailbox/ipc/common
INCS += -I$(SRC_PATH)/driver/mailbox/ipc/platform/vdspsys
INCS += -I$(SRC_PATH)/driver/mailbox/ipc/config/vdspsys
INCS += -I$(SRC_PATH)/driver/mailbox/mbox/os/xos
INCS += -I$(SRC_PATH)/driver/mailbox/mbox/common
INCS += -I$(SRC_PATH)/driver/mailbox/mbox/platform/vdspsys
INCS += -I$(SRC_PATH)/driver/mailbox/ipcfhal
INCS += -I$(SRC_PATH)/driver/hwspinlock/os/xos
INCS += -I$(SRC_PATH)/driver/hwspinlock/common
INCS += -I$(SRC_PATH)/driver/hwspinlock/platform/vdspsys
INCS += -I$(SRC_PATH)/driver/watchdog
INCS += -I$(SRC_PATH)/driver/timesync
INCS += -I$(SRC_PATH)/driver/uart
INCS += -I$(SRC_PATH)/log
INCS += -I$(SRC_PATH)/memory_manager
INCS += -I$(SRC_PATH)/resource_table
INCS += -I$(SRC_PATH)/rpmsg/include
INCS += -I$(SRC_PATH)/stllib
INCS += -I$(SRC_PATH)/coredump
INCS += -I$(SRC_PATH)/hardware
INCS += -I$(SRC_PATH)/osal
INCS += -I$(SRC_PATH)/driver/trace

CFLAGS += -DCONFIG_HEAP_CLEAR_MEMORY_ON_FREE=0
CFLAGS += -DIPC_XOS=1
CFLAGS += -DIPC_SHM_INS_MUTEX
CFLAGS += -DIPC_SHM_CHN_MUTEX
CFLAGS += -DTHREAD_STACK_CHECK

ifeq ("$(PLATFORM_INIT_BUILTIN_THREADS)","yes")
CFLAGS += -DCONFIG_PLATFORM_INIT_BUILTIN_THREADS
endif

TARGET_TYPE=lib

DIRS += $(MLSP) # mpu_table.c

include $(TOP_PATH)/scripts/Makefile.build
