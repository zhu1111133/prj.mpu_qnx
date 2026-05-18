ifndef QCONFIG
QCONFIG=qconfig.mk
endif
include $(QCONFIG)

define PINFO
PINFO DESCRIPTION=I2C protocol driver
endef

include $(MKFILES_ROOT)/qtargets.mk
EXTRA_INCVPATH += $(PROJECT_ROOT)/../../../../install/usr/include/

LIBS += drvrS
INSTALLDIR=sbin
CCFLAGS += -g

