obj-y += l2_fchm_cmn_define.o
obj-y += l2_fchm_video_define.o
obj-y += l2_fchm_vdsp_define.o
obj-y += l2_fchm_media_bot_define.o
obj-y += l2_fchm_media_top_define.o
obj-y += l2_fchm_peri_define.o
obj-y += l2_fchm_hsi_define.o
obj-y += l2_fchm_gpu_define.o
obj-y += l2_fchm_ddr2_define.o
obj-y += l2_fchm_ddr1_define.o
obj-y += l2_fchm_ddr0_define.o
obj-y += l2_fchm_cpe_ad_define.o
obj-y += l2_fchm_cpe_cabin_define.o
obj-y += l2_fchm_cpe_lite_define.o
obj-y += l2_fchm_cam_define.o
obj-y += l2_fchm_bpu_define.o
obj-y += l2_fchm_bpu_hyp_define.o
obj-y += l2_fchm_bpu_vm1_define.o
obj-y += l2_fchm_bpu_vm0_define.o
obj-y += l2_fchm_bpu_pwr_define.o
obj-y += l2_fchm_cpu_mp4_define.o
obj-y += l2_fchm_cpu_mp2_define.o

all: FORCE
	make -C ${OUTPUT_BUILD_DIR}/kernel M=$(PWD) modules

clean:
	make -C ${OUTPUT_BUILD_DIR}/kernel M=$(PWD) clean

FORCE:
