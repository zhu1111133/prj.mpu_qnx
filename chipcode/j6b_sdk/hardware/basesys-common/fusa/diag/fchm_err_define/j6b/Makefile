obj-y += l2_fchm_noc_define.o
obj-y += l2_fchm_bpu_sys_define.o
obj-y += l2_fchm_bpu_top_define.o
obj-y += l2_fchm_cpe_define.o
obj-y += l2_fchm_cam_define.o
obj-y += l2_fchm_peri_define.o
obj-y += l2_fchm_vdsp_define.o
obj-y += l2_fchm_cpu_mp4_define.o


all: FORCE
	make -C ${OUTPUT_BUILD_DIR}/kernel M=$(PWD) modules

clean:
	make -C ${OUTPUT_BUILD_DIR}/kernel M=$(PWD) clean

FORCE:
