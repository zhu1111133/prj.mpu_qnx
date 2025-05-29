/*
 * COPYRIGHT NOTICE
 * Copyright (C) 2023-2024 Horizon Robotics, Inc.
 * All rights reserved.
 *
 */
#ifndef __BPU_STL_H__
#define __BPU_STL_H__

#define BPU_FUSA_PASSWORD                       (0x42335541U)
#define REG_BPU_SYS_INVALID_OFFSET              (0xFFFFFFFFu)

#define REG_BPU_SYS_REG_FUSA_PASSWORD                 (0x0FFCU)

/* vm only */
#define REG_BPU_SYS_REG_AAE0_FUSA_STATUS          (0x0000)
#define REG_BPU_SYS_REG_AAE0_FUSA_MASK            (0x0004)
#define REG_BPU_SYS_REG_AAE0_FUSA_SETMASK         (0x0008)
#define REG_BPU_SYS_REG_AAE0_FUSA_UNMASK          (0x000C)
#define REG_BPU_SYS_REG_AAE0_FUSA_FAULT_INJ       (0x0010)
#define REG_BPU_SYS_REG_ACU_FUSA_STATUS          (0x0014)
#define REG_BPU_SYS_REG_ACU_FUSA_MASK            (0x0018)
#define REG_BPU_SYS_REG_ACU_FUSA_SETMASK         (0x001C)
#define REG_BPU_SYS_REG_ACU_FUSA_UNMASK          (0x0020)
#define REG_BPU_SYS_REG_ACU_FUSA_FAULT_INJ       (0x0024)
/* hypervisor and vm */
//coverity[misra_c_2012_rule_5_4_violation:SUPPRESS], ## violation reason SYSSW_V_5.4_01
#define REG_BPU_SYS_REG_APM_SPU0_FUSA_STATUS     (0x0028)
#define REG_BPU_SYS_REG_APM_SPU0_FUSA_MASK       (0x002C)
#define REG_BPU_SYS_REG_APM_SPU0_FUSA_SETMASK    (0x0030)
#define REG_BPU_SYS_REG_APM_SPU0_FUSA_UNMASK     (0x0034)
#define REG_BPU_SYS_REG_APM_SPU0_FUSA_FAULT_INJ  (0x0038)
//coverity[misra_c_2012_rule_5_4_violation:SUPPRESS], ## violation reason SYSSW_V_5.4_01
#define REG_BPU_SYS_REG_APM_SPU1_FUSA_STATUS     (0x003C)
#define REG_BPU_SYS_REG_APM_SPU1_FUSA_MASK       (0x0040)
#define REG_BPU_SYS_REG_APM_SPU1_FUSA_SETMASK    (0x0044)
#define REG_BPU_SYS_REG_APM_SPU1_FUSA_UNMASK     (0x0048)
#define REG_BPU_SYS_REG_APM_SPU1_FUSA_FAULT_INJ  (0x004C)
//coverity[misra_c_2012_rule_5_4_violation:SUPPRESS], ## violation reason SYSSW_V_5.4_01
#define REG_BPU_SYS_REG_APM_SPU2_FUSA_STATUS     (0x0050)
#define REG_BPU_SYS_REG_APM_SPU2_FUSA_MASK       (0x0054)
#define REG_BPU_SYS_REG_APM_SPU2_FUSA_SETMASK    (0x0058)
#define REG_BPU_SYS_REG_APM_SPU2_FUSA_UNMASK     (0x005C)
#define REG_BPU_SYS_REG_APM_SPU2_FUSA_FAULT_INJ  (0x0060)
/* vm only */
//coverity[misra_c_2012_rule_5_4_violation:SUPPRESS], ## violation reason SYSSW_V_5.4_01
#define REG_BPU_SYS_REG_BPU_TOP_MEM_FUSA_STATUS  (0x0064)
#define REG_BPU_SYS_REG_BPU_TOP_MEM_FUSA_MASK    (0x0068)
//coverity[misra_c_2012_rule_5_4_violation:SUPPRESS], ## violation reason SYSSW_V_5.4_01
#define REG_BPU_SYS_REG_BPU_TOP_MEM_FUSA_SETMASK  (0x006C)
//coverity[misra_c_2012_rule_5_4_violation:SUPPRESS], ## violation reason SYSSW_V_5.4_01
#define REG_BPU_SYS_REG_BPU_TOP_MEM_FUSA_UNMASK  (0x0070)
#define REG_BPU_SYS_REG_BPU_TOP_MEM_FUSA_FAULT_INJ  (0x0074)
#define REG_BPU_SYS_REG_LOAD0_FUSA_STATUS        (0x0078)
#define REG_BPU_SYS_REG_LOAD0_FUSA_MASK          (0x007C)
#define REG_BPU_SYS_REG_LOAD0_FUSA_SETMASK       (0x0080)
#define REG_BPU_SYS_REG_LOAD0_FUSA_UNMASK        (0x0084)
#define REG_BPU_SYS_REG_LOAD0_FUSA_FAULT_INJ     (0x0088)
#define REG_BPU_SYS_REG_LOAD1_FUSA_STATUS        (0x008C)
#define REG_BPU_SYS_REG_LOAD1_FUSA_MASK          (0x0090)
#define REG_BPU_SYS_REG_LOAD1_FUSA_SETMASK       (0x0094)
#define REG_BPU_SYS_REG_LOAD1_FUSA_UNMASK        (0x0098)
#define REG_BPU_SYS_REG_LOAD1_FUSA_FAULT_INJ     (0x009C)
#define REG_BPU_SYS_REG_STORE0_FUSA_STATUS       (0x00A0)
#define REG_BPU_SYS_REG_STORE0_FUSA_MASK         (0x00A4)
#define REG_BPU_SYS_REG_STORE0_FUSA_SETMASK      (0x00A8)
#define REG_BPU_SYS_REG_STORE0_FUSA_UNMASK       (0x00AC)
#define REG_BPU_SYS_REG_STORE0_FUSA_FAULT_INJ    (0x00B0)
#define REG_BPU_SYS_REG_STORE1_FUSA_STATUS       (0x00B4)
#define REG_BPU_SYS_REG_STORE1_FUSA_MASK         (0x00B8)
#define REG_BPU_SYS_REG_STORE1_FUSA_SETMASK      (0x00BC)
#define REG_BPU_SYS_REG_STORE1_FUSA_UNMASK       (0x00C0)
#define REG_BPU_SYS_REG_STORE1_FUSA_FAULT_INJ    (0x00C4)
#define REG_BPU_SYS_REG_TAE0_FUSA_STATUS         (0x00C8)
#define REG_BPU_SYS_REG_TAE0_FUSA_MASK           (0x00CC)
#define REG_BPU_SYS_REG_TAE0_FUSA_SETMASK        (0x00D0)
#define REG_BPU_SYS_REG_TAE0_FUSA_UNMASK         (0x00D4)
#define REG_BPU_SYS_REG_TAE0_FUSA_FAULT_INJ      (0x00D8)
#define REG_BPU_SYS_REG_TAE1_FUSA_STATUS         (0x00DC)
#define REG_BPU_SYS_REG_TAE1_FUSA_MASK           (0x00E0)
#define REG_BPU_SYS_REG_TAE1_FUSA_SETMASK        (0x00E4)
#define REG_BPU_SYS_REG_TAE1_FUSA_UNMASK         (0x00E8)
#define REG_BPU_SYS_REG_TAE1_FUSA_FAULT_INJ      (0x00EC)
/* hypervisor and vm */
#define REG_BPU_SYS_REG_TOPNOC0_FUSA_STATUS      (0x00F0)
#define REG_BPU_SYS_REG_TOPNOC0_FUSA_MASK        (0x00F4)
#define REG_BPU_SYS_REG_TOPNOC0_FUSA_SETMASK     (0x00F8)
#define REG_BPU_SYS_REG_TOPNOC0_FUSA_UNMASK      (0x00FC)
#define REG_BPU_SYS_REG_TOPNOC0_FUSA_FAULT_INJ   (0x0100)
#define REG_BPU_SYS_REG_TOPNOC1_FUSA_STATUS      (0x0104)
#define REG_BPU_SYS_REG_TOPNOC1_FUSA_MASK        (0x0108)
#define REG_BPU_SYS_REG_TOPNOC1_FUSA_SETMASK     (0x010C)
#define REG_BPU_SYS_REG_TOPNOC1_FUSA_UNMASK      (0x0110)
#define REG_BPU_SYS_REG_TOPNOC1_FUSA_FAULT_INJ   (0x0114)
/*vm only*/
#define REG_BPU_SYS_REG_TRANS0_FUSA_STATUS        (0x0118)
#define REG_BPU_SYS_REG_TRANS0_FUSA_MASK          (0x011C)
#define REG_BPU_SYS_REG_TRANS0_FUSA_SETMASK       (0x0120)
#define REG_BPU_SYS_REG_TRANS0_FUSA_UNMASK        (0x0124)
#define REG_BPU_SYS_REG_TRANS0_FUSA_FAULT_INJ     (0x0128)
#define REG_BPU_SYS_REG_VAE0_FUSA_STATUS          (0x012C)
#define REG_BPU_SYS_REG_VAE0_FUSA_MASK            (0x0130)
#define REG_BPU_SYS_REG_VAE0_FUSA_SETMASK         (0x0134)
#define REG_BPU_SYS_REG_VAE0_FUSA_UNMASK          (0x0138)
#define REG_BPU_SYS_REG_VAE0_FUSA_FAULT_INJ       (0x013C)
#define REG_BPU_SYS_REG_VPU0_FUSA_STATUS          (0x0140)
#define REG_BPU_SYS_REG_VPU0_FUSA_MASK            (0x0144)
#define REG_BPU_SYS_REG_VPU0_FUSA_SETMASK         (0x0148)
#define REG_BPU_SYS_REG_VPU0_FUSA_UNMASK          (0x014C)
#define REG_BPU_SYS_REG_VPU0_FUSA_FAULT_INJ       (0x0150)
#define REG_BPU_SYS_REG_PIOPT_FUSA_STATUS        (0x0154)
#define REG_BPU_SYS_REG_PIOPT_FUSA_MASK          (0x0158)
#define REG_BPU_SYS_REG_PIOPT_FUSA_SETMASK       (0x015C)
#define REG_BPU_SYS_REG_PIOPT_FUSA_UNMASK        (0x0160)
#define REG_BPU_SYS_REG_PIOPT_FUSA_FAULT_INJ     (0x0164)
/* hypervisor and vm */
#define REG_BPU_SYS_REG_SYSREG_FUSA_STATUS       (0x0168)
#define REG_BPU_SYS_REG_SYSREG_FUSA_MASK         (0x016C)
#define REG_BPU_SYS_REG_SYSREG_FUSA_SETMASK      (0x0170)
#define REG_BPU_SYS_REG_SYSREG_FUSA_UNMASK       (0x0174)
#define REG_BPU_SYS_REG_SYSREG_FUSA_FAULT_INJ    (0x0178)
#define REG_BPU_SYS_REG_SYSCTRL_FUSA_STATUS      (0x017C)
#define REG_BPU_SYS_REG_SYSCTRL_FUSA_MASK        (0x0180)
#define REG_BPU_SYS_REG_SYSCTRL_FUSA_SETMASK     (0x0184)
#define REG_BPU_SYS_REG_SYSCTRL_FUSA_UNMASK      (0x0188)
#define REG_BPU_SYS_REG_SYSCTRL_FUSA_FAULT_INJ   (0x018C)
/* vm only */
//coverity[misra_c_2012_rule_5_4_violation:SUPPRESS], ## violation reason SYSSW_V_5.4_01
#define REG_BPU_SYS_REG_L1MPHYGRP0_FUSA_STATUS   (0x0190)
#define REG_BPU_SYS_REG_L1MPHYGRP0_FUSA_MASK     (0x0194)
//coverity[misra_c_2012_rule_5_4_violation:SUPPRESS], ## violation reason SYSSW_V_5.4_01
#define REG_BPU_SYS_REG_L1MPHYGRP0_FUSA_SETMASK  (0x0198)
//coverity[misra_c_2012_rule_5_4_violation:SUPPRESS], ## violation reason SYSSW_V_5.4_01
#define REG_BPU_SYS_REG_L1MPHYGRP0_FUSA_UNMASK   (0x019C)
#define REG_BPU_SYS_REG_L1MPHYGRP0_FUSA_FAULT_INJ  (0x01A0)
//coverity[misra_c_2012_rule_5_4_violation:SUPPRESS], ## violation reason SYSSW_V_5.4_01
#define REG_BPU_SYS_REG_L1MPHYGRP1_FUSA_STATUS   (0x01A4)
#define REG_BPU_SYS_REG_L1MPHYGRP1_FUSA_MASK     (0x01A8)
//coverity[misra_c_2012_rule_5_4_violation:SUPPRESS], ## violation reason SYSSW_V_5.4_01
#define REG_BPU_SYS_REG_L1MPHYGRP1_FUSA_SETMASK  (0x01AC)
//coverity[misra_c_2012_rule_5_4_violation:SUPPRESS], ## violation reason SYSSW_V_5.4_01
#define REG_BPU_SYS_REG_L1MPHYGRP1_FUSA_UNMASK   (0x01B0)
#define REG_BPU_SYS_REG_L1MPHYGRP1_FUSA_FAULT_INJ  (0x01B4)
//coverity[misra_c_2012_rule_5_4_violation:SUPPRESS], ## violation reason SYSSW_V_5.4_01
#define REG_BPU_SYS_REG_L1MPHYGRP2_FUSA_STATUS   (0x01B8)
#define REG_BPU_SYS_REG_L1MPHYGRP2_FUSA_MASK     (0x01BC)
//coverity[misra_c_2012_rule_5_4_violation:SUPPRESS], ## violation reason SYSSW_V_5.4_01
#define REG_BPU_SYS_REG_L1MPHYGRP2_FUSA_SETMASK  (0x01C0)
//coverity[misra_c_2012_rule_5_4_violation:SUPPRESS], ## violation reason SYSSW_V_5.4_01
#define REG_BPU_SYS_REG_L1MPHYGRP2_FUSA_UNMASK   (0x01C4)
#define REG_BPU_SYS_REG_L1MPHYGRP2_FUSA_FAULT_INJ  (0x01C8)
//coverity[misra_c_2012_rule_5_4_violation:SUPPRESS], ## violation reason SYSSW_V_5.4_01
#define REG_BPU_SYS_REG_L1MPHYGRP3_FUSA_STATUS   (0x01CC)
#define REG_BPU_SYS_REG_L1MPHYGRP3_FUSA_MASK     (0x01D0)
//coverity[misra_c_2012_rule_5_4_violation:SUPPRESS], ## violation reason SYSSW_V_5.4_01
#define REG_BPU_SYS_REG_L1MPHYGRP3_FUSA_SETMASK  (0x01D4)
//coverity[misra_c_2012_rule_5_4_violation:SUPPRESS], ## violation reason SYSSW_V_5.4_01
#define REG_BPU_SYS_REG_L1MPHYGRP3_FUSA_UNMASK   (0x01D8)
#define REG_BPU_SYS_REG_L1MPHYGRP3_FUSA_FAULT_INJ  (0x01DC)
#define REG_BPU_SYS_REG_HPM_FUSA_STATUS          (0x01E0)
#define REG_BPU_SYS_REG_HPM_FUSA_MASK            (0x01E4)
#define REG_BPU_SYS_REG_HPM_FUSA_SETMASK         (0x01E8)
#define REG_BPU_SYS_REG_HPM_FUSA_UNMASK          (0x01EC)
#define REG_BPU_SYS_REG_HPM_FUSA_FAULT_INJ       (0x01F0)
#define REG_BPU_SYS_REG_OPM_FUSA_STATUS          (0x01F4)
#define REG_BPU_SYS_REG_OPM_FUSA_MASK            (0x01F8)
#define REG_BPU_SYS_REG_OPM_FUSA_SETMASK         (0x01FC)
#define REG_BPU_SYS_REG_OPM_FUSA_UNMASK          (0x0200)
#define REG_BPU_SYS_REG_OPM_FUSA_FAULT_INJ       (0x0204)
#define REG_BPU_SYS_REG_DBGIF_FUSA_STATUS        (0x0208)
#define REG_BPU_SYS_REG_DBGIF_FUSA_MASK          (0x020C)
#define REG_BPU_SYS_REG_DBGIF_FUSA_SETMASK       (0x0210)
#define REG_BPU_SYS_REG_DBGIF_FUSA_UNMASK        (0x0214)
#define REG_BPU_SYS_REG_DBGIF_FUSA_FAULT_INJ     (0x0218)
#define REG_BPU_SYS_REG_TMU_FUSA_STATUS          (0x021C)
#define REG_BPU_SYS_REG_TMU_FUSA_MASK            (0x0220)
#define REG_BPU_SYS_REG_TMU_FUSA_SETMASK         (0x0224)
#define REG_BPU_SYS_REG_TMU_FUSA_UNMASK          (0x0228)
#define REG_BPU_SYS_REG_TMU_FUSA_FAULT_INJ       (0x022C)

