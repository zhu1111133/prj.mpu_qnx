/*
 * COPYRIGHT NOTICE
 * Copyright (C) 2023-2024 Horizon Robotics, Inc.
 * All rights reserved.
 *
 */
#ifndef __BPU_STL_H__
#define __BPU_STL_H__

#include "bpu_stl_common.h"

#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
#include "bpu_nash_p.h"
#elif defined(CONFIG_ARCH_HOBOT_SOC_SIGIB)
#include "bpu_nash_b.h"
#else
#include "bpu_nash_m.h"
#endif

#define BPU_FUSA_REG_STATUS(_role, _type)      bpu_fusa_reg((_role), 0x0, (_type))
#define BPU_FUSA_REG_MASK(_role, _type)        bpu_fusa_reg((_role), 0x4, (_type))
#define BPU_FUSA_REG_SETMASK(_role, _type)     bpu_fusa_reg((_role), 0x8, (_type))
#define BPU_FUSA_REG_UNMASK(_role, _type)     bpu_fusa_reg((_role), 0xc, (_type))
#define BPU_FUSA_REG_INJECT(_role, _type)      bpu_fusa_reg((_role), 0x10, (_type))

#define BPU_EXCEP_REG_STATUS(_role, _type)      bpu_excep_reg((_role), 0x0, (_type))
#define BPU_EXCEP_REG_MASK(_role, _type)        bpu_excep_reg((_role), 0x4, (_type))
#define BPU_EXCEP_REG_SETMASK(_role, _type)     bpu_excep_reg((_role), 0x8, (_type))
#define BPU_EXCEP_REG_UNMASK(_role, _type)     bpu_excep_reg((_role), 0xc, (_type))
#define BPU_EXCEP_REG_INJECT(_role, _type)      bpu_excep_reg((_role), 0x10, (_type))

#endif
