/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2019 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#ifndef HB_JDI_H
#define HB_JDI_H

#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include "jpuconfig.h"
#include "vputypes.h"
#define JDI_USE_ION
#include "vdi/vdi.h"
#include "linux/include/hobot_jpu_user.h"

#define MAX_JPU_BUFFER_POOL (1000)

// system register write with instance index
#define JpuWriteInstReg( CORE, INST_IDX, ADDR, DATA )  \
	jdi_write_register(CORE, (uint64_t)(INST_IDX*NPT_REG_SIZE)+ADDR, DATA)
// system register read with instance index
#define JpuReadInstReg( CORE, INST_IDX, ADDR )  \
	jdi_read_register(CORE, ((uint64_t)INST_IDX*NPT_REG_SIZE)+ADDR)

// system register write
#define JpuWriteReg( CORE, ADDR, DATA )  jdi_write_register(CORE, ADDR, DATA)
// system register read
#define JpuReadReg( CORE, ADDR )  jdi_read_register(CORE, ADDR)
// system memory write
#define JpuWriteMem( CORE, ADDR, DATA, LEN, ENDIAN )  jdi_write_memory(CORE, ADDR, DATA, LEN, ENDIAN)
// system memory read
#define JpuReadMem( CORE, ADDR, DATA, LEN, ENDIAN )  jdi_read_memory(CORE, ADDR, DATA, LEN, ENDIAN)

typedef vpu_buffer_t jpu_buffer_t;

typedef enum {
	JDI_LITTLE_ENDIAN = 0,
	JDI_BIG_ENDIAN,
	JDI_32BIT_LITTLE_ENDIAN,
	JDI_32BIT_BIG_ENDIAN,
} JdiEndianMode;

typedef enum {
	JDI_LOG_CMD_PICRUN = 0,
	JDI_LOG_CMD_INIT = 1,
	JDI_LOG_CMD_RESET = 2,
	JDI_LOG_CMD_PAUSE_INST_CTRL = 3,
	JDI_LOG_CMD_MAX
} jdi_log_cmd;

#if defined (__cplusplus)
extern "C" {
#endif
	Int32 jdi_probe(Int32 core_idx);
/* @brief It returns the number of task using JDI.
 */
	Int32 jdi_get_task_num(Int32 core_idx);
	Int32 jdi_init(Int32 core_idx);
	Int32 jdi_release(Int32 core_idx);	//this function may be called only at system off.

#ifdef __QNX__
	#define JPU_INSTANCE_POOL_PATH "/tmp/jpu_inst_pool_shm"
	uint64_t jdi_mmap_register_addr(uint64_t phys, uint32_t size);
	void jdi_munmap_register_addr(uint64_t virt, uint32_t size);
	uint64_t jdi_mmap_instance_pool(const char *shm_path, uint32_t size, int32_t *shm_fd);
	void jdi_munmap_instance_pool(uint64_t virt, uint32_t size, int32_t shm_fd);
#endif

	hb_jpu_drv_instance_pool_t *jdi_get_instance_pool(Int32 core_idx);
	Int32 jdi_allocate_dma_memory(Int32 core_idx, jpu_buffer_t * vb, MemTypes memTypes, Int32 inst_idx);
	void jdi_free_dma_memory(Int32 core_idx, jpu_buffer_t * vb);
#ifdef USE_ION
	Int32 jdi_invalidate_dma_memory(Int32 core_idx, jpu_buffer_t *vb, Uint32 offset, Uint32 size);
	Int32 jdi_flush_dma_memory(Int32 core_idx, jpu_buffer_t * vb, Uint32 offset, Uint32 size);
#endif
	Int32 jdi_wait_interrupt(Int32 core_idx, Int32 timeout, Uint32 addr_int_reason, Int32 inst_idx);
	Int32 jdi_hw_reset(Int32 core_idx);
	Int32 jdi_wait_inst_ctrl_busy(Int32 core_idx, Int32 timeout, Uint32 addr_flag_reg, Uint32 flag);
	Int32 jdi_set_clock_gate(Int32 core_idx, Int32 enable);
	Int32 jdi_get_clock_gate(Int32 core_idx);

	Int32 jdi_open_instance(Int32 core_idx, Int32 inst_idx);
	Int32 jdi_close_instance(Int32 core_idx, Int32 inst_idx);
	Int32 jdi_get_instance_num(Int32 core_idx);

	void jdi_write_register(Int32 core_idx, Uint64 addr, Uint32 data);
	Uint64 jdi_read_register(Int32 core_idx, Uint64 addr);

	Int32 jdi_write_memory(Int32 core_idx, Uint64 addr, Uint8 *data, Int32 len, Int32 endian);
	Int32 jdi_read_memory(Int32 core_idx, Uint64 addr, Uint8 *data, Int32 len, Int32 endian);

	Int32 jdi_allocate_instance_id(Int32 core_idx);
	Int32 jdi_release_instance_id(Int32 core_idx, Int32 inst_idx);
	Int32 jdi_openPollFd(Int32 core_idx, Int32 inst_idx, Int32 reason, Int32 *pollFd);
	Int32 jdi_closePollFd(Int32 core_idx, Int32 pollFd);
	Int32 jdi_signalPollFd(Int32 core_idx, Int32 inst_idx, Int32 reason);
	Int32 jdi_set_mc_ctx_info(Int32 core_idx, Int32 inst_idx, hb_jpu_ctx_info_t * config);
	Int32 jdi_set_mc_status(Int32 core_idx, Int32 inst_idx, hb_jpu_status_info_t * status);
	Int32 jdi_map_ion_fd(Int32 core_idx, Int32 inst_idx, hb_jpu_ion_fd_map_t * map);
	Int32 jdi_unmap_ion_fd(Int32 core_idx, hb_jpu_ion_fd_map_t * unmap);
	Int32 jdi_map_ion_phys(Int32 core_idx, Int32 inst_idx, hb_jpu_ion_phys_map_t * map);
	Int32 jdi_unmap_ion_phys(Int32 core_idx, hb_jpu_ion_phys_map_t * unmap);

	Int32 jdi_lock(Int32 core_idx);
	void jdi_unlock(Int32 core_idx);
	void jdi_log(Int32 core_idx, Int32 cmd, Int32 step, Int32 inst);
	Int32 jdi_version_check(Int32 core_idx, Uint32 major, Uint32 minor);

#if defined (__cplusplus)
}
#endif
#endif				/* HB_JDI_H */