/* hypervisor and vm */
#define REG_BPU_SYS_REG_IPC_FUSA_STATUS          (0x0230)
#define REG_BPU_SYS_REG_IPC_FUSA_MASK            (0x0234)
#define REG_BPU_SYS_REG_IPC_FUSA_SETMASK         (0x0238)
#define REG_BPU_SYS_REG_IPC_FUSA_UNMASK          (0x023C)
#define REG_BPU_SYS_REG_IPC_FUSA_FAULT_INJ       (0x0240)
//coverity[misra_c_2012_rule_5_4_violation:SUPPRESS], ## violation reason SYSSW_V_5.4_01
#define REG_BPU_SYS_REG_SYSREG_EXCEPT_TOP_FUSA_STATUS  (0x0244)
#define REG_BPU_SYS_REG_SYSREG_EXCEPT_TOP_FUSA_MASK  (0x0248)
//coverity[misra_c_2012_rule_5_4_violation:SUPPRESS], ## violation reason SYSSW_V_5.4_01
#define REG_BPU_SYS_REG_SYSREG_EXCEPT_TOP_FUSA_SETMASK  (0x024C)
//coverity[misra_c_2012_rule_5_4_violation:SUPPRESS], ## violation reason SYSSW_V_5.4_01
#define REG_BPU_SYS_REG_SYSREG_EXCEPT_TOP_FUSA_UNMASK  (0x0250)
#define REG_BPU_SYS_REG_SYSREG_EXCEPT_TOP_FUSA_FAULT_INJ  (0x0254)
#define REG_BPU_SYS_REG_AAE1_FUSA_STATUS          (0x0258)
#define REG_BPU_SYS_REG_AAE1_FUSA_MASK            (0x025C)
#define REG_BPU_SYS_REG_AAE1_FUSA_SETMASK         (0x0260)
#define REG_BPU_SYS_REG_AAE1_FUSA_UNMASK          (0x0264)
#define REG_BPU_SYS_REG_AAE1_FUSA_FAULT_INJ       (0x0268)
#define REG_BPU_SYS_REG_AAE2_FUSA_STATUS          (0x026C)
#define REG_BPU_SYS_REG_AAE2_FUSA_MASK            (0x0270)
#define REG_BPU_SYS_REG_AAE2_FUSA_SETMASK         (0x0274)
#define REG_BPU_SYS_REG_AAE2_FUSA_UNMASK          (0x0278)
#define REG_BPU_SYS_REG_AAE2_FUSA_FAULT_INJ       (0x027C)
#define REG_BPU_SYS_REG_TRANS1_FUSA_STATUS        (0x0280)
#define REG_BPU_SYS_REG_TRANS1_FUSA_MASK          (0x0284)
#define REG_BPU_SYS_REG_TRANS1_FUSA_SETMASK       (0x0288)
#define REG_BPU_SYS_REG_TRANS1_FUSA_UNMASK        (0x028C)
#define REG_BPU_SYS_REG_TRANS1_FUSA_FAULT_INJ     (0x0290)
#define REG_BPU_SYS_REG_TRANS2_FUSA_STATUS        (0x0294)
#define REG_BPU_SYS_REG_TRANS2_FUSA_MASK          (0x0298)
#define REG_BPU_SYS_REG_TRANS2_FUSA_SETMASK       (0x029C)
#define REG_BPU_SYS_REG_TRANS2_FUSA_UNMASK        (0x02A0)
#define REG_BPU_SYS_REG_TRANS2_FUSA_FAULT_INJ     (0x02A4)
#define REG_BPU_SYS_REG_VAE1_FUSA_STATUS          (0x02A8)
#define REG_BPU_SYS_REG_VAE1_FUSA_MASK            (0x02AC)
#define REG_BPU_SYS_REG_VAE1_FUSA_SETMASK         (0x02B0)
#define REG_BPU_SYS_REG_VAE1_FUSA_UNMASK          (0x02B4)
#define REG_BPU_SYS_REG_VAE1_FUSA_FAULT_INJ       (0x02B8)
#define REG_BPU_SYS_REG_TAE2_FUSA_STATUS          (0x02BC)
#define REG_BPU_SYS_REG_TAE2_FUSA_MASK            (0x02C0)
#define REG_BPU_SYS_REG_TAE2_FUSA_SETMASK         (0x02C4)
#define REG_BPU_SYS_REG_TAE2_FUSA_UNMASK          (0x02C8)
#define REG_BPU_SYS_REG_TAE2_FUSA_FAULT_INJ       (0x02CC)
#define REG_BPU_SYS_REG_VPU1_FUSA_STATUS          (0x02D0)
#define REG_BPU_SYS_REG_VPU1_FUSA_MASK            (0x02D4)
#define REG_BPU_SYS_REG_VPU1_FUSA_SETMASK         (0x02D8)
#define REG_BPU_SYS_REG_VPU1_FUSA_UNMASK          (0x02DC)
#define REG_BPU_SYS_REG_VPU1_FUSA_FAULT_INJ       (0x02E0)
#define REG_BPU_SYS_REG_VAE2_FUSA_STATUS          (0x02E4)
#define REG_BPU_SYS_REG_VAE2_FUSA_MASK            (0x02E8)
#define REG_BPU_SYS_REG_VAE2_FUSA_SETMASK         (0x02EC)
#define REG_BPU_SYS_REG_VAE2_FUSA_UNMASK          (0x02F0)
#define REG_BPU_SYS_REG_VAE2_FUSA_FAULT_INJ       (0x02F4)

#define REG_BPU_SYS_AAE0_FUSA_MASK                  (0x00070001)
#define REG_BPU_SYS_ACU_FUSA_MASK                   (0x1F220001)
#define REG_BPU_SYS_APM_SPU0_FUSA_MASK              (0x019F0F31)
#define REG_BPU_SYS_APM_SPU1_FUSA_MASK              (0x0FFFFFFF)
#define REG_BPU_SYS_APM_SPU2_FUSA_MASK              (0x0000FFFF)
#define REG_BPU_SYS_APM_TOP_MEM_FUSA_MASK           (0x0000FFFC)
#define REG_BPU_SYS_LOAD0_FUSA_MASK                 (0x00870031)
#define REG_BPU_SYS_LOAD1_FUSA_MASK                 (0x00870031)
#define REG_BPU_SYS_STORE0_FUSA_MASK                (0x000F0F01)
#define REG_BPU_SYS_STORE1_FUSA_MASK                (0x000F0F01)
#define REG_BPU_SYS_TAE0_FUSA_MASK                  (0x01FFFF31)
#define REG_BPU_SYS_TAE1_FUSA_MASK                  (0x01FFFF31)
#define REG_BPU_SYS_TOP_NOC0_FUSA_MASK              (0xFFFFFFFF)
#define REG_BPU_SYS_TOP_NOC1_FUSA_MASK              (0x00000C00)
#define REG_BPU_SYS_TOP_NOC1_PART2_FUSA_MASK        (0x000003FF)
#define REG_BPU_SYS_TOP_NOC1_HYP_FUSA_MASK          (0x00000FFF)
#define REG_BPU_SYS_TRANS0_FUSA_MASK                (0x0003BF31)
#define REG_BPU_SYS_VAE0_FUSA_MASK                  (0x00F3FF31)
#define REG_BPU_SYS_VPU0_FUSA_MASK                  (0x1FFFFFFF)
#define REG_BPU_SYS_PIOPT_FUSA_MASK                 (0x00000003)
#define REG_BPU_SYS_SYSREG_FUSA_MASK                (0x00000001)
#define REG_BPU_SYS_SYSCTRL_FUSA_MASK               (0x00000001)
#define REG_BPU_SYS_L1MPHYGRP0_FUSA_MASK            (0xFFFFFFFF)
#define REG_BPU_SYS_L1MPHYGRP1_FUSA_MASK            (0x0000FFFF)
#define REG_BPU_SYS_L1MPHYGRP2_FUSA_MASK            (0x0000FFFF)
#define REG_BPU_SYS_L1MPHYGRP3_FUSA_MASK            (0xFFFFFFFF)
#define REG_BPU_SYS_HPM_FUSA_MASK                   (0x03F30001)
#define REG_BPU_SYS_OPM_FUSA_MASK                   (0x00000001)
#define REG_BPU_SYS_DBGIF_FUSA_MASK                 (0x0000007C)
#define REG_BPU_SYS_TMU_FUSA_MASK                   (0x00000003)
#define REG_BPU_SYS_IPC_FUSA_MASK                   (0x00000002)
#define REG_BPU_SYS_SYSREG_EXCEPT_TOP_FUSA_MASK     (0x00000001)
#define REG_BPU_SYS_AAE1_FUSA_MASK                  (0x00070001)
#define REG_BPU_SYS_AAE2_FUSA_MASK                  (0x00070001)
#define REG_BPU_SYS_TRANS1_FUSA_MASK                (0x0003BF31)
#define REG_BPU_SYS_TRANS2_FUSA_MASK                (0x0003BF31)
#define REG_BPU_SYS_VAE1_FUSA_MASK                  (0x00F3FF31)
#define REG_BPU_SYS_TAE2_FUSA_MASK                  (0x01FFFF31)
#define REG_BPU_SYS_VPU1_FUSA_MASK                  (0x1FFFFFFF)
#define REG_BPU_SYS_VAE2_FUSA_MASK                  (0x00F3FF31)

