TOP_DIR = $(PROJECT_ROOT)/../../../..

EXTRA_INCVPATH += $(PROJECT_ROOT)/include
EXTRA_INCVPATH += $(TOP_DIR)/hardware/basesys-common/include/
EXTRA_INCVPATH += $(TOP_DIR)/hardware/basesys-common/mailbox/mbox/platform/cpusys/
EXTRA_INCVPATH += $(TOP_DIR)/hardware/basesys-common/mailbox/ipc/common/
EXTRA_INCVPATH += $(TOP_DIR)/hardware/basesys-common/mailbox/ipc/os/
EXTRA_INCVPATH += $(TOP_DIR)/hardware/osal/qnx/
EXTRA_INCVPATH += $(TOP_DIR)/hardware/osal/linux_compat/
EXTRA_INCVPATH += $(TOP_DIR)/hardware/osal/common/inc/
EXTRA_INCVPATH += $(TOP_DIR)/hardware/../install/usr/include/
EXTRA_INCVPATH += $(TOP_DIR)/hardware/basesys-qnx/helper

EXTRA_SRCVPATH += $(PROJECT_ROOT)/
EXTRA_SRCVPATH += $(TOP_DIR)/hardware/basesys-common/mailbox
EXTRA_SRCVPATH += $(TOP_DIR)/hardware/basesys-common/mailbox/ipc/common/
EXTRA_SRCVPATH += $(TOP_DIR)/hardware/basesys-common/mailbox/ipc/os/
EXTRA_SRCVPATH += $(TOP_DIR)/hardware/basesys-common/mailbox/mbox/common/
EXTRA_SRCVPATH += $(TOP_DIR)/hardware/basesys-common/mailbox/mbox/os/qnx/
EXTRA_SRCVPATH += $(TOP_DIR)/hardware/osal/common/src/
EXTRA_SRCVPATH += $(TOP_DIR)/hardware/basesys-qnx/helper
