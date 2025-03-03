ifndef QCONFIG
QCONFIG=qconfig.mk
endif
include $(QCONFIG)

define PINFO
PINFO DESCRIPTION=DMAC lib
endef

include $(MKFILES_ROOT)/qmacros.mk

NAME=j6e-mdma

SOC :=$(notdir $(SECTION_ROOT))
EXTRA_INCVPATH += $(PROJECT_ROOT)/../public/

LIBS += slog2 drvr smmuS cacheS

include $(MKFILES_ROOT)/qtargets.mk
   INSTALL_ROOT_nto = $(PROJECT_ROOT)/../../../../../install
   USE_INSTALL_ROOT=1