//coverity[misra_c_2012_rule_5_4_violation:SUPPRESS], ## violation reason SYSSW_V_5.4_01
#define REG_BPU_SYS_REG_L1MPHY0_EXCEPT_STATUS    (0x0000)
#define REG_BPU_SYS_REG_L1MPHY0_EXCEPT_MASK      (0x0004)
//coverity[misra_c_2012_rule_5_4_violation:SUPPRESS], ## violation reason SYSSW_V_5.4_01
#define REG_BPU_SYS_REG_L1MPHY0_EXCEPT_SETMASK   (0x0008)
//coverity[misra_c_2012_rule_5_4_violation:SUPPRESS], ## violation reason SYSSW_V_5.4_01
#define REG_BPU_SYS_REG_L1MPHY0_EXCEPT_UNMASK    (0x000C)
#define REG_BPU_SYS_REG_L1MPHY0_EXCEPT_FAULT_INJECTJ  (0x0010)
//coverity[misra_c_2012_rule_5_4_violation:SUPPRESS], ## violation reason SYSSW_V_5.4_01
#define REG_BPU_SYS_REG_L1MPHY1_EXCEPT_STATUS    (0x0014)
#define REG_BPU_SYS_REG_L1MPHY1_EXCEPT_MASK      (0x0018)
//coverity[misra_c_2012_rule_5_4_violation:SUPPRESS], ## violation reason SYSSW_V_5.4_01
#define REG_BPU_SYS_REG_L1MPHY1_EXCEPT_SETMASK   (0x001C)
//coverity[misra_c_2012_rule_5_4_violation:SUPPRESS], ## violation reason SYSSW_V_5.4_01
#define REG_BPU_SYS_REG_L1MPHY1_EXCEPT_UNMASK    (0x0020)
#define REG_BPU_SYS_REG_L1MPHY1_EXCEPT_FAULT_INJECTJ  (0x0024)
//coverity[misra_c_2012_rule_5_4_violation:SUPPRESS], ## violation reason SYSSW_V_5.4_01
#define REG_BPU_SYS_REG_L1MPHY2_EXCEPT_STATUS    (0x0028)
#define REG_BPU_SYS_REG_L1MPHY2_EXCEPT_MASK      (0x002C)
//coverity[misra_c_2012_rule_5_4_violation:SUPPRESS], ## violation reason SYSSW_V_5.4_01
#define REG_BPU_SYS_REG_L1MPHY2_EXCEPT_SETMASK   (0x0030)
//coverity[misra_c_2012_rule_5_4_violation:SUPPRESS], ## violation reason SYSSW_V_5.4_01
#define REG_BPU_SYS_REG_L1MPHY2_EXCEPT_UNMASK    (0x0034)
#define REG_BPU_SYS_REG_L1MPHY2_EXCEPT_FAULT_INJECTJ  (0x0038)
//coverity[misra_c_2012_rule_5_4_violation:SUPPRESS], ## violation reason SYSSW_V_5.4_01
#define REG_BPU_SYS_REG_L1MPHY3_EXCEPT_STATUS    (0x003C)
#define REG_BPU_SYS_REG_L1MPHY3_EXCEPT_MASK      (0x0040)
//coverity[misra_c_2012_rule_5_4_violation:SUPPRESS], ## violation reason SYSSW_V_5.4_01
#define REG_BPU_SYS_REG_L1MPHY3_EXCEPT_SETMASK   (0x0044)
//coverity[misra_c_2012_rule_5_4_violation:SUPPRESS], ## violation reason SYSSW_V_5.4_01
#define REG_BPU_SYS_REG_L1MPHY3_EXCEPT_UNMASK    (0x0048)
#define REG_BPU_SYS_REG_L1MPHY3_EXCEPT_FAULT_INJECTJ  (0x004C)
//coverity[misra_c_2012_rule_5_4_violation:SUPPRESS], ## violation reason SYSSW_V_5.4_01
#define REG_BPU_SYS_REG_L1MPHY4_EXCEPT_STATUS    (0x0050)
#define REG_BPU_SYS_REG_L1MPHY4_EXCEPT_MASK      (0x0054)
//coverity[misra_c_2012_rule_5_4_violation:SUPPRESS], ## violation reason SYSSW_V_5.4_01
#define REG_BPU_SYS_REG_L1MPHY4_EXCEPT_SETMASK   (0x0058)
//coverity[misra_c_2012_rule_5_4_violation:SUPPRESS], ## violation reason SYSSW_V_5.4_01
#define REG_BPU_SYS_REG_L1MPHY4_EXCEPT_UNMASK    (0x005C)
#define REG_BPU_SYS_REG_L1MPHY4_EXCEPT_FAULT_INJECTJ  (0x0060)
//coverity[misra_c_2012_rule_5_4_violation:SUPPRESS], ## violation reason SYSSW_V_5.4_01
#define REG_BPU_SYS_REG_L1MPHY5_EXCEPT_STATUS    (0x0064)
#define REG_BPU_SYS_REG_L1MPHY5_EXCEPT_MASK      (0x0068)
//coverity[misra_c_2012_rule_5_4_violation:SUPPRESS], ## violation reason SYSSW_V_5.4_01
#define REG_BPU_SYS_REG_L1MPHY5_EXCEPT_SETMASK   (0x006C)
//coverity[misra_c_2012_rule_5_4_violation:SUPPRESS], ## violation reason SYSSW_V_5.4_01
#define REG_BPU_SYS_REG_L1MPHY5_EXCEPT_UNMASK    (0x0070)
#define REG_BPU_SYS_REG_L1MPHY5_EXCEPT_FAULT_INJECTJ  (0x0074)
//coverity[misra_c_2012_rule_5_4_violation:SUPPRESS], ## violation reason SYSSW_V_5.4_01
#define REG_BPU_SYS_REG_L1MPHY6_EXCEPT_STATUS    (0x0078)
#define REG_BPU_SYS_REG_L1MPHY6_EXCEPT_MASK      (0x007C)
//coverity[misra_c_2012_rule_5_4_violation:SUPPRESS], ## violation reason SYSSW_V_5.4_01
#define REG_BPU_SYS_REG_L1MPHY6_EXCEPT_SETMASK   (0x0080)
//coverity[misra_c_2012_rule_5_4_violation:SUPPRESS], ## violation reason SYSSW_V_5.4_01
#define REG_BPU_SYS_REG_L1MPHY6_EXCEPT_UNMASK    (0x0084)
#define REG_BPU_SYS_REG_L1MPHY6_EXCEPT_FAULT_INJECTJ  (0x0088)
//coverity[misra_c_2012_rule_5_4_violation:SUPPRESS], ## violation reason SYSSW_V_5.4_01
#define REG_BPU_SYS_REG_L1MPHY7_EXCEPT_STATUS    (0x008C)
#define REG_BPU_SYS_REG_L1MPHY7_EXCEPT_MASK      (0x0090)
//coverity[misra_c_2012_rule_5_4_violation:SUPPRESS], ## violation reason SYSSW_V_5.4_01
#define REG_BPU_SYS_REG_L1MPHY7_EXCEPT_SETMASK   (0x0094)
//coverity[misra_c_2012_rule_5_4_violation:SUPPRESS], ## violation reason SYSSW_V_5.4_01
#define REG_BPU_SYS_REG_L1MPHY7_EXCEPT_UNMASK    (0x0098)
#define REG_BPU_SYS_REG_L1MPHY7_EXCEPT_FAULT_INJECTJ  (0x009C)
//coverity[misra_c_2012_rule_5_4_violation:SUPPRESS], ## violation reason SYSSW_V_5.4_01
#define REG_BPU_SYS_REG_L1MPHY8_EXCEPT_STATUS    (0x00A0)
#define REG_BPU_SYS_REG_L1MPHY8_EXCEPT_MASK      (0x00A4)
//coverity[misra_c_2012_rule_5_4_violation:SUPPRESS], ## violation reason SYSSW_V_5.4_01
#define REG_BPU_SYS_REG_L1MPHY8_EXCEPT_SETMASK   (0x00A8)
//coverity[misra_c_2012_rule_5_4_violation:SUPPRESS], ## violation reason SYSSW_V_5.4_01
#define REG_BPU_SYS_REG_L1MPHY8_EXCEPT_UNMASK    (0x00AC)
#define REG_BPU_SYS_REG_L1MPHY8_EXCEPT_FAULT_INJECTJ  (0x00B0)
//coverity[misra_c_2012_rule_5_4_violation:SUPPRESS], ## violation reason SYSSW_V_5.4_01
#define REG_BPU_SYS_REG_L1MPHY9_EXCEPT_STATUS    (0x00B4)
#define REG_BPU_SYS_REG_L1MPHY9_EXCEPT_MASK      (0x00B8)
//coverity[misra_c_2012_rule_5_4_violation:SUPPRESS], ## violation reason SYSSW_V_5.4_01
#define REG_BPU_SYS_REG_L1MPHY9_EXCEPT_SETMASK   (0x00BC)
//coverity[misra_c_2012_rule_5_4_violation:SUPPRESS], ## violation reason SYSSW_V_5.4_01
#define REG_BPU_SYS_REG_L1MPHY9_EXCEPT_UNMASK    (0x00C0)
#define REG_BPU_SYS_REG_L1MPHY9_EXCEPT_FAULT_INJECTJ  (0x00C4)
//coverity[misra_c_2012_rule_5_4_violation:SUPPRESS], ## violation reason SYSSW_V_5.4_01
#define REG_BPU_SYS_REG_L1MPHY10_EXCEPT_STATUS   (0x00C8)
#define REG_BPU_SYS_REG_L1MPHY10_EXCEPT_MASK     (0x00CC)
//coverity[misra_c_2012_rule_5_4_violation:SUPPRESS], ## violation reason SYSSW_V_5.4_01
#define REG_BPU_SYS_REG_L1MPHY10_EXCEPT_SETMASK  (0x00D0)
//coverity[misra_c_2012_rule_5_4_violation:SUPPRESS], ## violation reason SYSSW_V_5.4_01
#define REG_BPU_SYS_REG_L1MPHY10_EXCEPT_UNMASK   (0x00D4)
#define REG_BPU_SYS_REG_L1MPHY10_EXCEPT_FAULT_INJECTJ  (0x00D8)
//coverity[misra_c_2012_rule_5_4_violation:SUPPRESS], ## violation reason SYSSW_V_5.4_01
#define REG_BPU_SYS_REG_L1MPHY11_EXCEPT_STATUS   (0x00DC)
#define REG_BPU_SYS_REG_L1MPHY11_EXCEPT_MASK     (0x00E0)
//coverity[misra_c_2012_rule_5_4_violation:SUPPRESS], ## violation reason SYSSW_V_5.4_01
#define REG_BPU_SYS_REG_L1MPHY11_EXCEPT_SETMASK  (0x00E4)
//coverity[misra_c_2012_rule_5_4_violation:SUPPRESS], ## violation reason SYSSW_V_5.4_01
#define REG_BPU_SYS_REG_L1MPHY11_EXCEPT_UNMASK   (0x00E8)
#define REG_BPU_SYS_REG_L1MPHY11_EXCEPT_FAULT_INJECTJ  (0x00EC)
//coverity[misra_c_2012_rule_5_4_violation:SUPPRESS], ## violation reason SYSSW_V_5.4_01
#define REG_BPU_SYS_REG_L1MPHY12_EXCEPT_STATUS   (0x00F0)
#define REG_BPU_SYS_REG_L1MPHY12_EXCEPT_MASK     (0x00F4)
//coverity[misra_c_2012_rule_5_4_violation:SUPPRESS], ## violation reason SYSSW_V_5.4_01
#define REG_BPU_SYS_REG_L1MPHY12_EXCEPT_SETMASK  (0x00F8)
//coverity[misra_c_2012_rule_5_4_violation:SUPPRESS], ## violation reason SYSSW_V_5.4_01
#define REG_BPU_SYS_REG_L1MPHY12_EXCEPT_UNMASK   (0x00FC)
#define REG_BPU_SYS_REG_L1MPHY12_EXCEPT_FAULT_INJECTJ  (0x0100)
//coverity[misra_c_2012_rule_5_4_violation:SUPPRESS], ## violation reason SYSSW_V_5.4_01
#define REG_BPU_SYS_REG_L1MPHY13_EXCEPT_STATUS   (0x0104)
#define REG_BPU_SYS_REG_L1MPHY13_EXCEPT_MASK     (0x0108)
//coverity[misra_c_2012_rule_5_4_violation:SUPPRESS], ## violation reason SYSSW_V_5.4_01
#define REG_BPU_SYS_REG_L1MPHY13_EXCEPT_SETMASK  (0x010C)
//coverity[misra_c_2012_rule_5_4_violation:SUPPRESS], ## violation reason SYSSW_V_5.4_01
#define REG_BPU_SYS_REG_L1MPHY13_EXCEPT_UNMASK   (0x0110)
#define REG_BPU_SYS_REG_L1MPHY13_EXCEPT_FAULT_INJECTJ  (0x0114)
//coverity[misra_c_2012_rule_5_4_violation:SUPPRESS], ## violation reason SYSSW_V_5.4_01
#define REG_BPU_SYS_REG_L1MPHY14_EXCEPT_STATUS   (0x0118)
#define REG_BPU_SYS_REG_L1MPHY14_EXCEPT_MASK     (0x011C)
//coverity[misra_c_2012_rule_5_4_violation:SUPPRESS], ## violation reason SYSSW_V_5.4_01
#define REG_BPU_SYS_REG_L1MPHY14_EXCEPT_SETMASK  (0x0120)
//coverity[misra_c_2012_rule_5_4_violation:SUPPRESS], ## violation reason SYSSW_V_5.4_01
#define REG_BPU_SYS_REG_L1MPHY14_EXCEPT_UNMASK   (0x0124)
#define REG_BPU_SYS_REG_L1MPHY14_EXCEPT_FAULT_INJECTJ  (0x0128)
//coverity[misra_c_2012_rule_5_4_violation:SUPPRESS], ## violation reason SYSSW_V_5.4_01
#define REG_BPU_SYS_REG_L1MPHY15_EXCEPT_STATUS   (0x012C)
#define REG_BPU_SYS_REG_L1MPHY15_EXCEPT_MASK     (0x0130)
//coverity[misra_c_2012_rule_5_4_violation:SUPPRESS], ## violation reason SYSSW_V_5.4_01
#define REG_BPU_SYS_REG_L1MPHY15_EXCEPT_SETMASK  (0x0134)
//coverity[misra_c_2012_rule_5_4_violation:SUPPRESS], ## violation reason SYSSW_V_5.4_01
#define REG_BPU_SYS_REG_L1MPHY15_EXCEPT_UNMASK   (0x0138)
#define REG_BPU_SYS_REG_L1MPHY15_EXCEPT_FAULT_INJECTJ  (0x013C)
#define REG_BPU_SYS_REG_PIOPT_EXCEPT_STATUS      (0x0140)
#define REG_BPU_SYS_REG_PIOPT_EXCEPT_MASK        (0x0144)
#define REG_BPU_SYS_REG_PIOPT_EXCEPT_SETMASK     (0x0148)
#define REG_BPU_SYS_REG_PIOPT_EXCEPT_UNMASK      (0x014C)
#define REG_BPU_SYS_REG_PIOPT_EXCEPT_FAULT_INJECTJ  (0x0150)
#define REG_BPU_SYS_REG_AAE_EXCEPT_STATUS        (0x0154)
#define REG_BPU_SYS_REG_AAE_EXCEPT_MASK          (0x0158)
#define REG_BPU_SYS_REG_AAE_EXCEPT_SETMASK       (0x015C)
#define REG_BPU_SYS_REG_AAE_EXCEPT_UNMASK        (0x0160)
#define REG_BPU_SYS_REG_AAE_EXCEPT_FAULT_INJECTJ  (0x0164)
#define REG_BPU_SYS_REG_ACU_EXCEPT_STATUS        (0x0168)
#define REG_BPU_SYS_REG_ACU_EXCEPT_MASK          (0x016C)
#define REG_BPU_SYS_REG_ACU_EXCEPT_SETMASK       (0x0170)
#define REG_BPU_SYS_REG_ACU_EXCEPT_UNMASK        (0x0174)
#define REG_BPU_SYS_REG_ACU_EXCEPT_FAULT_INJECTJ  (0x0178)
#define REG_BPU_SYS_REG_APM_EXCEPT_STATUS        (0x017C)
#define REG_BPU_SYS_REG_APM_EXCEPT_MASK          (0x0180)
#define REG_BPU_SYS_REG_APM_EXCEPT_SETMASK       (0x0184)
#define REG_BPU_SYS_REG_APM_EXCEPT_UNMASK        (0x0188)
#define REG_BPU_SYS_REG_APM_EXCEPT_FAULT_INJECTJ  (0x018C)
#define REG_BPU_SYS_REG_TAE0_EXCEPT_STATUS       (0x0190)
#define REG_BPU_SYS_REG_TAE0_EXCEPT_MASK         (0x0194)
#define REG_BPU_SYS_REG_TAE0_EXCEPT_SETMASK      (0x0198)
#define REG_BPU_SYS_REG_TAE0_EXCEPT_UNMASK       (0x019C)
#define REG_BPU_SYS_REG_TAE0_EXCEPT_FAULT_INJECTJ  (0x01A0)
#define REG_BPU_SYS_REG_TAE1_EXCEPT_STATUS       (0x01A4)
#define REG_BPU_SYS_REG_TAE1_EXCEPT_MASK         (0x01A8)
#define REG_BPU_SYS_REG_TAE1_EXCEPT_SETMASK      (0x01AC)
#define REG_BPU_SYS_REG_TAE1_EXCEPT_UNMASK       (0x01B0)
#define REG_BPU_SYS_REG_TAE1_EXCEPT_FAULT_INJECTJ  (0x01B4)
#define REG_BPU_SYS_REG_TRANS_EXCEPT_STATUS      (0x01B8)
#define REG_BPU_SYS_REG_TRANS_EXCEPT_MASK        (0x01BC)
#define REG_BPU_SYS_REG_TRANS_EXCEPT_SETMASK     (0x01C0)
#define REG_BPU_SYS_REG_TRANS_EXCEPT_UNMASK      (0x01C4)
#define REG_BPU_SYS_REG_TRANS_EXCEPT_FAULT_INJECTJ  (0x01C8)
#define REG_BPU_SYS_REG_VAE_EXCEPT_STATUS        (0x01CC)
#define REG_BPU_SYS_REG_VAE_EXCEPT_MASK          (0x01D0)
#define REG_BPU_SYS_REG_VAE_EXCEPT_SETMASK       (0x01D4)
#define REG_BPU_SYS_REG_VAE_EXCEPT_UNMASK        (0x01D8)
#define REG_BPU_SYS_REG_VAE_EXCEPT_FAULT_INJECTJ  (0x01DC)
#define REG_BPU_SYS_REG_LOAD0_EXCEPT_STATUS      (0x01E0)
#define REG_BPU_SYS_REG_LOAD0_EXCEPT_MASK        (0x01E4)
#define REG_BPU_SYS_REG_LOAD0_EXCEPT_SETMASK     (0x01E8)
#define REG_BPU_SYS_REG_LOAD0_EXCEPT_UNMASK      (0x01EC)
#define REG_BPU_SYS_REG_LOAD0_EXCEPT_FAULT_INJECTJ  (0x01F0)
#define REG_BPU_SYS_REG_LOAD1_EXCEPT_STATUS      (0x01F4)
#define REG_BPU_SYS_REG_LOAD1_EXCEPT_MASK        (0x01F8)
#define REG_BPU_SYS_REG_LOAD1_EXCEPT_SETMASK     (0x01FC)
#define REG_BPU_SYS_REG_LOAD1_EXCEPT_UNMASK      (0x0200)
#define REG_BPU_SYS_REG_LOAD1_EXCEPT_FAULT_INJECTJ  (0x0204)
//coverity[misra_c_2012_rule_5_4_violation:SUPPRESS], ## violation reason SYSSW_V_5.4_01
#define REG_BPU_SYS_REG_STORE0_EXCEPT_STATUS     (0x0208)
#define REG_BPU_SYS_REG_STORE0_EXCEPT_MASK       (0x020C)
#define REG_BPU_SYS_REG_STORE0_EXCEPT_SETMASK    (0x0210)
#define REG_BPU_SYS_REG_STORE0_EXCEPT_UNMASK     (0x0214)
#define REG_BPU_SYS_REG_STORE0_EXCEPT_FAULT_INJECTJ  (0x0218)
//coverity[misra_c_2012_rule_5_4_violation:SUPPRESS], ## violation reason SYSSW_V_5.4_01
#define REG_BPU_SYS_REG_STORE1_EXCEPT_STATUS     (0x021C)
#define REG_BPU_SYS_REG_STORE1_EXCEPT_MASK       (0x0220)
#define REG_BPU_SYS_REG_STORE1_EXCEPT_SETMASK    (0x0224)
#define REG_BPU_SYS_REG_STORE1_EXCEPT_UNMASK     (0x0228)
#define REG_BPU_SYS_REG_STORE1_EXCEPT_FAULT_INJECTJ  (0x022C)
#define REG_BPU_SYS_REG_HPM_EXCEPT_STATUS        (0x0230)
#define REG_BPU_SYS_REG_HPM_EXCEPT_MASK          (0x0234)
#define REG_BPU_SYS_REG_HPM_EXCEPT_SETMASK       (0x0238)
#define REG_BPU_SYS_REG_HPM_EXCEPT_UNMASK        (0x023C)
#define REG_BPU_SYS_REG_HPM_EXCEPT_FAULT_INJECTJ  (0x0240)
//coverity[misra_c_2012_rule_5_4_violation:SUPPRESS], ## violation reason SYSSW_V_5.4_01
#define REG_BPU_SYS_REG_TOPNOC_EXCEPT_STATUS     (0x0244)
#define REG_BPU_SYS_REG_TOPNOC_EXCEPT_MASK       (0x0248)
#define REG_BPU_SYS_REG_TOPNOC_EXCEPT_SETMASK    (0x024C)
#define REG_BPU_SYS_REG_TOPNOC_EXCEPT_UNMASK     (0x0250)
#define REG_BPU_SYS_REG_TOPNOC_EXCEPT_FAULT_INJECTJ  (0x0254)
#define REG_BPU_SYS_REG_VPU_EXCEPT_STATUS        (0x0258)
#define REG_BPU_SYS_REG_VPU_EXCEPT_MASK          (0x025C)
#define REG_BPU_SYS_REG_VPU_EXCEPT_SETMASK       (0x0260)
#define REG_BPU_SYS_REG_VPU_EXCEPT_UNMASK        (0x0264)
#define REG_BPU_SYS_REG_VPU_EXCEPT_FAULT_INJECTJ  (0x0268)
#define REG_BPU_SYS_REG_TMU_EXCEPT_STATUS        (0x026C)
#define REG_BPU_SYS_REG_TMU_EXCEPT_MASK          (0x0270)
#define REG_BPU_SYS_REG_TMU_EXCEPT_SETMASK       (0x0274)
#define REG_BPU_SYS_REG_TMU_EXCEPT_UNMASK        (0x0278)
#define REG_BPU_SYS_REG_TMU_EXCEPT_FAULT_INJECTJ  (0x027C)
#define REG_BPU_SYS_REG_PVT_EXCEPT_STATUS        (0x0280)
#define REG_BPU_SYS_REG_PVT_EXCEPT_MASK          (0x0284)
#define REG_BPU_SYS_REG_PVT_EXCEPT_SETMASK       (0x0288)
#define REG_BPU_SYS_REG_PVT_EXCEPT_UNMASK        (0x028C)
#define REG_BPU_SYS_REG_PVT_EXCEPT_FAULT_INJECTJ  (0x0290)
#define REG_BPU_SYS_REG_AAE1_EXCEPT_STATUS        (0x0294)
#define REG_BPU_SYS_REG_AAE1_EXCEPT_MASK          (0x0298)
#define REG_BPU_SYS_REG_AAE1_EXCEPT_SETMASK       (0x029C)
#define REG_BPU_SYS_REG_AAE1_EXCEPT_UNMASK        (0x02A0)
#define REG_BPU_SYS_REG_AAE1_EXCEPT_FAULT_INJECTJ  (0x02A4)
#define REG_BPU_SYS_REG_AAE2_EXCEPT_STATUS        (0x02A8)
#define REG_BPU_SYS_REG_AAE2_EXCEPT_MASK          (0x02AC)
#define REG_BPU_SYS_REG_AAE2_EXCEPT_SETMASK       (0x02B0)
#define REG_BPU_SYS_REG_AAE2_EXCEPT_UNMASK        (0x02B4)
#define REG_BPU_SYS_REG_AAE2_EXCEPT_FAULT_INJECTJ  (0x02B8)
//coverity[misra_c_2012_rule_5_4_violation:SUPPRESS], ## violation reason SYSSW_V_5.4_01
#define REG_BPU_SYS_REG_TRANS1_EXCEPT_STATUS        (0x02BC)
#define REG_BPU_SYS_REG_TRANS1_EXCEPT_MASK          (0x02C0)
#define REG_BPU_SYS_REG_TRANS1_EXCEPT_SETMASK       (0x02C4)
#define REG_BPU_SYS_REG_TRANS1_EXCEPT_UNMASK        (0x02C8)
#define REG_BPU_SYS_REG_TRANS1_EXCEPT_FAULT_INJECTJ  (0x02CC)
//coverity[misra_c_2012_rule_5_4_violation:SUPPRESS], ## violation reason SYSSW_V_5.4_01
#define REG_BPU_SYS_REG_TRANS2_EXCEPT_STATUS        (0x02D0)
#define REG_BPU_SYS_REG_TRANS2_EXCEPT_MASK          (0x02D4)
#define REG_BPU_SYS_REG_TRANS2_EXCEPT_SETMASK       (0x02D8)
#define REG_BPU_SYS_REG_TRANS2_EXCEPT_UNMASK        (0x02DC)
#define REG_BPU_SYS_REG_TRANS2_EXCEPT_FAULT_INJECTJ  (0x02E0)
#define REG_BPU_SYS_REG_VAE1_EXCEPT_STATUS        (0x02E4)
#define REG_BPU_SYS_REG_VAE1_EXCEPT_MASK          (0x02E8)
#define REG_BPU_SYS_REG_VAE1_EXCEPT_SETMASK       (0x02EC)
#define REG_BPU_SYS_REG_VAE1_EXCEPT_UNMASK        (0x02F0)
#define REG_BPU_SYS_REG_VAE1_EXCEPT_FAULT_INJECTJ  (0x02F4)

