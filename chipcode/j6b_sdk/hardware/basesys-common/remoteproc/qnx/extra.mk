HARDWARE_DIR=$(PROJECT_ROOT)/../../..
BASESYS_COMMON_DIR=$(PROJECT_ROOT)/../..

EXTRA_INCVPATH += $(PROJECT_ROOT)
EXTRA_INCVPATH += $(BASESYS_COMMON_DIR)/include
EXTRA_INCVPATH += $(BASESYS_COMMON_DIR)/rpmsg
EXTRA_INCVPATH += $(BASESYS_COMMON_DIR)/mailbox/mbox/platform/cpusys
EXTRA_INCVPATH += $(BASESYS_COMMON_DIR)/mailbox/ipc/common
EXTRA_INCVPATH += $(BASESYS_COMMON_DIR)/mailbox/ipc/os
EXTRA_INCVPATH += $(BASESYS_COMMON_DIR)/mailbox/mbox/common
EXTRA_INCVPATH += $(BASESYS_COMMON_DIR)/mailbox/mbox/os/qnx
EXTRA_INCVPATH += $(BASESYS_COMMON_DIR)/hwspinlock/os/qnx
EXTRA_INCVPATH += $(HARDWARE_DIR)/osal/qnx
EXTRA_INCVPATH += $(HARDWARE_DIR)/osal/linux_compat
EXTRA_INCVPATH += $(HARDWARE_DIR)/basesys-qnx/rpmsg
EXTRA_INCVPATH += $(HARDWARE_DIR)/basesys-qnx/remoteproc
EXTRA_INCVPATH += $(HARDWARE_DIR)/osal/common/inc
EXTRA_INCVPATH += $(HARDWARE_DIR)/basesys-qnx/libof/include
EXTRA_INCVPATH += $(HARDWARE_DIR)/basesys-qnx/libof/src
EXTRA_INCVPATH += $(HARDWARE_DIR)/basesys-qnx/libregmap/include
EXTRA_INCVPATH += $(HARDWARE_DIR)/basesys-qnx/interrupt
EXTRA_INCVPATH += $(HARDWARE_DIR)/basesys-qnx
EXTRA_INCVPATH += $(HARDWARE_DIR)/../install/usr/include/

EXTRA_SRCVPATH += $(PROJECT_ROOT)
EXTRA_SRCVPATH += $(PROJECT_ROOT)/..
EXTRA_SRCVPATH += $(BASESYS_COMMON_DIR)/rpmsg
EXTRA_SRCVPATH += $(HARDWARE_DIR)/osal/linux_compat
EXTRA_SRCVPATH += $(HARDWARE_DIR)/basesys-qnx/rpmsg
EXTRA_SRCVPATH += $(HARDWARE_DIR)/basesys-qnx/remoteproc
EXTRA_SRCVPATH += $(HARDWARE_DIR)/osal/common/src
EXTRA_SRCVPATH += $(HARDWARE_DIR)/basesys-qnx/helper
EXTRA_SRCVPATH += $(BASESYS_COMMON_DIR)/mailbox/mbox/common
EXTRA_SRCVPATH += $(BASESYS_COMMON_DIR)/mailbox/mbox/os/qnx
EXTRA_SRCVPATH += $(BASESYS_COMMON_DIR)/hwspinlock/common

# vdsp drv
VDSP_PROJECT_ROOT = $(HARDWARE_DIR)/vdsp
EXTRA_INCVPATH += $(VDSP_PROJECT_ROOT)
EXTRA_INCVPATH += $(VDSP_PROJECT_ROOT)/qnx/compat/include
EXTRA_INCVPATH += $(HARDWARE_DIR)/osal/qnx
EXTRA_INCVPATH += $(HARDWARE_DIR)/osal/linux_compat
EXTRA_INCVPATH += $(HARDWARE_DIR)/basesys-qnx/rpmsg
EXTRA_INCVPATH += $(HARDWARE_DIR)/basesys-qnx/ion_client/inc
EXTRA_INCVPATH += $(HARDWARE_DIR)/basesys-qnx/helper
EXTRA_INCVPATH += $(HARDWARE_DIR)/basesys-common/rpmsg
EXTRA_INCVPATH += $(HARDWARE_DIR)/basesys-common/remoteproc
EXTRA_INCVPATH += $(HARDWARE_DIR)/basesys-qnx/sysfs
EXTRA_INCVPATH += $(BASESYS_COMMON_DIR)/mailbox/ipcfhal

EXTRA_SRCVPATH += $(VDSP_PROJECT_ROOT)
EXTRA_SRCVPATH += $(VDSP_PROJECT_ROOT)/qnx
EXTRA_SRCVPATH += $(VDSP_PROJECT_ROOT)/qnx/compat/lib
EXTRA_SRCVPATH += $(HARDWARE_DIR)/basesys-qnx/helper

EXTRA_MK_DIR := $(dir $(abspath $(lastword $(MAKEFILE_LIST))))
include $(EXTRA_MK_DIR)/../../../basesys-qnx/dynamic_debug/mk/dynamic_debug_extra.mk
