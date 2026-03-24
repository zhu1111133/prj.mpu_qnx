EXTRA_SRCVPATH += $(PROJECT_ROOT)/
EXTRA_SRCVPATH += $(PROJECT_ROOT)/hw_io/bpu_hw_io_j6/
EXTRA_SRCVPATH += $(PROJECT_ROOT)/hw_io/bpu_hw_io_j6/message/
EXTRA_SRCVPATH += $(PROJECT_ROOT)/hw_io/bpu_hw_io_j6/utils
EXTRA_SRCVPATH += $(PROJECT_ROOT)/utils
EXTRA_SRCVPATH += $(PROJECT_ROOT)/hw_io/bpu_hw_io_j6/message/protobuf-c/
EXTRA_SRCVPATH += $(PROJECT_ROOT)/../osal/common/src/
EXTRA_SRCVPATH += $(PROJECT_ROOT)/../basesys-qnx/hbmemmgr/client_lib
EXTRA_SRCVPATH += $(PROJECT_ROOT)/../osal/qnx/

EXTRA_INCVPATH += $(PROJECT_ROOT)/
EXTRA_INCVPATH += $(PROJECT_ROOT)/../basesys-qnx/hbmemmgr/client_lib
EXTRA_INCVPATH += $(PROJECT_ROOT)/../osal/qnx/
EXTRA_INCVPATH += $(PROJECT_ROOT)/../basesys-common/osal/qnx/
EXTRA_INCVPATH += $(PROJECT_ROOT)/../basesys-qnx/sysfs/
EXTRA_INCVPATH += $(PROJECT_ROOT)/../osal/common/inc/

# mailbox
EXTRA_INCVPATH += $(PROJECT_ROOT)/../basesys-common/mailbox/mbox/platform/cpusys/
EXTRA_INCVPATH += $(PROJECT_ROOT)/../basesys-common/mailbox/ipc/common/
EXTRA_INCVPATH += $(PROJECT_ROOT)/../basesys-common/mailbox/ipc/os/

EXTRA_SRCVPATH += $(PROJECT_ROOT)/../basesys-common/mailbox/ipc/common/
EXTRA_SRCVPATH += $(PROJECT_ROOT)/../basesys-common/mailbox/ipc/os/
EXTRA_SRCVPATH += $(PROJECT_ROOT)/../basesys-common/mailbox/mbox/common/
EXTRA_SRCVPATH += $(PROJECT_ROOT)/../basesys-common/mailbox/mbox/os/qnx/

# libof
EXTRA_INCVPATH += $(PROJECT_ROOT)/../basesys-common/libof/include

EXTRA_INCVPATH += $(PROJECT_ROOT)/../basesys-common/include

# ion
EXTRA_INCVPATH += $(PROJECT_ROOT)/../basesys-qnx/ion_client/inc
EXTRA_INCVPATH += $(PROJECT_ROOT)/../../hbre/libhbmem/inc

EXTRA_SRCVPATH += $(PROJECT_ROOT)/../basesys-qnx/helper/
EXTRA_INCVPATH += $(PROJECT_ROOT)/../basesys-qnx/helper/

#reset
EXTRA_SRCVPATH += $(PROJECT_ROOT)/../osal/linux_compat/
EXTRA_INCVPATH += $(PROJECT_ROOT)/../osal/linux_compat/

EXTRA_INCVPATH += $(PROJECT_ROOT)/../../install/usr/include/

ifeq ($(HR_TARGET_PROJECT),j6b)
EXTRA_INCVPATH += $(PROJECT_ROOT)/../basesys-qnx/pwr_mgmt/
EXTRA_INCVPATH += $(PROJECT_ROOT)/../../hbbin/qnxdts/include/
include $(CURDIR)/../../../basesys-qnx/dynamic_debug/mk/dynamic_debug_extra.mk
endif