#define REG_BPU_SYS_REG_TAE2_EXCEPT_STATUS        (0x02F8)
#define REG_BPU_SYS_REG_TAE2_EXCEPT_MASK          (0x02FC)
#define REG_BPU_SYS_REG_TAE2_EXCEPT_SETMASK       (0x0300)
#define REG_BPU_SYS_REG_TAE2_EXCEPT_UNMASK        (0x0304)
#define REG_BPU_SYS_REG_TAE2_EXCEPT_FAULT_INJECTJ  (0x0308)

#define REG_BPU_SYS_REG_VPU1_EXCEPT_STATUS        (0x030C)
#define REG_BPU_SYS_REG_VPU1_EXCEPT_MASK          (0x0310)
#define REG_BPU_SYS_REG_VPU1_EXCEPT_SETMASK       (0x0314)
#define REG_BPU_SYS_REG_VPU1_EXCEPT_UNMASK        (0x0318)
#define REG_BPU_SYS_REG_VPU1_EXCEPT_FAULT_INJECTJ  (0x031C)

#define REG_BPU_SYS_REG_VAE2_EXCEPT_STATUS        (0x0320)
#define REG_BPU_SYS_REG_VAE2_EXCEPT_MASK          (0x0324)
#define REG_BPU_SYS_REG_VAE2_EXCEPT_SETMASK       (0x0328)
#define REG_BPU_SYS_REG_VAE2_EXCEPT_UNMASK        (0x032C)
#define REG_BPU_SYS_REG_VAE2_EXCEPT_FAULT_INJECTJ  (0x0330)

