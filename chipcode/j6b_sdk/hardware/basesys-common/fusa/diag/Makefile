obj-y      += diag_error_table.o
obj-y      += diag_communication.o
obj-y	   += diag.o
obj-y 	   += diag_dev.o
obj-y      += fchm_err_define/

all: FORCE
	make -C ${OUTPUT_BUILD_DIR}/kernel M=$(PWD) modules

clean:
	make -C ${OUTPUT_BUILD_DIR}/kernel M=$(PWD) clean

FORCE:
