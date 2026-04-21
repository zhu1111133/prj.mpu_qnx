ifeq ($(HB_DYNAMIC_DEBUG),y)
DYNDBG_MKFILE := $(abspath $(lastword $(MAKEFILE_LIST)))
DYNDBG_MKDIR  := $(patsubst %/,%,$(dir $(DYNDBG_MKFILE)))
BASESYS_QNX   := $(abspath $(DYNDBG_MKDIR)/../..)
DYNDBG_DIR    := $(BASESYS_QNX)/dynamic_debug

CCFLAGS += -DCONFIG_HB_DYNAMIC_DEBUG
LIBS += dynamic_debug
endif