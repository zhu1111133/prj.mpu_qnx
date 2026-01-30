EXTRA_SRCVPATH += $(PROJECT_ROOT)/nash/

EXTRA_INCVPATH += $(PROJECT_ROOT)/../include/
EXTRA_INCVPATH += $(PROJECT_ROOT)/../

EXTRA_INCVPATH += $(PROJECT_ROOT)/nash/
EXTRA_INCVPATH += $(PROJECT_ROOT)/../../osal/qnx/
EXTRA_INCVPATH += $(PROJECT_ROOT)/../../basesys-qnx/sysfs/
EXTRA_INCVPATH += $(PROJECT_ROOT)/../../basesys-qnx/ion_client/inc/
EXTRA_INCVPATH += $(PROJECT_ROOT)/../../basesys-qnx/libfusa/include/
EXTRA_INCVPATH += $(PROJECT_ROOT)/../../../hbre/libhbmem/inc/

EXTRA_INCVPATH += $(PROJECT_ROOT)/../../basesys-qnx/hbmemmgr/client_lib
EXTRA_INCVPATH += $(PROJECT_ROOT)/../../osal/qnx/
EXTRA_INCVPATH += $(PROJECT_ROOT)/../../basesys-common/osal/qnx/
EXTRA_INCVPATH += $(PROJECT_ROOT)/../../basesys-qnx/sysfs/
EXTRA_INCVPATH += $(PROJECT_ROOT)/../../osal/common/inc/

EXTRA_INCVPATH += $(PROJECT_ROOT)/../../basesys-qnx/libfusa-driver/include/
# mailbox
EXTRA_INCVPATH += $(PROJECT_ROOT)/../../basesys-common/mailbox/mbox/platform/cpusys/
EXTRA_INCVPATH += $(PROJECT_ROOT)/../../basesys-common/mailbox/ipc/common/
EXTRA_INCVPATH += $(PROJECT_ROOT)/../../basesys-common/mailbox/ipc/os/

# libof
EXTRA_INCVPATH += $(PROJECT_ROOT)/../../basesys-common/libof/include
EXTRA_INCVPATH += $(PROJECT_ROOT)/../../basesys-common/include

# ion
EXTRA_INCVPATH += $(PROJECT_ROOT)/../../basesys-qnx/ion_client/inc
EXTRA_INCVPATH += $(PROJECT_ROOT)/../../../hbre/libhbmem/inc


EXTRA_INCVPATH += $(PROJECT_ROOT)/../../basesys-qnx/helper/

#reset
EXTRA_INCVPATH += $(PROJECT_ROOT)/../../osal/linux_compat/

ifeq ($(HR_TARGET_PROJECT),j6b)
EXTRA_INCVPATH += $(PROJECT_ROOT)/../../basesys-qnx/libhb_powman/include
endif
