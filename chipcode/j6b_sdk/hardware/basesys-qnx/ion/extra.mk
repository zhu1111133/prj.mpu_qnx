EXTRA_SRCVPATH += $(PROJECT_ROOT)/lib/common
EXTRA_SRCVPATH += $(PROJECT_ROOT)/lib/priv
EXTRA_SRCVPATH += $(PROJECT_ROOT)/include/common
EXTRA_SRCVPATH += $(PROJECT_ROOT)/include/priv
#EXTRA_SRCVPATH += $(BSP_ROOT)/hardware/minsys-qnx/startup/lib/public/aarch64

EXTRA_INCVPATH += $(BSP_ROOT)/hardware/osal/common/inc
EXTRA_SRCVPATH += $(BSP_ROOT)/hardware/osal/common/src
EXTRA_SRCVPATH += $(BSP_ROOT)/hardware/osal/qnx
EXTRA_INCVPATH += $(BSP_ROOT)/hardware/osal/linux_compat

EXTRA_INCVPATH += $(BSP_ROOT)/hardware/basesys-qnx/sysfs

EXTRA_LIBVPATH += $(BSP_ROOT)/hardware/bsp-qnx/qnx-desktop

#EXTRA_SRCVPATH += $(BSP_ROOT)/hardware/basesys-common/libof/libfdt
#EXTRA_SRCVPATH += $(BSP_ROOT)/hardware/basesys-common/libof/src
EXTRA_INCVPATH += $(BSP_ROOT)/hardware/basesys-common/include
EXTRA_INCVPATH += $(BSP_ROOT)/hardware/basesys-qnx/libof/include
