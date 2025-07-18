obj-$(CONFIG_ARCH_HOBOT_SOC_SIGIE) += j6e/
obj-$(CONFIG_ARCH_HOBOT_SOC_SIGIP) += j6p/

all: FORCE
	make -C ${OUTPUT_BUILD_DIR}/kernel M=$(PWD) modules

clean:
	make -C ${OUTPUT_BUILD_DIR}/kernel M=$(PWD) clean

FORCE:
