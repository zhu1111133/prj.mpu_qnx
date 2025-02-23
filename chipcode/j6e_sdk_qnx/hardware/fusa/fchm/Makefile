obj-y		+= l2_fchm_driver.o
obj-y		+= l1_fchm_driver.o
obj-y		+= load_fchm.o

all: FORCE
	make -C ${OUTPUT_BUILD_DIR}/kernel M=$(PWD) modules

clean:
	make -C ${OUTPUT_BUILD_DIR}/kernel M=$(PWD) clean

FORCE:
