EXTRA_SRCVPATH += $(PROJECT_ROOT)/../basesys-qnx/helper/
EXTRA_SRCVPATH += $(PROJECT_ROOT)/../basesys-qnx/libof/src/
EXTRA_SRCVPATH += $(PROJECT_ROOT)/vpf/
EXTRA_SRCVPATH += $(PROJECT_ROOT)/j6_cim/
EXTRA_SRCVPATH += $(PROJECT_ROOT)/gdc/
EXTRA_SRCVPATH += $(PROJECT_ROOT)/stitch/
EXTRA_SRCVPATH += $(PROJECT_ROOT)/pym-jplus/
EXTRA_SRCVPATH += $(PROJECT_ROOT)/ynr/
EXTRA_SRCVPATH += $(PROJECT_ROOT)/vin_node/
EXTRA_SRCVPATH += $(PROJECT_ROOT)/vcon/
EXTRA_SRCVPATH += $(PROJECT_ROOT)/deserial/
EXTRA_SRCVPATH += $(PROJECT_ROOT)/mipi
EXTRA_SRCVPATH += $(PROJECT_ROOT)/mipi/cdphy
EXTRA_SRCVPATH += $(PROJECT_ROOT)/sensor/src
EXTRA_SRCVPATH += $(PROJECT_ROOT)/sensor/src/iq_moduel/

EXTRA_SRCVPATH += $(PROJECT_ROOT)/cam_subsys/
EXTRA_SRCVPATH += $(PROJECT_ROOT)/lpwm_j6/
EXTRA_SRCVPATH += $(PROJECT_ROOT)/idu/
EXTRA_SRCVPATH += $(PROJECT_ROOT)/../ide/ide/hardware/
EXTRA_SRCVPATH += $(PROJECT_ROOT)/../ide/ide/
#EXTRA_SRC += $(PROJECT_ROOT)/../ide/idu/hb_idu_hw.c
EXTRA_SRCVPATH += $(PROJECT_ROOT)/../ide/idu/hardware/
EXTRA_SRCVPATH += $(PROJECT_ROOT)/../ide/idu/

EXTRA_SRCVPATH += $(PROJECT_ROOT)/../ide/mipi-csi-tx/
ifeq ($(J6E),y)
EXTRA_SRCVPATH += $(PROJECT_ROOT)/../ide/mipi-dsi/
endif
EXTRA_SRCVPATH += $(PROJECT_ROOT)/../ide/mipi-tx-dphy/

EXTRA_SRCVPATH += $(PROJECT_ROOT)/../osal/common/src
EXTRA_SRCVPATH += $(PROJECT_ROOT)/../osal/linux_compat
EXTRA_SRCVPATH += $(PROJECT_ROOT)/../basesys-qnx/hbmemmgr/client_lib
EXTRA_SRCVPATH += $(PROJECT_ROOT)/isp/
include $(CURDIR)/../../isp/Makefile.qnx
EXTRA_INCVPATH += $(PROJECT_ROOT)/../basesys-qnx/sysfs/
EXTRA_INCVPATH += $(PROJECT_ROOT)/../basesys-common/include
EXTRA_INCVPATH += $(PROJECT_ROOT)/../basesys-qnx/libof/include

EXTRA_INCVPATH += $(PROJECT_ROOT)/main/
EXTRA_INCVPATH += $(PROJECT_ROOT)/vpf/
EXTRA_INCVPATH += $(PROJECT_ROOT)/sensor/inc
EXTRA_INCVPATH += $(PROJECT_ROOT)/sensor/
EXTRA_INCVPATH += $(PROJECT_ROOT)/cam_subsys/
EXTRA_INCVPATH += $(PROJECT_ROOT)/sensor/src/iq_moduel/
EXTRA_INCVPATH +=$(PROJECT_ROOT)/mipi
EXTRA_INCVPATH +=$(PROJECT_ROOT)/mipi/cdphy/
EXTRA_INCVPATH += $(PROJECT_ROOT)/j6_cim/
EXTRA_INCVPATH += $(PROJECT_ROOT)/ynr/
EXTRA_INCVPATH += $(PROJECT_ROOT)/stitch/
EXTRA_INCVPATH += $(PROJECT_ROOT)/idu/

