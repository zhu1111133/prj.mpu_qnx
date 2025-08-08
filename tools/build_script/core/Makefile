CC = ${CROSS_COMPILE}gcc
CXX = $(CROSS_COMPILE)g++
AR = ${CROSS_COMPILE}ar
AS = ${CROSS_COMPILE}as
LD = ${CROSS_COMPILE}ld
STRIP = ${CROSS_COMPILE}strip
RANLIB = ${CROSS_COMPILE}ranlib
OBJCOPY = ${CROSS_COMPILE}objcopy
OBJDUMP = ${CROSS_COMPILE}objdump
READELF = ${CROSS_COMPILE}readelf
NM = ${CROSS_COMPILE}nm

CFLAGS = -Wall
CXXFLAGS = -Wall
CFLAGS_DYNAMIC = -fPIC -shared
CFLAGS_STATIC = -rcs

ifeq (${TARGET_MODE},debug)
        CFLAGS += -g -O0
        CXXFLAGS += -g -O0
else ifeq (${TARGET_MODE},release)
        CFLAGS += -O3
        CXXFLAGS += -O3
else
        CFLAGS += -g -O0
        CXXFLAGS += -g -O0
endif