//-------------------------------------------------
//Register mask macro defines
//-------------------------------------------------
#define REG_BPU_SYS_L1MPHY0_EXCEPT_MASK    (0x00000003)
#define REG_BPU_SYS_L1MPHY1_EXCEPT_MASK    (0x00000003)
#define REG_BPU_SYS_L1MPHY2_EXCEPT_MASK    (0x00000003)
#define REG_BPU_SYS_L1MPHY3_EXCEPT_MASK    (0x00000003)
#define REG_BPU_SYS_L1MPHY4_EXCEPT_MASK    (0x00000003)
#define REG_BPU_SYS_L1MPHY5_EXCEPT_MASK    (0x00000003)
#define REG_BPU_SYS_L1MPHY6_EXCEPT_MASK    (0x00000003)
#define REG_BPU_SYS_L1MPHY7_EXCEPT_MASK    (0x00000003)
#define REG_BPU_SYS_L1MPHY8_EXCEPT_MASK    (0x00000003)
#define REG_BPU_SYS_L1MPHY9_EXCEPT_MASK    (0x00000003)
#define REG_BPU_SYS_L1MPHY10_EXCEPT_MASK   (0x00000003)
#define REG_BPU_SYS_L1MPHY11_EXCEPT_MASK   (0x00000003)
#define REG_BPU_SYS_L1MPHY12_EXCEPT_MASK   (0x00000003)
#define REG_BPU_SYS_L1MPHY13_EXCEPT_MASK   (0x00000003)
#define REG_BPU_SYS_L1MPHY14_EXCEPT_MASK   (0x00000003)
#define REG_BPU_SYS_L1MPHY15_EXCEPT_MASK   (0x00000003)
#define REG_BPU_SYS_PIOPT_EXCEPT_MASK      (0x00000003)
#define REG_BPU_SYS_AAE_EXCEPT_MASK        (0x00000003)
#define REG_BPU_SYS_ACU_EXCEPT_MASK        (0x00001fff)
#define REG_BPU_SYS_APM_EXCEPT_MASK        (0x0000003f)
#define REG_BPU_SYS_TAE0_EXCEPT_MASK       (0x03ffffff)
#define REG_BPU_SYS_TAE1_EXCEPT_MASK       (0x03ffffff)
#define REG_BPU_SYS_TRANS_EXCEPT_MASK      (0x000000ff)
#define REG_BPU_SYS_VAE_EXCEPT_MASK        (0x00000fff)
#define REG_BPU_SYS_LOAD0_EXCEPT_MASK      (0x000007ff)
#define REG_BPU_SYS_LOAD1_EXCEPT_MASK      (0x000007ff)
#define REG_BPU_SYS_STORE0_EXCEPT_MASK     (0x00000fff)
#define REG_BPU_SYS_STORE1_EXCEPT_MASK     (0x00000fff)
#define REG_BPU_SYS_HPM_EXCEPT_MASK        (0x00000007)
#define REG_BPU_SYS_TOPNOC_EXCEPT_MASK     (0x00003fff)
#define REG_BPU_SYS_VPU_EXCEPT_MASK        (0x00001fff)
#define REG_BPU_SYS_TMU_EXCEPT_MASK        (0x0018ffff)
#define REG_BPU_SYS_PVT_EXCEPT_MASK        (0x000003ff)
#define REG_BPU_SYS_AAE1_EXCEPT_MASK       (0x00000003)
#define REG_BPU_SYS_AAE2_EXCEPT_MASK       (0x00000003)
#define REG_BPU_SYS_TRANS1_EXCEPT_MASK     (0x000000ff)
#define REG_BPU_SYS_TRANS2_EXCEPT_MASK     (0x000000ff)
#define REG_BPU_SYS_VAE1_EXCEPT_MASK       (0x00000fff)
#define REG_BPU_SYS_TAE2_EXCEPT_MASK       (0x003fffff)
#define REG_BPU_SYS_VPU1_EXCEPT_MASK       (0x00001fff)
#define REG_BPU_SYS_VAE2_EXCEPT_MASK       (0x00000fff)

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
	ROLE_0,
	ROLE_1,
	ROLE_NUM
} bpu_fusa_role_t;

