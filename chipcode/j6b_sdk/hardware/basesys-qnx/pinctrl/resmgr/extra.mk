EXTRA_LIBVPATH += $(PROJECT_ROOT)/../../../../install/aarch64le/lib/dll

EXTRA_SRCVPATH += $(PROJECT_ROOT)/src/
EXTRA_INCVPATH += $(PROJECT_ROOT)/include/

EXTRA_INCVPATH += $(PROJECT_ROOT)/../pinctrl_client/
EXTRA_INCVPATH += $(PROJECT_ROOT)/../../../../external/liblog/include/
EXTRA_INCVPATH += $(PROJECT_ROOT)/../../../osal/linux_compat/
EXTRA_INCVPATH += $(PROJECT_ROOT)/../../../osal/qnx/

# libof
EXTRA_INCVPATH += $(PROJECT_ROOT)/../../../basesys-common/libof/include

EXTRA_INCVPATH += $(PROJECT_ROOT)/../../../basesys-common/include

EXTRA_INCVPATH += $(PROJECT_ROOT)/../../../basesys-qnx/ion/include/common/

# cdev
EXTRA_SRCVPATH += $(PROJECT_ROOT)/../../../basesys-qnx/helper
EXTRA_INCVPATH += $(PROJECT_ROOT)/../../../basesys-qnx/helper

