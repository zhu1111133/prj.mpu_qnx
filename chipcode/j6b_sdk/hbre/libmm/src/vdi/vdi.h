/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2019 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#ifndef HB_VDI_H
#define HB_VDI_H

#include <stddef.h>
#include <stdio.h>
#include "vpuconfig.h"
#include "vputypes.h"
#define USE_ION
#include "linux/include/hobot_vpu_user.h"
#ifdef SUPPORT_SET_PRIORITY_FOR_COMMAND
#include "wave5/wave/wave5_regdefine.h"
#endif
#include "vpf_inter_data_info.h"

/************************************************************************/
/* COMMON REGISTERS                                                     */
/************************************************************************/
#define VPU_PRODUCT_NAME_REGISTER                 0x1040
#define VPU_PRODUCT_CODE_REGISTER                 0x1044

#define VPU_LOCK_BUSY_CHECK_TIMEOUT          120000
#define VPU_LOCK_BUSY_CHECK_CNT              60

// #define SUPPORT_MULTI_CORE_IN_ONE_DRIVER
#define MAX_VPU_CORE_NUM MAX_NUM_VPU_CORE

#define MAX_VPU_BUFFER_POOL 1000

#ifdef SUPPORT_SET_PRIORITY_FOR_COMMAND
#define USE_COMMAND_PRIORITY_STRATEGY          (1)
#define USE_NON_COMMAND_PRIORITY_STRATEGY      (0)
#endif

// system register write
#define VpuWriteReg( CORE, ADDR, DATA )                 vdi_write_register(CORE, ADDR, DATA)
// system register read
#define VpuReadReg( CORE, ADDR )                        vdi_read_register(CORE, ADDR)
// system memory write
#define VpuWriteMem( CORE, ADDR, DATA, LEN, ENDIAN )    vdi_write_memory(CORE, ADDR, DATA, LEN, ENDIAN)
// system memory read
#define VpuReadMem( CORE, ADDR, DATA, LEN, ENDIAN )     vdi_read_memory(CORE, ADDR, DATA, LEN, ENDIAN)

#ifdef SUPPORT_SET_PRIORITY_FOR_COMMAND
typedef struct CodecInst CodecInst;
#endif

typedef hb_vpu_drv_buffer_t vpu_buffer_t;

typedef enum {
	VDI_LITTLE_ENDIAN = 0,      /* 64bit LE */
	VDI_BIG_ENDIAN,             /* 64bit BE */
	VDI_32BIT_LITTLE_ENDIAN,
	VDI_32BIT_BIG_ENDIAN,
	/* WAVE PRODUCTS */
	VDI_128BIT_LITTLE_ENDIAN    = 16,
	VDI_128BIT_LE_BYTE_SWAP,
	VDI_128BIT_LE_WORD_SWAP,
	VDI_128BIT_LE_WORD_BYTE_SWAP,
	VDI_128BIT_LE_DWORD_SWAP,
	VDI_128BIT_LE_DWORD_BYTE_SWAP,
	VDI_128BIT_LE_DWORD_WORD_SWAP,
	VDI_128BIT_LE_DWORD_WORD_BYTE_SWAP,
	VDI_128BIT_BE_DWORD_WORD_BYTE_SWAP,
	VDI_128BIT_BE_DWORD_WORD_SWAP,
	VDI_128BIT_BE_DWORD_BYTE_SWAP,
	VDI_128BIT_BE_DWORD_SWAP,
	VDI_128BIT_BE_WORD_BYTE_SWAP,
	VDI_128BIT_BE_WORD_SWAP,
	VDI_128BIT_BE_BYTE_SWAP,
	VDI_128BIT_BIG_ENDIAN        = 31,
	VDI_ENDIAN_MAX
} EndianMode;

#define VDI_128BIT_ENDIAN_MASK      0xf

