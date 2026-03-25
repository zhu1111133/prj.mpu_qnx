
EXTRA_SRCVPATH += $(PROJECT_ROOT)/stitch_stl/
EXTRA_SRCVPATH += $(PROJECT_ROOT)/ynr_stl/
EXTRA_SRCVPATH += $(PROJECT_ROOT)/gdc_stl/
EXTRA_SRCVPATH += $(PROJECT_ROOT)/pym_stl/
ifdef J6B
EXTRA_SRCVPATH += $(PROJECT_ROOT)/cim_stl_v2/
else
EXTRA_SRCVPATH += $(PROJECT_ROOT)/cim_stl/
endif
EXTRA_SRCVPATH += $(PROJECT_ROOT)/vio_stl/
EXTRA_SRCVPATH += $(PROJECT_ROOT)/../lpwm_j6/
EXTRA_SRCVPATH += $(PROJECT_ROOT)/../mipi/

EXTRA_SRCVPATH += $(PROJECT_ROOT)/../../ide/stl/

EXTRA_INCVPATH += $(PROJECT_ROOT)/../vin_node/
EXTRA_INCVPATH += $(PROJECT_ROOT)/../j6_cim/
EXTRA_INCVPATH += $(PROJECT_ROOT)/../stitch/
EXTRA_INCVPATH += $(PROJECT_ROOT)/../ynr/
EXTRA_INCVPATH += $(PROJECT_ROOT)/../vpf/
EXTRA_INCVPATH += $(PROJECT_ROOT)/../gdc/
EXTRA_INCVPATH += $(PROJECT_ROOT)/../lpwm_j6/
EXTRA_INCVPATH += $(PROJECT_ROOT)/../mipi/
EXTRA_INCVPATH += $(PROJECT_ROOT)/../vin_node/
EXTRA_INCVPATH += $(PROJECT_ROOT)/../main/
EXTRA_INCVPATH += $(PROJECT_ROOT)/../pym-jplus/
EXTRA_INCVPATH += $(PROJECT_ROOT)/../../include
EXTRA_INCVPATH += $(PROJECT_ROOT)/../../osal/qnx/
EXTRA_INCVPATH += $(PROJECT_ROOT)/../../osal/common/inc/
EXTRA_INCVPATH += $(PROJECT_ROOT)/../../osal/linux_compat/
EXTRA_INCVPATH += $(PROJECT_ROOT)/../../basesys-common/include/
EXTRA_INCVPATH += $(PROJECT_ROOT)/../../basesys-qnx/helper

EXTRA_INCVPATH += $(PROJECT_ROOT)/../../ide/stl
EXTRA_INCVPATH += $(PROJECT_ROOT)/../../ide/idu
EXTRA_INCVPATH += $(PROJECT_ROOT)/../../ide/idu/hardware
EXTRA_INCVPATH += $(PROJECT_ROOT)/../../ide/ide
EXTRA_INCVPATH += $(PROJECT_ROOT)/../../ide/ide/hardware
EXTRA_INCVPATH += $(PROJECT_ROOT)/../../ide/mipi-csi-tx
EXTRA_INCVPATH += $(PROJECT_ROOT)/../../ide/mipi-csi-tx/hardware
EXTRA_INCVPATH += $(PROJECT_ROOT)/../../ide/mipi-tx-dphy
EXTRA_INCVPATH += $(PROJECT_ROOT)/../../ide/mipi-dsi
EXTRA_INCVPATH += $(PROJECT_ROOT)/../../ide/mipi-dsi/hardware

EXTRA_INCVPATH += $(PROJECT_ROOT)/../../basesys-common/libof/include
EXTRA_INCVPATH += $(PROJECT_ROOT)/../../basesys-qnx/libfusa-driver/include/
EXTRA_INCVPATH += $(PROJECT_ROOT)/../../osal/common/inc/
EXTRA_INCVPATH += $(PROJECT_ROOT)/../../basesys-qnx/libregmap/include/
include $(CURDIR)/../../../../basesys-qnx/dynamic_debug/mk/dynamic_debug_extra.mk
