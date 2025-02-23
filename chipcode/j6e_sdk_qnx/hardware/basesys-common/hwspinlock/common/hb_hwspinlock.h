/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2022-2024, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 *************************************************************************/

/**
 * @file hb_hwspinlock.h
 *
 * @NO{S17E09C04I}
 * @ASIL{B}
 */

#ifndef HB_HWSPINLOCK_H
#define HB_HWSPINLOCK_H

#if defined __cplusplus
extern "C" {
#endif

/**
 * Caution: In raw mode, User must protect the routine of getting hardware lock with mutex
 * or spinlock to avoid dead-lock, that will let user can do some time-consuming
 * or sleepable operations under the hardware lock.
 */

/**
 * @enum lock_flag_e
 * Define the descriptor of lock flags.
 * @NO{S17E09C04}
 */
enum lock_flag_e
{
	SWLOCK_MODE = 0, /**< swlock mode*/
	RAW_MODE,        /**< raw mode*/
	MAX_MODE         /**< support mode max number*/
};

/**
 * Caution:
 * BPU Hwspinlock Map:
 *     BPU<-->BPU
 * |-----------------|
 * 0                 15
 *
 * CPU Hwspinlock Map:
 *     CPU<-->MCU        CPU<-->VDSP       CPU<-->BPU        BPU<-->VDSP
 * |-----------------|-----------------|-----------------|-----------------|
 * 128               144               160               176               191
 */

/**
 * @enum bpu_ins0_lock_id_e
 * Define the descriptor of bpu instance 0 lock id.
 * @NO{S17E09C04}
 */
enum bpu_ins0_lock_id_e
{
	BPU_INS0_LOCK0 = 0, /**< bpu hwspinlock instance 0 lock 0*/
	BPU_INS0_LOCK1,     /**< bpu hwspinlock instance 0 lock 1*/
	BPU_INS0_LOCK2,     /**< bpu hwspinlock instance 0 lock 2*/
	BPU_INS0_LOCK3,     /**< bpu hwspinlock instance 0 lock 3*/
	BPU_INS0_LOCK4,     /**< bpu hwspinlock instance 0 lock 4*/
	BPU_INS0_LOCK5,     /**< bpu hwspinlock instance 0 lock 5*/
	BPU_INS0_LOCK6,     /**< bpu hwspinlock instance 0 lock 6*/
	BPU_INS0_LOCK7,     /**< bpu hwspinlock instance 0 lock 7*/
	BPU_INS0_LOCK8,     /**< bpu hwspinlock instance 0 lock 8*/
	BPU_INS0_LOCK9,     /**< bpu hwspinlock instance 0 lock 9*/
	BPU_INS0_LOCK10,    /**< bpu hwspinlock instance 0 lock 10*/
	BPU_INS0_LOCK11,    /**< bpu hwspinlock instance 0 lock 11*/
	BPU_INS0_LOCK12,    /**< bpu hwspinlock instance 0 lock 12*/
	BPU_INS0_LOCK13,    /**< bpu hwspinlock instance 0 lock 13*/
	BPU_INS0_LOCK14,    /**< bpu hwspinlock instance 0 lock 14*/
	BPU_INS0_LOCK15,    /**< bpu hwspinlock instance 0 lock 15*/
};

/**
 * @enum cpu_ins0_lock_id_e
 * Define the descriptor of cpu instance 0 lock id.
 * @NO{S17E09C04}
 */
enum cpu_ins0_lock_id_e
{
	CPU_INS0_LOCK0 = 128, /**< cpu hwspinlock instance 0 lock 0*/
	CPU_INS0_LOCK1,       /**< cpu hwspinlock instance 0 lock 1*/
	CPU_INS0_LOCK2,       /**< cpu hwspinlock instance 0 lock 2*/
	CPU_INS0_LOCK3,       /**< cpu hwspinlock instance 0 lock 3*/
	CPU_INS0_LOCK4,       /**< cpu hwspinlock instance 0 lock 4*/
	CPU_INS0_LOCK5,       /**< cpu hwspinlock instance 0 lock 5*/
	CPU_INS0_LOCK6,       /**< cpu hwspinlock instance 0 lock 6*/
	CPU_INS0_LOCK7,       /**< cpu hwspinlock instance 0 lock 7*/
	CPU_INS0_LOCK8,       /**< cpu hwspinlock instance 0 lock 8*/
	CPU_INS0_LOCK9,       /**< cpu hwspinlock instance 0 lock 9*/
	CPU_INS0_LOCK10,      /**< cpu hwspinlock instance 0 lock 10*/
	CPU_INS0_LOCK11,      /**< cpu hwspinlock instance 0 lock 11*/
	CPU_INS0_LOCK12,      /**< cpu hwspinlock instance 0 lock 12*/
	CPU_INS0_LOCK13,      /**< cpu hwspinlock instance 0 lock 13*/
	CPU_INS0_LOCK14,      /**< cpu hwspinlock instance 0 lock 14*/
	CPU_INS0_LOCK15,      /**< cpu hwspinlock instance 0 lock 15*/
	CPU_INS0_LOCK16,      /**< cpu hwspinlock instance 0 lock 16*/
	CPU_INS0_LOCK17,      /**< cpu hwspinlock instance 0 lock 17*/
	CPU_INS0_LOCK18,      /**< cpu hwspinlock instance 0 lock 18*/
	CPU_INS0_LOCK19,      /**< cpu hwspinlock instance 0 lock 19*/
	CPU_INS0_LOCK20,      /**< cpu hwspinlock instance 0 lock 20*/
	CPU_INS0_LOCK21,      /**< cpu hwspinlock instance 0 lock 21*/
	CPU_INS0_LOCK22,      /**< cpu hwspinlock instance 0 lock 22*/
	CPU_INS0_LOCK23,      /**< cpu hwspinlock instance 0 lock 23*/
	CPU_INS0_LOCK24,      /**< cpu hwspinlock instance 0 lock 24*/
	CPU_INS0_LOCK25,      /**< cpu hwspinlock instance 0 lock 25*/
	CPU_INS0_LOCK26,      /**< cpu hwspinlock instance 0 lock 26*/
	CPU_INS0_LOCK27,      /**< cpu hwspinlock instance 0 lock 27*/
	CPU_INS0_LOCK28,      /**< cpu hwspinlock instance 0 lock 28*/
	CPU_INS0_LOCK29,      /**< cpu hwspinlock instance 0 lock 29*/
	CPU_INS0_LOCK30,      /**< cpu hwspinlock instance 0 lock 30*/
	CPU_INS0_LOCK31,      /**< cpu hwspinlock instance 0 lock 31*/
};

/**
 * @enum cpu_ins1_lock_id_e
 * Define the descriptor of cpu instance 1 lock id.
 * @NO{S17E09C04}
 */
enum cpu_ins1_lock_id_e
{
	CPU_INS1_LOCK0 = 160, /**< cpu hwspinlock instance 1 lock 0*/
	CPU_INS1_LOCK1,       /**< cpu hwspinlock instance 1 lock 1*/
	CPU_INS1_LOCK2,       /**< cpu hwspinlock instance 1 lock 2*/
	CPU_INS1_LOCK3,       /**< cpu hwspinlock instance 1 lock 3*/
	CPU_INS1_LOCK4,       /**< cpu hwspinlock instance 1 lock 4*/
	CPU_INS1_LOCK5,       /**< cpu hwspinlock instance 1 lock 5*/
	CPU_INS1_LOCK6,       /**< cpu hwspinlock instance 1 lock 6*/
	CPU_INS1_LOCK7,       /**< cpu hwspinlock instance 1 lock 7*/
	CPU_INS1_LOCK8,       /**< cpu hwspinlock instance 1 lock 8*/
	CPU_INS1_LOCK9,       /**< cpu hwspinlock instance 1 lock 9*/
	CPU_INS1_LOCK10,      /**< cpu hwspinlock instance 1 lock 10*/
	CPU_INS1_LOCK11,      /**< cpu hwspinlock instance 1 lock 11*/
	CPU_INS1_LOCK12,      /**< cpu hwspinlock instance 1 lock 12*/
	CPU_INS1_LOCK13,      /**< cpu hwspinlock instance 1 lock 13*/
	CPU_INS1_LOCK14,      /**< cpu hwspinlock instance 1 lock 14*/
	CPU_INS1_LOCK15,      /**< cpu hwspinlock instance 1 lock 15*/
	CPU_INS1_LOCK16,      /**< cpu hwspinlock instance 1 lock 16*/
	CPU_INS1_LOCK17,      /**< cpu hwspinlock instance 1 lock 17*/
	CPU_INS1_LOCK18,      /**< cpu hwspinlock instance 1 lock 18*/
	CPU_INS1_LOCK19,      /**< cpu hwspinlock instance 1 lock 19*/
	CPU_INS1_LOCK20,      /**< cpu hwspinlock instance 1 lock 20*/
	CPU_INS1_LOCK21,      /**< cpu hwspinlock instance 1 lock 21*/
	CPU_INS1_LOCK22,      /**< cpu hwspinlock instance 1 lock 22*/
	CPU_INS1_LOCK23,      /**< cpu hwspinlock instance 1 lock 23*/
	CPU_INS1_LOCK24,      /**< cpu hwspinlock instance 1 lock 24*/
	CPU_INS1_LOCK25,      /**< cpu hwspinlock instance 1 lock 25*/
	CPU_INS1_LOCK26,      /**< cpu hwspinlock instance 1 lock 26*/
	CPU_INS1_LOCK27,      /**< cpu hwspinlock instance 1 lock 27*/
	CPU_INS1_LOCK28,      /**< cpu hwspinlock instance 1 lock 28*/
	CPU_INS1_LOCK29,      /**< cpu hwspinlock instance 1 lock 29*/
	CPU_INS1_LOCK30,      /**< cpu hwspinlock instance 1 lock 30*/
	CPU_INS1_LOCK31,      /**< cpu hwspinlock instance 1 lock 31*/
};

/**
 * @NO{S17E09C04I}
 * @brief get lock from the hobot hardware spinlock.
 *
 * @param[in] lock_id: lock id
 * @param[in] timeout: wait time for lock, uint: millisecond
 * @param[in] flags: lock flags
 * @param[out] None
 *
 * @retval "0": lock success
 * @retval "<0": lock failed
 *
 * @data_read None
 * @data_updated None
 *
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t hb_hwspinlock_lock(uint32_t lock_id, uint32_t timeout, uint32_t flags);

/**
 * @NO{S17E09C04I}
 * @brief free lock from the hobot hardware spinlock.
 *
 * @param[in] lock_id: lock id
 * @param[in] flags: lock flags
 * @param[out] None
 *
 * @retval "0": unlock success
 * @retval "<0": unlock failed
 *
 * @data_read None
 * @data_updated None
 *
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t hb_hwspinlock_unlock(uint32_t lock_id);

/**
 * @NO{S17E09C04I}
 * @brief hwspinlock init, This function is not thread-safe, must complete all spinlock unlock operations before use
 *
 * @param[in] None
 * @param[out] None
 *
 * @retval "0": init success
 * @retval "<0": init failed
 *
 * @data_read None
 * @data_updated None
 *
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t hb_hwspinlock_init();

/**
 * @NO{S17E09C04I}
 * @brief hwspinlock deinit,  This function is not thread-safe, must complete all spinlock unlock operations before use
 *
 * @param[in] None
 * @param[out] None
 *
 * @retval "0": deinit success
 * @retval "<0": deinit failed
 *
 * @data_read None
 * @data_updated None
 *
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t hb_hwspinlock_deinit();

/**
 * @ASIL{B}
 * @brief reset specific lock by lock id, multithreading is not supported.
 *
 * @param[in] lock_id: lock id
 * @param[out] None
 *
 * @retval "0": success
 * @retval "!0": failure
 *
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t hb_hwspinlock_reset(uint32_t lock_id);

#if defined __cplusplus
}
#endif

#endif /* HB_HWSPINLOCK_H */