#if defined (__cplusplus)
extern "C" {
#endif
	Int32 vdi_probe(Int32 core_idx);
	Int32 vdi_init(Int32 core_idx);
	Int32 vdi_release(Int32 core_idx);	//this function may be called only at system off.

#ifdef __QNX__
	#define VPU_INSTANCE_POOL_PATH "/tmp/vpu_inst_pool_shm"
	uint64_t vdi_mmap_register_addr(uint64_t phys, uint32_t size);
	void vdi_munmap_register_addr(uint64_t virt, uint32_t size);
	uint64_t vdi_mmap_instance_pool(const char *shm_path, uint32_t size, int32_t *shm_fd);
	void vdi_munmap_instance_pool(uint64_t virt, uint32_t size, int32_t shm_fd);
	uint64_t vdi_mmap_combuf_vaddr(hb_vpu_drv_buffer_t *vdb);
	void vdi_munmap_combuf_vaddr(hb_vpu_drv_buffer_t *vdb);
#endif

	hb_vpu_instance_pool_t * vdi_get_instance_pool(Int32 core_idx);
	Int32 vdi_get_common_memory(Int32 core_idx, vpu_buffer_t *vb);
	Int32 vdi_allocate_common_memory(Int32 core_idx);
	Int32 vdi_allocate_dma_memory(Int32 core_idx, vpu_buffer_t *vb, MemTypes memTypes, Int32 inst_idx);
	uint64_t vdi_get_dma_memory_free_size(Int32 core_idx);
	Int32 vdi_attach_dma_memory(Int32 core_idx, vpu_buffer_t *vb);
	void vdi_free_dma_memory(Int32 core_idx, vpu_buffer_t *vb, MemTypes memTypes, Int32 inst_idx);
#ifdef USE_ION
	Int32 vdi_invalidate_dma_memory(Int32 core_idx,
			vpu_buffer_t * vb, Uint32 offset, Uint32 size, MemTypes memTypes, Int32 inst_idx);
	Int32 vdi_flush_dma_memory(Int32 core_idx, vpu_buffer_t * vb,
			Uint32 offset, Uint32 size, MemTypes memTypes, Int32 inst_idx);
#endif
	Int32 vdi_get_sram_memory(Int32 core_idx, vpu_buffer_t *vb);
	Int32 vdi_dettach_dma_memory(Int32 core_idx, vpu_buffer_t *vb);

#ifdef SUPPORT_MULTI_INST_INTR
	Int32 vdi_wait_interrupt(Int32 core_idx, Int32 inst_idx, Int32 timeout);
#else
	Int32 vdi_wait_interrupt(Int32 core_idx, Int32 timeout);
#endif

	Int32 vdi_wait_vpu_busy(Int32 core_idx, Int32 timeout, Uint32 addr_bit_busy_flag);
	Int32 vdi_wait_vcpu_bus_busy(Int32 core_idx, Int32 timeout, Uint32 gdi_busy_flag);
	Int32 vdi_wait_bus_busy(Int32 core_idx, Int32 timeout, Uint32 gdi_busy_flag);
	Int32 vdi_hw_reset(Int32 core_idx);

	Int32 vdi_set_clock_gate(Int32 core_idx, Int32 enable);
	Int32 vdi_get_clock_gate(Int32 core_idx);
	Int32 vdi_get_instance_num(Int32 core_idx);

	void vdi_write_register(Int32 core_idx, Uint32 addr, Uint32 data);
	Uint32 vdi_read_register(Int32 core_idx, Uint32 addr);
	void vdi_fio_write_register(Int32 core_idx, Uint32 addr, Uint32 data);
	Uint32 vdi_fio_read_register(Int32 core_idx, Uint32 addr);
	Int32 vdi_clear_memory(Int32 core_idx, PhysicalAddress addr, Int32 len, Int32 endian);
	Int32 vdi_set_memory(Int32 core_idx, PhysicalAddress addr, Int32 len, Int32 endian, Uint32 data);
	Int32 vdi_write_memory(Int32 core_idx, PhysicalAddress addr, unsigned char *data, Int32 len, Int32 endian);
	Int32 vdi_read_memory(Int32 core_idx, PhysicalAddress addr, unsigned char *data, Int32 len, Int32 endian);

	Int32 vdi_lock(Int32 core_idx);
#if !defined(USE_MUTEX_IN_KERNEL_SPACE) && !defined(USE_SHARE_SEM_BT_KERNEL_AND_USER)
	Int32 vdi_lock_check(Int32 core_idx);
#endif
	void vdi_unlock(Int32 core_idx);
	Int32 vdi_disp_lock(Int32 core_idx);
	void vdi_disp_unlock(Int32 core_idx);
	Int32 vdi_open_instance(Int32 core_idx, Int32 inst_idx, Int32 inst_prio);
	Int32 vdi_close_instance(Int32 core_idx, Int32 inst_idx);
	Int32 vdi_set_bit_firmware_to_pm(Int32 core_idx, const Uint16 *code);
	Int32 vdi_get_system_endian(Int32 core_idx);
	Int32 vdi_convert_endian(Int32 core_idx, Uint32 endian);

	Int32 vdi_allocate_instance_id(Int32 core_idx);
	Int32 vdi_free_instance_id(Int32 core_idx, Int32 inst_idx);

//#if defined(SUPPORT_SW_UART) || defined(SUPPORT_SW_UART_V2)
	Int32 vdi_get_task_num(Int32 core_idx);
//#endif
	Int32 vdi_open_poll_fd(Int32 core_idx, Int32 inst_idx, Int32 reason, Int32 *pollFd);
	Int32 vdi_close_poll_fd(Int32 core_idx, Int32 pollFd);
	Int32 vdi_signal_poll_fd(Int32 core_idx, Int32 inst_idx, Int32 reason);
	Int32 vdi_set_mc_ctx_info(Int32 core_idx, Int32 inst_idx, hb_vpu_ctx_info_t * config);
	Int32 vdi_set_mc_status(Int32 core_idx, Int32 inst_idx, hb_vpu_status_info_t * status);
	Int32 vdi_map_ion_fd(Int32 core_idx, Int32 inst_idx, hb_vpu_ion_fd_map_t * map);
	Int32 vdi_unmap_ion_fd(Int32 core_idx, hb_vpu_ion_fd_map_t * unmap);
	Int32 vdi_map_ion_phys(Int32 core_idx, Int32 inst_idx, hb_vpu_ion_phys_map_t * map);
	Int32 vdi_unmap_ion_phys(Int32 core_idx, hb_vpu_ion_phys_map_t * unmap);
	Int32 vdi_version_check(Int32 core_idx, Uint32 major, Uint32 minor);

	Int32 vdi_open_codec_node(char *name);
	Int32 vdi_codec_vpf_bind(Int32 fd, Int32 *channel_idx);
	Int32 vdi_codec_vpf_get_cfg(Int32 fd, Int32 *num_frames);
	Int32 vdi_codec_vpf_dqbuf(Int32 fd, frame_desc_t *frameinfo);
	Int32 vdi_codec_vpf_qbuf(Int32 fd, frame_desc_t *frameinfo);
	Int32 vdi_codec_vpf_querybuf(Int32 fd, struct vbuf_group_info *buffer);

#ifdef SUPPORT_SET_PRIORITY_FOR_COMMAND
	Int32 vdi_set_enc_dec_pic_fifo(Int32 core_idx, CodecInst* instance);
#endif
#if defined (__cplusplus)
}
#endif
#endif				/* HB_VDI_H */
