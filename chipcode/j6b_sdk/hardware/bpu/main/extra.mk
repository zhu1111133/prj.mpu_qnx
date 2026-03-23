EXTRA_SRCVPATH = $(PROJECT_ROOT)/
EXTRA_SRCVPATH = $(PROJECT_ROOT)/main

EXTRA_INCVPATH += $(PROJECT_ROOT)/../
EXTRA_INCVPATH += $(PROJECT_ROOT)/../basesys-qnx/hbmemmgr/client_lib
EXTRA_INCVPATH += $(PROJECT_ROOT)/../osal/qnx/
EXTRA_INCVPATH += $(PROJECT_ROOT)/../basesys-common/osal/qnx/
EXTRA_INCVPATH += $(PROJECT_ROOT)/../basesys-qnx/sysfs/
EXTRA_INCVPATH += $(PROJECT_ROOT)/../osal/common/inc/

# mailbox
EXTRA_INCVPATH += $(PROJECT_ROOT)/../basesys-common/mailbox/mbox/platform/cpusys/
EXTRA_INCVPATH += $(PROJECT_ROOT)/../basesys-common/mailbox/ipc/common/
EXTRA_INCVPATH += $(PROJECT_ROOT)/../basesys-common/mailbox/ipc/os/

# libof
EXTRA_INCVPATH += $(PROJECT_ROOT)/../basesys-common/libof/include

EXTRA_INCVPATH += $(PROJECT_ROOT)/../basesys-common/include

# ion
EXTRA_INCVPATH += $(PROJECT_ROOT)/../basesys-qnx/ion_client/inc
EXTRA_INCVPATH += $(PROJECT_ROOT)/../../hbre/libhbmem/inc

EXTRA_INCVPATH += $(PROJECT_ROOT)/../basesys-qnx/helper/

#reset
EXTRA_INCVPATH += $(PROJECT_ROOT)/../osal/linux_compat/

EXCLUDE_OBJS=bpu_core.o bpu_core_hp.o bpu_ctrl.o bpu_debug.o bpu_drv.o bpu_iova.o utils/osdep_qnx.o bpu_prio.o bpu_sched.o bpu_stat.o bpu_stl_load_qnx.o
