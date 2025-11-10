/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright (c) 2019 - 2023 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/
#ifndef HOBOT_VPU_CTL_H
#define HOBOT_VPU_CTL_H

#ifdef __linux__
#include <linux/types.h>
#else
#include "linux_compat/types.h"
#endif

int32_t hb_vpu_hw_reset(int32_t hw_idx);
#ifdef __QNX__
int32_t hb_vpu_register_client(int32_t tgid);
int32_t hb_vpu_unregister_client(int32_t tgid);
int32_t hb_vpu_set_all_client_exit(void);
#endif

#endif /*HOBOT_VPU_CTL_H*/
