/*
 * COPYRIGHT NOTICE
 * Copyright (C) 2023-2024 Horizon Robotics, Inc.
 * All rights reserved.
 *
 */
#ifndef __BPU_STL_COMMON_H__
#define __BPU_STL_COMMON_H__

/**
 * @enum bpu_fusa_role
 * @NO{S04E02C02}
 *
 * @var ROLE_HP
 * the hypervisor role
 * @var ROLE_0
 * the vm0 role
 * @var ROLE_1
 * the vm1 role
 */
typedef enum bpu_fusa_role {
       ROLE_HP = 0,
#ifndef CONFIG_ARCH_HOBOT_SOC_SIGIB
       ROLE_0,
       ROLE_1,
#endif
       ROLE_NUM
} bpu_fusa_role_t;

#endif /* __BPU_STL_COMMON_H__ */