/**
 * @enum bpu_fusa_type
 * @NO{S04E02C02}
 *
 * @var ROLE_AAE0
 * the fusa type of AAE0
 */
typedef enum bpu_fusa_type {
	/* vm only */
	TYPE_AAE0 = 0,
	TYPE_ACU,
	/* hypervisor and vm */
	TYPE_APM_SPU0,
	/* hyper only */
	TYPE_APM_SPU1,
	TYPE_APM_SPU2,
	/* vm only */
	TYPE_TOP_MEM,
	TYPE_LOAD0,
	TYPE_LOAD1,
	TYPE_STORE0,
	TYPE_STORE1,
	TYPE_TAE0,
	TYPE_TAE1,
	/* hypervisor and vm */
	TYPE_TOP_NOC0,
	TYPE_TOP_NOC1,
	/* vm only */
	TYPE_TRANS0,
	TYPE_VAE0,
	TYPE_VPU0,
	TYPE_PIOPT,
	/* hypervisor and vm */
	TYPE_SYSREG,
	TYPE_SYSCTRL,
	/* vm only */
	TYPE_L1MPHYGRP0,
	TYPE_L1MPHYGRP1,
	TYPE_L1MPHYGRP2,
	TYPE_L1MPHYGRP3,
	TYPE_HPM,
	TYPE_OPM,
	TYPE_DBGIF,
	/* hypervisor and vm but offset not same */
	TYPE_TMU,
	TYPE_IPC,
	TYPE_SYSREG_EXCEPT_TOP,
	TYPE_AAE1,
	TYPE_AAE2,
	TYPE_TRANS1,
	TYPE_TRANS2,
	TYPE_VAE1,
	TYPE_TAE2,
	TYPE_VPU1,
	TYPE_VAE2,
	TYPE_TOP_NOC1_PART2,
	FUSA_TYPE_NUM
} bpu_fusa_type_t;

