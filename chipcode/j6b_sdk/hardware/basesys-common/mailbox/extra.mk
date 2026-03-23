EXTRA_INCVPATH += $(PROJECT_ROOT)/mbox/platform/cpusys/
EXTRA_INCVPATH += $(PROJECT_ROOT)/ipc/common/
EXTRA_INCVPATH += $(PROJECT_ROOT)/ipc/os/
EXTRA_INCVPATH += $(PROJECT_ROOT)/../../osal/qnx/
EXTRA_INCVPATH += $(PROJECT_ROOT)/../../osal/linux_compat/
EXTRA_INCVPATH += $(PROJECT_ROOT)/../../osal/common/inc/
EXTRA_INCVPATH += $(PROJECT_ROOT)/../../basesys-qnx/helper
EXTRA_INCVPATH += $(PROJECT_ROOT)/../../basesys-qnx/sysfs
EXTRA_INCVPATH += $(PROJECT_ROOT)/../libof/include
EXTRA_INCVPATH += $(PROJECT_ROOT)/../include
EXTRA_INCVPATH += $(PROJECT_ROOT)/../../../install/usr/include/

EXTRA_SRCVPATH += $(PROJECT_ROOT)/ipcfhal/
EXTRA_SRCVPATH += $(PROJECT_ROOT)/ipc/common/
EXTRA_SRCVPATH += $(PROJECT_ROOT)/ipc/os/
EXTRA_SRCVPATH += $(PROJECT_ROOT)/mbox/common/
EXTRA_SRCVPATH += $(PROJECT_ROOT)/mbox/os/qnx/
EXTRA_SRCVPATH += $(PROJECT_ROOT)/../../osal/qnx/
EXTRA_SRCVPATH += $(PROJECT_ROOT)/../../osal/common/src/
EXTRA_SRCVPATH += $(PROJECT_ROOT)/../../basesys-qnx/helper

EXTRA_MK_DIR := $(dir $(abspath $(lastword $(MAKEFILE_LIST))))
include $(EXTRA_MK_DIR)/../../basesys-qnx/dynamic_debug/mk/dynamic_debug_extra.mk
