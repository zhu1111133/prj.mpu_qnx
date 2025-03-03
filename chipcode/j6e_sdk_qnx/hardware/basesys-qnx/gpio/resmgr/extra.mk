EXTRA_LIBVPATH += $(PROJECT_ROOT)/../../../../install/aarch64le/lib/dll

EXTRA_INCVPATH += $(PROJECT_ROOT)/../gpio_client/public/
EXTRA_INCVPATH += $(PROJECT_ROOT)/../../../../external/liblog/include/
EXTRA_INCVPATH += $(PROJECT_ROOT)/../../../osal/linux_compat/
EXTRA_INCVPATH += $(PROJECT_ROOT)/../../../osal/qnx/

# libof
EXTRA_INCVPATH += $(PROJECT_ROOT)/../../../basesys-common/libof/include

EXTRA_INCVPATH += $(PROJECT_ROOT)/../../../basesys-common/include

# qnx
EXTRA_SRCVPATH += $(PROJECT_ROOT)/../../helper/
EXTRA_INCVPATH += $(PROJECT_ROOT)/../../helper/

#sysfs
EXTRA_INCVPATH += $(PROJECT_ROOT)/../../sysfs/