typedef enum bpu_excep_type {
	EXP_TYPE_L1MPHYGRP0 = 0,
	EXP_TYPE_L1MPHYGRP1,
	EXP_TYPE_L1MPHYGRP2,
	EXP_TYPE_L1MPHYGRP3,
	EXP_TYPE_L1MPHYGRP4,
	EXP_TYPE_L1MPHYGRP5,
	EXP_TYPE_L1MPHYGRP6,
	EXP_TYPE_L1MPHYGRP7,
	EXP_TYPE_L1MPHYGRP8,
	EXP_TYPE_L1MPHYGRP9,
	EXP_TYPE_L1MPHYGRP10,
	EXP_TYPE_L1MPHYGRP11,
	EXP_TYPE_L1MPHYGRP12,
	EXP_TYPE_L1MPHYGRP13,
	EXP_TYPE_L1MPHYGRP14,
	EXP_TYPE_L1MPHYGRP15,
	EXP_TYPE_PIOPT,
	EXP_TYPE_AAE0,
	EXP_TYPE_ACU,
	/* hypervisor and vm */
	EXP_TYPE_APM,
	EXP_TYPE_TAE0,
	EXP_TYPE_TAE1,
	EXP_TYPE_TARNS0,
	EXP_TYPE_VAE0,
	EXP_TYPE_LOAD0,
	EXP_TYPE_LOAD1,
	EXP_TYPE_STORE0,
	EXP_TYPE_STORE1,
	EXP_TYPE_HPM,
	/* hypervisor and vm */
	EXP_TYPE_TOPNOC,
	EXP_TYPE_VPU0,
	EXP_TYPE_TMU,
	EXP_TYPE_PVT,
	EXP_TYPE_AAE1,
	EXP_TYPE_AAE2,
	EXP_TYPE_TARNS1,
	EXP_TYPE_TARNS2,
	EXP_TYPE_VAE1,
	EXP_TYPE_TAE2,
	EXP_TYPE_VPU1,
	EXP_TYPE_VAE2,
	EXP_TYPE_NUM
} bpu_excep_type_t;

static inline uint32_t bpu_fusa_reg(bpu_fusa_role_t role, uint32_t base, bpu_fusa_type_t type)
{
	if (type == TYPE_TOP_NOC1_PART2) {
		type = TYPE_TOP_NOC1;
	}
	if (role == ROLE_HP) {
		switch (type) {
			case TYPE_APM_SPU0:
			case TYPE_APM_SPU1:
			case TYPE_APM_SPU2:
			case TYPE_TOP_NOC0:
			case TYPE_TOP_NOC1:
			case TYPE_SYSREG:
			case TYPE_SYSCTRL:
				break;
			case TYPE_IPC:
			case TYPE_SYSREG_EXCEPT_TOP:
				//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS] ## violation reason SYSSW_V_10.1_01
				//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS] ## violation reason SYSSW_V_10.4_01
				type -= 1;
				break;
			default:
				return REG_BPU_SYS_INVALID_OFFSET;
		}
	}

	return (0x14u * ((uint32_t)type)) + base;
}

static inline uint32_t bpu_excep_reg(bpu_fusa_role_t role, uint32_t base, bpu_excep_type_t type)
{
	return (0x14u * ((uint32_t)type)) + base;
}

static inline void bpu_stl_writel(uint32_t val, uint64_t base, uint32_t offset)
{
	void *reg;

	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS] ## violation reason SYSSW_V_11.6_01
	reg = (void *)(base + offset);

	writel(val, reg);
}

static inline uint32_t bpu_stl_readl(uint64_t base, uint32_t offset)
{
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS] ## violation reason SYSSW_V_11.6_01
	return readl((void *)(base + offset));
}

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

struct platform_device *bpu_stl_init(void);

#endif
