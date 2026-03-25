#use ion header
#EXTRA_SRCVPATH += $(BSP_ROOT)/hardware/basesys-qnx/ion/lib
#EXTRA_SRCVPATH += $(BSP_ROOT)/hardware/basesys-qnx/ion/include
#EXTRA_SRCVPATH += $(BSP_ROOT)/hardware/basesys-qnx/ion/include/linux

EXTRA_SRCVPATH += $(BSP_ROOT)/hardware/osal/qnx
#EXTRA_SRCVPATH += $(BSP_ROOT)/hardware/osal/linux_compat

#use hbre header
EXTRA_INCVPATH += $(BSP_ROOT)/hbre/libhbmem/inc
EXTRA_INCVPATH += $(BSP_ROOT)/hbre/libhbmem/src/mem_allocator


EXTRA_SRCVPATH += $(PROJECT_ROOT)/inc

EXTRA_INCVPATH += $(BSP_ROOT)/hardware/basesys-qnx/sysfs

#for test
#$(PRODUCT_ROOT) == /home/qnx8test/workspace/wyk/j6e_qnx800_prj/bsp/src/hbre
#$(CPU_ROOT) == /home/qnx8test/workspace/wyk/j6e_qnx800_prj/bsp/src/hbre/ion_client/aarch64
#$(CPUVARDIR) == aarch64le
#QNX_HOST=/home/qnx8test/workspace/wyk/j6e_qnx800_prj/host/linux/x86_64
#QNX_TARGET=/home/qnx8test/workspace/wyk/j6e_qnx800_prj/target/qnx
#ROOT_DIR IS null
#QNX_BASE=/home/qnx8test/workspace/wyk/j6e_qnx800_prj
#$(HOME) == /home/qnx8test
#BSP_ROOT=/home/qnx8test/workspace/wyk/j6e_qnx800_prj/bsp

# EXTRA_SRCVPATH += $(BSP_ROOT)/hardware/basesys-common/libof/libfdt
# EXTRA_SRCVPATH += $(BSP_ROOT)/hardware/basesys-common/libof/src
EXTRA_INCVPATH += $(BSP_ROOT)/hardware/basesys-common/include
EXTRA_INCVPATH += $(BSP_ROOT)/hardware/basesys-common/libof/include
