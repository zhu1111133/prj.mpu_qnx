obj-$(CONFIG_HOBOT_DIAG_FUSA)      += diag_error_table.o
obj-$(CONFIG_HOBOT_DIAG_FUSA)      += diag_communication.o
obj-$(CONFIG_HOBOT_DIAG_FUSA)	   += diag.o
obj-$(CONFIG_HOBOT_DIAG_FUSA) 	   += diag_dev.o

all: FORCE
	echo $(CONFIG_HOBOT_DIAG_FUSA)
	make -C ${OUTPUT_BUILD_DIR}/kernel M=$(PWD) modules

clean:
	make -C ${OUTPUT_BUILD_DIR}/kernel M=$(PWD) clean

FORCE:
