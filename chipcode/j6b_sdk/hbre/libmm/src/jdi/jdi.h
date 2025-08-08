/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2019 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#ifndef HB_LINUX_JDI_H
#define HB_LINUX_JDI_H

#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include "jpuconfig.h"
#include "vputypes.h"
#define JDI_USE_ION
#include "vdi/vdi.h"
#if defined(__linux__)
#include "linux/include/hobot_jpu_user.h"
#else
#include "qnx/include/hobot_jpu_user.h"
#endif

#define MAX_JPU_BUFFER_POOL (1000)

// system register write with instance index
#define JpuWriteInstReg( INST_IDX, ADDR, DATA )  \
	jdi_write_register(((uint64_t)INST_IDX*NPT_REG_SIZE)+ADDR, DATA)

// system register read with instance index
#define JpuReadInstReg( INST_IDX, ADDR )  \
	jdi_read_register(((uint64_t)INST_IDX*NPT_REG_SIZE)+ADDR)

// system register write
#define JpuWriteReg( ADDR, DATA )  jdi_write_register(ADDR, DATA)

// system register read
#define JpuReadReg( ADDR )  jdi_read_register(ADDR)

// system memory write
#define JpuWriteMem( ADDR, DATA, LEN, ENDIAN )  \
	jdi_write_memory(ADDR, DATA, LEN, ENDIAN)
// system memory read
#define JpuReadMem( ADDR, DATA, LEN, ENDIAN )  \
	jdi_read_memory(ADDR, DATA, LEN, ENDIAN)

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
	Int32 jdi_probe();
/* @brief It returns the number of task using JDI.
 */
	Int32 jdi_get_task_num();
	Int32 jdi_init();
	Int32 jdi_release();	//this function may be called only at system off.
	hb_jpu_drv_instance_pool_t *jdi_get_instance_pool();
	Int32 jdi_allocate_dma_memory(jpu_buffer_t * vb, MemTypes memTypes, Int32 inst_idx);
	void jdi_free_dma_memory(jpu_buffer_t *vb, Int32 inst_idx);
#ifdef USE_ION
	Int32 jdi_invalidate_dma_memory(jpu_buffer_t *vb, Uint32 offset, Uint32 size);
	Int32 jdi_flush_dma_memory(jpu_buffer_t * vb, Uint32 offset, Uint32 size);
#endif
	Int32 jdi_wait_interrupt(Int32 timeout, Uint32 addr_int_reason, Int32 inst_idx);
	Int32 jdi_hw_reset();
	Int32 jdi_wait_inst_ctrl_busy(Int32 timeout, Uint32 addr_flag_reg, Uint32 flag);
	Int32 jdi_set_clock_gate(Int32 enable);
	Int32 jdi_get_clock_gate();

	Int32 jdi_open_instance(Int32 inst_idx);
	Int32 jdi_close_instance(Int32 inst_idx);
	Int32 jdi_get_instance_num();

	void jdi_write_register(Uint64 addr, Uint32 data);
	Uint64 jdi_read_register(Uint64 addr);

	Int32 jdi_write_memory(Uint64 addr, Uint8 *data, Int32 len, Int32 endian);
	Int32 jdi_read_memory(Uint64 addr, Uint8 *data, Int32 len, Int32 endian);

	Int32 jdi_allocate_instance_id(void);
	Int32 jdi_release_instance_id(Int32 inst_idx);
	Int32 jdi_openPollFd(Int32 inst_idx, Int32 reason, Int32 *pollFd);
	Int32 jdi_closePollFd(Int32 pollFd);
	Int32 jdi_signalPollFd(Int32 inst_idx, Int32 reason);
	Int32 jdi_set_mc_ctx_info(Int32 inst_idx, hb_jpu_ctx_info_t * config);
	Int32 jdi_set_mc_status(Int32 inst_idx, hb_jpu_status_info_t * status);
	Int32 jdi_map_ion_fd(Int32 inst_idx, hb_jpu_ion_fd_map_t * map);
	Int32 jdi_unmap_ion_fd(hb_jpu_ion_fd_map_t * unmap);
	Int32 jdi_map_ion_phys(Int32 inst_idx, hb_jpu_ion_phys_map_t * map);
	Int32 jdi_unmap_ion_phys(hb_jpu_ion_phys_map_t * unmap);

	Int32 jdi_lock(void);
	void jdi_unlock(void);
	void jdi_log(Int32 cmd, Int32 step, Int32 inst);
	Int32 jdi_version_check(Uint32 major, Uint32 minor);

#if defined (__cplusplus)
}
#endif
#endif				/* HB_LINUX_JDI_H */
