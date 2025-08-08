
ccflags-y += -I${srctree}/include/ -I${srctree}/../hobot-drivers/kernel-dts/include/
reset_j6x-y	:= reset-j6x.o reset-j6x-entry.o reset-j6x-rbtree.o
reset_j6x_path	:= $(dir $(abspath $(lastword $(MAKEFILE_LIST))))
reset_j6x-y	+= $(notdir $(patsubst %.c,%.o, $(wildcard $(reset_j6x_path)/*region.c)))
obj-$(CONFIG_RESET_J6X)	+= reset_j6x.o
