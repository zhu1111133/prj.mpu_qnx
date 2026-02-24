J6X_PROJECT=j6e
ifdef J6B
J6X_PROJECT=j6b
endif
EXTRA_SRCVPATH += $(PROJECT_ROOT)/diag/
EXTRA_SRCVPATH += $(PROJECT_ROOT)/diag/fchm_err_define
EXTRA_SRCVPATH += $(PROJECT_ROOT)/diag/fchm_err_define/${J6X_PROJECT}
EXTRA_SRCVPATH += $(PROJECT_ROOT)/fchm/
EXTRA_SRCVPATH += $(PROJECT_ROOT)/acore_heart/
EXTRA_SRCVPATH += $(PROJECT_ROOT)/stl/
EXTRA_SRCVPATH += $(PROJECT_ROOT)/hb_fusa_regmap/
EXTRA_SRCVPATH += $(PROJECT_ROOT)/qnx/
EXTRA_SRCVPATH += $(PROJECT_ROOT)/test/
EXTRA_SRCVPATH += $(PROJECT_ROOT)/../../basesys-qnx/helper/
EXTRA_SRCVPATH += $(PROJECT_ROOT)/../../osal/common/src/

EXTRA_SRCVPATH += $(PROJECT_ROOT)/../mailbox/ipc/common/
EXTRA_SRCVPATH += $(PROJECT_ROOT)/../mailbox/ipc/os/
EXTRA_SRCVPATH += $(PROJECT_ROOT)/../mailbox/mbox/common/
EXTRA_SRCVPATH += $(PROJECT_ROOT)/../mailbox/mbox/os/qnx/
EXTRA_SRCVPATH += $(PROJECT_ROOT)/../../osal/linux_compat/


EXTRA_INCVPATH += $(PROJECT_ROOT)
EXTRA_INCVPATH += $(PROJECT_ROOT)/../../osal/qnx/
EXTRA_INCVPATH += $(PROJECT_ROOT)/../../osal/common/inc/
EXTRA_INCVPATH += $(PROJECT_ROOT)/../../osal/linux_compat/


EXTRA_INCVPATH += $(PROJECT_ROOT)/diag/
EXTRA_INCVPATH += $(PROJECT_ROOT)/../../basesys-qnx/libregmap/include/
EXTRA_INCVPATH += $(PROJECT_ROOT)/../../basesys-qnx/helper/
EXTRA_INCVPATH += $(PROJECT_ROOT)/../../basesys-qnx/libof/include/
EXTRA_INCVPATH += $(PROJECT_ROOT)/../../basesys-qnx/libhb_powman/include
EXTRA_INCVPATH += $(PROJECT_ROOT)/../include/

EXTRA_INCVPATH += $(PROJECT_ROOT)/../mailbox/mbox/platform/cpusys/
EXTRA_INCVPATH += $(PROJECT_ROOT)/../mailbox/ipc/common/
EXTRA_INCVPATH += $(PROJECT_ROOT)/../mailbox/ipc/os/