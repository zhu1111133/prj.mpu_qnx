
# EXTRA_SRCVPATH += $(PROJECT_ROOT)/../basesys-qnx/sysfs/
EXTRA_SRCVPATH += $(PROJECT_ROOT)/../basesys-qnx/helper/
EXTRA_SRCVPATH += $(PROJECT_ROOT)/main/
EXTRA_SRCVPATH += $(PROJECT_ROOT)/videosys/
EXTRA_SRCVPATH += $(PROJECT_ROOT)/jpg/
EXTRA_SRCVPATH += $(PROJECT_ROOT)/vpu/

BSP_ROOT=$(PROJECT_ROOT)/../../
EXTRA_INCVPATH += $(BSP_ROOT)/hbre/libmm
EXTRA_INCVPATH += $(BSP_ROOT)/lib/common/include/
EXTRA_INCVPATH += $(BSP_ROOT)/hbre/libhbmem/
EXTRA_INCVPATH += $(BSP_ROOT)/hbre/libhbmem/inc/
EXTRA_INCVPATH += $(BSP_ROOT)/hbre/libhbmem/src/utils/

EXTRA_INCVPATH += $(PROJECT_ROOT)/
EXTRA_INCVPATH += $(PROJECT_ROOT)/../include
EXTRA_INCVPATH += $(PROJECT_ROOT)/../osal/
EXTRA_INCVPATH += $(PROJECT_ROOT)/../osal/qnx/
EXTRA_INCVPATH += $(PROJECT_ROOT)/../osal/common/inc/
EXTRA_SRCVPATH += $(PROJECT_ROOT)/../osal/common/src
EXTRA_SRCVPATH += $(PROJECT_ROOT)/../osal/linux_compat
# EXTRA_SRCVPATH += $(PROJECT_ROOT)/../osal/linux_compat/regmap/
EXTRA_INCVPATH += $(PROJECT_ROOT)/../basesys-common/include
EXTRA_INCVPATH += $(PROJECT_ROOT)/../basesys-qnx/libof/include
EXTRA_INCVPATH += $(PROJECT_ROOT)/../../install/usr/include/
EXTRA_INCVPATH += $(PROJECT_ROOT)/../basesys-qnx/helper
EXTRA_INCVPATH += $(PROJECT_ROOT)/../basesys-qnx/sysfs
EXTRA_INCVPATH += $(PROJECT_ROOT)/../basesys-qnx/ion_client/inc
EXTRA_INCVPATH += $(PROJECT_ROOT)/../basesys-qnx/ion_client
EXTRA_INCVPATH += $(PROJECT_ROOT)/../osal/linux_compat
EXTRA_INCVPATH += $(PROJECT_ROOT)/vpu/
EXTRA_INCVPATH += $(PROJECT_ROOT)/vpu/inc/

EXTRA_MK_DIR := $(dir $(abspath $(lastword $(MAKEFILE_LIST))))
include $(EXTRA_MK_DIR)/../basesys-qnx/dynamic_debug/mk/dynamic_debug_extra.mk
