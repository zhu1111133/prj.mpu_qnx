/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2021-2023 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/

#ifndef HB_IPC_CFG__H
#define HB_IPC_CFG__H

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

#include "hb_ipc_interface.h"

#define NUM_TEST_INSTANCE	(64)
#define NUM_TEST_CUSTOM		(32)
#define NUM_TEST_CHAN		(32)
#define NUM_TEST_POOL		(32)

extern void ipc_test_handler(uint8_t *userdata, int32_t instance, int32_t chan_id,
			     uint8_t *buf, uint64_t size);
extern struct ipc_pool_info poolcfg0[NUM_TEST_POOL];
extern struct ipc_channel_info chancfg0[NUM_TEST_CHAN];
extern struct ipc_instance_cfg usercfg[NUM_TEST_INSTANCE];

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /*HB_IPC_CFG__H*/
