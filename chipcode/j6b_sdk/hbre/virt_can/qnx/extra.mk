EXTRA_INCVPATH += $(PROJECT_ROOT)/../include
EXTRA_INCVPATH += $(PROJECT_ROOT)/../include/canhal
EXTRA_INCVPATH += $(PROJECT_ROOT)/../src/basic_comp/channel_impl
EXTRA_INCVPATH += $(PROJECT_ROOT)/../src/basic_comp/protocol_impl
EXTRA_INCVPATH += $(PROJECT_ROOT)/../src/basic_comp
EXTRA_INCVPATH += $(PROJECT_ROOT)/../src/utils
EXTRA_INCVPATH += $(PROJECT_ROOT)/../src
EXTRA_INCVPATH += $(PROJECT_ROOT)/..

EXTRA_SRCVPATH += $(PROJECT_ROOT)/../src
EXTRA_SRCVPATH += $(PROJECT_ROOT)/../src/basic_comp
EXTRA_SRCVPATH += $(PROJECT_ROOT)/../src/basic_comp/channel_impl
EXTRA_SRCVPATH += $(PROJECT_ROOT)/../src/basic_comp/protocol_impl

EXCLUDE_OBJS = can_dev.o eth_dev.o spi_dev.o
