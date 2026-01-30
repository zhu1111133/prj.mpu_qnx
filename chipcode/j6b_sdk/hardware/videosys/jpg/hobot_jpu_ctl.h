/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright (c) 2019 - 2023 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/
#ifndef HOBOT_JPU_CTL_H
#define HOBOT_JPU_CTL_H

#ifdef __linux__
#include <linux/types.h>
#else
#include "linux_compat/types.h"
#endif

int32_t hb_jpu_hw_reset(int32_t hw_idx);

#ifdef __QNX__
int32_t hb_jpu_register_client(int32_t tgid);
int32_t hb_jpu_unregister_client(int32_t tgid);
int32_t hb_jpu_set_all_client_exit(void);
#endif

#endif /*HOBOT_JPU_CTL_H*/
