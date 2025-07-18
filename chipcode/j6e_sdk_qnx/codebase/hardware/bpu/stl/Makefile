ifneq ($(CONFIG_BPU_STL),)
ifeq ($(CONFIG_J5P_BPU),y)
obj-$(CONFIG_BPU_STL)	+= bayes/bpu_stl.o
endif

ifeq ($(CONFIG_J6_BPU),y)
obj-$(CONFIG_BPU_STL)	+= nash/bpu_stl.o
endif

all: FORCE
	make -C ${OUTPUT_BUILD_DIR}/kernel M=$(PWD) modules

clean:
	make -C ${OUTPUT_BUILD_DIR}/kernel M=$(PWD) clean

FORCE:
else
include Makefile.qnx
endif