EXTRA_INCVPATH += $(PROJECT_ROOT)/../include
EXTRA_INCVPATH += $(PROJECT_ROOT)/../osal/qnx/
EXTRA_INCVPATH += $(PROJECT_ROOT)/../osal/linux_compat/
EXTRA_INCVPATH += $(PROJECT_ROOT)/../osal/common/inc/
EXTRA_INCVPATH += $(PROJECT_ROOT)/../../lib/common/include/
EXTRA_INCVPATH += $(PROJECT_ROOT)/../../hbre/libhbmem/inc/
EXTRA_INCVPATH += $(PROJECT_ROOT)/../basesys-common/include
EXTRA_INCVPATH += $(PROJECT_ROOT)/../basesys-qnx/helper
EXTRA_INCVPATH += $(PROJECT_ROOT)/../basesys-qnx/sysfs
EXTRA_INCVPATH += $(PROJECT_ROOT)/../basesys-qnx/libglobaltime/include
EXTRA_INCVPATH += $(PROJECT_ROOT)/../basesys-qnx/libpwm/include
EXTRA_INCVPATH += $(PROJECT_ROOT)/../basesys-qnx/libptpclock/include
EXTRA_INCVPATH += $(PROJECT_ROOT)/../hardware/basesys-common/regmap

BSP_ROOT=$(PROJECT_ROOT)/../../
EXTRA_INCVPATH += $(BSP_ROOT)/hardware/basesys-qnx/ion_client/inc
EXTRA_INCVPATH += $(BSP_ROOT)/hardware/basesys-qnx/ion/include/qnx
EXTRA_INCVPATH += $(BSP_ROOT)/hbre/libhbmem/inc
EXTRA_INCVPATH += $(BSP_ROOT)/hardware/osal/qnx
EXTRA_INCVPATH += $(BSP_ROOT)/hardware/basesys-qnx/libregmap/include/

EXTRA_INCVPATH += $(PROJECT_ROOT)/../ide/
EXTRA_INCVPATH += $(PROJECT_ROOT)/../ide/ide/
EXTRA_INCVPATH += $(PROJECT_ROOT)/../ide/ide/hardware/
EXTRA_INCVPATH += $(PROJECT_ROOT)/../ide/idu/
EXTRA_INCVPATH += $(PROJECT_ROOT)/../ide/idu/hardware/
EXTRA_INCVPATH += $(PROJECT_ROOT)/../ide/mipi-dsi/
EXTRA_INCVPATH += $(PROJECT_ROOT)/../ide/mipi-dsi/hardware/
EXTRA_INCVPATH += $(PROJECT_ROOT)/../ide/mipi-csi-tx/
EXTRA_INCVPATH += $(PROJECT_ROOT)/../ide/mipi-csi-tx/hardware/
EXTRA_INCVPATH += $(PROJECT_ROOT)/../ide/mipi-tx-dphy/
EXTRA_INCVPATH += $(PROJECT_ROOT)/../ide/mipi-tx-dphy/hardware/

EXTRA_INCVPATH += $(PROJECT_ROOT)/../basesys-qnx/hbmemmgr/client_lib
EXTRA_INCVPATH += $(PROJECT_ROOT)/../basesys-qnx/pinctrl/pinctrl_client/public/
EXTRA_INCVPATH += $(PROJECT_ROOT)/../../hbre/libhbmem/src/mem_allocator/linux/
EXTRA_INCVPATH += $(PROJECT_ROOT)/../../hbbin/qnxdts/include/

include $(CURDIR)/../../../basesys-qnx/dynamic_debug/mk/dynamic_debug_extra.mk
