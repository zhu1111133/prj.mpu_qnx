# Note: This is a core Makefile, which is included in the makefiles of all projects. It is a general configuration. If there is a unified modification, please modify it here.

CC = ${CCACHE_COMMAND} ${CROSS_COMPILE}gcc
CXX = ${CCACHE_COMMAND} $(CROSS_COMPILE)g++
AR = ${CROSS_COMPILE}ar
AS = ${CROSS_COMPILE}as
LD = ${CROSS_COMPILE}ld
STRIP = ${CROSS_COMPILE}strip
RANLIB = ${CROSS_COMPILE}ranlib
OBJCOPY = ${CROSS_COMPILE}objcopy
OBJDUMP = ${CROSS_COMPILE}objdump
READELF = ${CROSS_COMPILE}readelf
NM = ${CROSS_COMPILE}nm

CFLAGS = -Wall -Werror
CFLAGS += -Wno-stringop-overflow -Wno-unused-result -Wno-stringop-truncation -Wno-array-bounds
CFLAGS += -Wno-format-truncation -Wno-maybe-uninitialized -Wno-format-overflow -Wno-stringop-overread

CXXFLAGS = -Wall -Werror
CXXFLAGS += -Wno-stringop-overflow -Wno-stringop-truncation -Wno-array-bounds -Wno-stringop-overread
CXXFLAGS += -Wno-maybe-uninitialized -Wno-unused-result -Wno-format-truncation

CFLAGS_DYNAMIC = -fPIC -shared
CFLAGS_STATIC = -rcs
CFLAGS_EXEC =

ifeq (${HR_STRICT_CHECK_ENABLE},true)
	CFLAGS += -Wimplicit-fallthrough
	CXXFLAGS += -Wimplicit-fallthrough
endif

ifeq (${HR_TARGET_MODE},debug)
	CFLAGS += -g -O0
	CXXFLAGS += -g -O0
else ifeq (${HR_TARGET_MODE},release)
	CFLAGS += -O2 -s
	CXXFLAGS += -O2 -s
	CFLAGS += -fstack-protector-strong -z noexecstack -z relro -z now -D_FORTIFY_SOURCE=1
	CXXFLAGS += -fstack-protector-strong -z noexecstack -z relro -z now -D_FORTIFY_SOURCE=1
	CFLAGS_EXEC += -pie -fPIE
else
	CFLAGS += -g -O0
	CXXFLAGS += -g -O0
endif

ifeq (${J6P},y)
	CFLAGS += -DCONFIG_ARCH_HOBOT_SOC_SIGIP=y
	CXXFLAGS += -DCONFIG_ARCH_HOBOT_SOC_SIGIP=y
else ifeq (${J6E},y)
	CFLAGS += -DCONFIG_ARCH_HOBOT_SOC_SIGIE=y
	CXXFLAGS += -DCONFIG_ARCH_HOBOT_SOC_SIGIE=y
else ifeq (${J6B},y)
	CFLAGS += -DCONFIG_ARCH_HOBOT_SOC_SIGIB=y
	CXXFLAGS += -DCONFIG_ARCH_HOBOT_SOC_SIGIB=y
else
endif

LDFLAGS = -L${OUTPUT_HBROOTFS_DIR}/lib
LDFLAGS += -L${DEPLOY_ROOTFS_DEV_DIR}/usr/hobot/lib/aarch64-linux-gnu
LDFLAGS += -L${DEPLOY_ROOTFS_DEV_DIR}/usr/hobot/lib/
LDFLAGS += -L${DEPLOY_ROOTFS_DEV_DIR}/usr/lib/aarch64-linux-gnu
LDFLAGS += -L${OUTPUT_HBROOTFS_DIR}/usr/lib

LDFLAGS += -Wl,-rpath-link=${OUTPUT_HBROOTFS_DIR}/lib
LDFLAGS += -Wl,-rpath-link=${OUTPUT_HBROOTFS_DIR}/usr/lib
LDFLAGS += -Wl,-rpath-link=${DEPLOY_ROOTFS_DEV_DIR}/usr/hobot/lib/aarch64-linux-gnu
LDFLAGS += -Wl,-rpath-link=${DEPLOY_ROOTFS_DEV_DIR}/usr/hobot/lib/
LDFLAGS += -Wl,-rpath-link=${DEPLOY_ROOTFS_DEV_DIR}/usr/lib/aarch64-linux-gnu

INCS = -I${OUTPUT_HBROOTFS_DIR}/include
INCS += -I${DEPLOY_ROOTFS_DEV_DIR}/usr/hobot/include/aarch64-linux-gnu
INCS += -I${DEPLOY_ROOTFS_DEV_DIR}/usr/hobot/include
INCS += -I${DEPLOY_ROOTFS_DEV_DIR}/usr/include
INCS += -I${DEPLOY_ROOTFS_DEV_DIR}/usr/include/aarch64-linux-gnu

LIBS = -ldl -lm
# If you use the toolchain compiled by yocto later, you should comment this out
# export LD_LIBRARY_PATH=${SRC_HOST_DIR}/${TOOLCHAIN_NAME_64}/lib/x86_64-linux-gnu
ifeq ($(CC_VER_STR),gcc_9.3)
export LD_LIBRARY_PATH=${TOOLCHAIN_PATH}/lib/x86_64-linux-gnu
endif

define compile_info
	$(info ******* $(1) start print GCC parameter *******)
	$(info CFLAGS  = $(CFLAGS))
	$(info LDFLAGS =  $(LDFLAGS))
	$(info INCS    =  $(INCS))
	$(info LIBS    =  $(LIBS))
	$(info ******* $(1) end print GCC parameter *******)
endef
