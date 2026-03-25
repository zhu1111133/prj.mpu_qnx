ifeq ($(HB_DYNAMIC_DEBUG),y)
DYNDBG_MKFILE := $(abspath $(lastword $(MAKEFILE_LIST)))
DYNDBG_MKDIR  := $(patsubst %/,%,$(dir $(DYNDBG_MKFILE)))
BASESYS_QNX   := $(abspath $(DYNDBG_MKDIR)/../..)
DYNDBG_DIR    := $(BASESYS_QNX)/dynamic_debug

EXTRA_SRCVPATH += $(DYNDBG_DIR)/mk
EXTRA_INCVPATH += $(DYNDBG_DIR)
EXTRA_LIBVPATH += $(DYNDBG_DIR)/aarch64/so-le
endif
