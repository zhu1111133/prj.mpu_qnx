/**
 * @file bpu_prio.h
 *
 * @NO{S04E02C01U}
 *
 * @ASIL{B}
 *
 * COPYRIGHT NOTICE
 * Copyright 2023 Horizon Robotics, Inc.
 * All rights reserved.
 */
#ifndef __BPU_PRIO_H__
#define __BPU_PRIO_H__
#include "bpu_core.h"

/**
 * @struct bpu_prio_node
 * Define the struct to bpu prio node
 * @NO{S04E02C01}
 *
 * @var bpu_prio_node::level
 * the bpu prio priority level
 * @var bpu_prio_node::buf_task_fifo
 * the bpu prio fifo to store data
 * @var bpu_prio_node::bpu_task_fifo_buf
 * store raw task data of the priority
 * @var bpu_prio_node::residue_bpu_task
 * store left bpu task
 * @var bpu_prio_node::left_slice_num
 * store left bpu task slice number
 * @var bpu_prio_node::buffered_time
 * the sum buffer tasks estimated process time
 */
struct bpu_prio_node {
	uint32_t level;
	osal_fifo_t buf_task_fifo;
	void *bpu_task_fifo_buf;
	/*
	 * left part task set to hw fifo, residue_bpu_task to
	 * store the head bpu_task raw task data part, if
	 * left_slice_num equal 0, mean the bpu_task has
	 * been set to hw bpu fifo down, and the bpu_task
	 * can to core run_task_fifo to wait process done
	 * if left_slice_num > 0, next sched need
	 * continue set the left part.
	 */
	struct bpu_task residue_bpu_task;
	int32_t left_slice_num;
	uint64_t buffered_time;
};

/**
 * @struct bpu_prio
 * Define the struct to bpu prio strategy
 * @NO{S04E02C01}
 *
 * @var bpu_prio::bind_core
 * the bpu prio belongs to bpu core
 * @var bpu_prio::tasklet
 * to find the high task and set to hw_tail
 * @var bpu_prio::m_lock
 * lock to protect resource
 * @var bpu_prio::spin_Lock
 * lock to protect resource
 * @var bpu_prio::no_task_comp
 * prios empty completion
 * @var bpu_prio::inited
 * if bpu prio init
 * @var bpu_prio::plug_in
 * to store bpu prio plug in for use
 * @var bpu_prio::prios
 * to store bpu prio include bpu prio nodes
 * @var bpu_prio::level_num
 * bpu prio support priority level numbers
 */
struct bpu_prio {
	struct bpu_core *bind_core;
	/* to find the high task and set to hw_tail */
	struct tasklet_struct tasklet;
	osal_timer_t delay_trig_timer;
	osal_mutex_t m_lock;
	osal_spinlock_t spin_lock;
	osal_spinlock_t seq_spin_lock;
	osal_complete_t no_task_comp;
	uint16_t inited;
	uint16_t plug_in;
	struct bpu_prio_node *prios;
	uint32_t level_num;
};

struct bpu_prio *bpu_prio_init(struct bpu_core *core, uint32_t levels);
void bpu_prio_exit(struct bpu_prio *prio);
int32_t bpu_prio_in(struct bpu_prio *prio, const struct bpu_task *bpu_task);
void bpu_prio_trig_out(struct bpu_prio *prio);
void bpu_prio_delay_trig_out(struct bpu_prio *prio, uint32_t ms);
bool bpu_prio_is_plug_in(const struct bpu_prio *prio);
void bpu_prio_plug_in(struct bpu_prio *prio);
void bpu_prio_plug_out(struct bpu_prio *prio);
int32_t bpu_prio_wait_empty(struct bpu_prio *prio, int32_t jiffes);
uint32_t bpu_prio_left_task_num(struct bpu_prio *prio);
int32_t bpu_prio_task_cancel(struct bpu_prio *prio, struct bpu_task *task);

#endif //__BPU_PRIO_H__
