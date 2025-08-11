#ifndef BPU_SYS_REG_H
#define BPU_SYS_REG_H

//-------------------------------------------------
//Register addr macro defines
//-------------------------------------------------
#define REG_BPU_SYS_REG_APM_SPU_RESETN           (0x0000U)
#define REG_BPU_SYS_REG_APM_SPU_CLK_ENA          (0x0004U)
#define REG_BPU_SYS_REG_APM_BOOTADDR_LO          (0x0008U)
#define REG_BPU_SYS_REG_APM_BOOTADDR_HI          (0x000CU)
#define REG_BPU_SYS_REG_SPU_BOOTADDR_LO          (0x0010U)
#define REG_BPU_SYS_REG_SPU_BOOTADDR_HI          (0x0014U)
#define REG_BPU_SYS_REG_APM_PLICADDR_LO          (0x0018U)
#define REG_BPU_SYS_REG_APM_PLICADDR_HI          (0x001CU)
#define REG_BPU_SYS_REG_SPU_PLICADDR_LO          (0x0020U)
#define REG_BPU_SYS_REG_SPU_PLICADDR_HI          (0x0024U)
//coverity[misra_c_2012_rule_5_4_violation:SUPPRESS], ## violation reason SYSSW_V_5.4_01
#define REG_BPU_SYS_REG_APM_PLIC_INT_CFG_LO      (0x0028U)
#define REG_BPU_SYS_REG_APM_PLIC_INT_CFG_HI      (0x002cU)
//coverity[misra_c_2012_rule_5_4_violation:SUPPRESS], ## violation reason SYSSW_V_5.4_01
#define REG_BPU_SYS_REG_APM_PLIC_INT_CFG_HI_1    (0x0030U)
//coverity[misra_c_2012_rule_5_4_violation:SUPPRESS], ## violation reason SYSSW_V_5.4_01
#define REG_BPU_SYS_REG_SPU_PLIC_INT_CFG_LO      (0x0034U)
#define REG_BPU_SYS_REG_SPU_PLIC_INT_CFG_HI      (0x0038U)
//coverity[misra_c_2012_rule_5_4_violation:SUPPRESS], ## violation reason SYSSW_V_5.4_01
#define REG_BPU_SYS_REG_SPU_PLIC_INT_CFG_HI_1    (0x003cU)
#define REG_BPU_SYS_REG_C906_STATUS              (0x0040U)
#define REG_BPU_SYS_REG_DM_CORE_UNAVAIL          (0x0044U)
#define REG_BPU_SYS_REG_WDT_PAUSE_CTRL           (0x0048U)
#define REG_BPU_SYS_REG_FUSA_CTRL                (0x004cU)
#define REG_BPU_SYS_REG_APM_SPU_FUSA_CTRL        (0x0050U)
#define REG_BPU_SYS_REG_FUSA_PARITY_INVERT       (0x0054U)
#define REG_BPU_SYS_REG_DUMMY0                   (0x0080U)
#define REG_BPU_SYS_REG_DUMMY1                   (0x0084U)
#define REG_BPU_SYS_REG_DUMMY2                   (0x0088U)
#define REG_BPU_SYS_REG_DUMMY3                   (0x008CU)
#define REG_BPU_SYS_REG_DUMMY4                   (0x0090U)
#define REG_BPU_SYS_REG_DUMMY5                   (0x0094U)
#define REG_BPU_SYS_REG_VERSION                  (0x0100U)
#define REG_BPU_SYS_REG_BC_ID                    (0x0300U)
#define REG_BPU_SYS_REG_HYP_AWMMUID              (0x0304U)
#define REG_BPU_SYS_REG_HYP_ARMMUID              (0x0308U)
#define REG_BPU_SYS_REG_VM0_AWMMUID              (0x030CU)
#define REG_BPU_SYS_REG_VM0_ARMMUID              (0x0310U)
#define REG_BPU_SYS_REG_VM1_AWMMUID              (0x0314U)
#define REG_BPU_SYS_REG_VM1_ARMMUID              (0x0318U)
#define REG_BPU_SYS_REG_CURRENT_VZ_STATE         (0x031CU)
#define REG_BPU_SYS_REG_STORE0_WDMA_CTRL         (0x0400U)
//coverity[misra_c_2012_rule_5_4_violation:SUPPRESS], ## violation reason SYSSW_V_5.4_01
#define REG_BPU_SYS_REG_STORE0_WDMA_CTRL_OUTS    (0x0404U)
#define REG_BPU_SYS_REG_STORE0_WDMA_STA          (0x0408U)
#define REG_BPU_SYS_REG_STORE1_WDMA_CTRL         (0x040cU)
//coverity[misra_c_2012_rule_5_4_violation:SUPPRESS], ## violation reason SYSSW_V_5.4_01
#define REG_BPU_SYS_REG_STORE1_WDMA_CTRL_OUTS    (0x0410U)
#define REG_BPU_SYS_REG_STORE1_WDMA_STA          (0x0414U)
#define REG_BPU_SYS_REG_LOAD0_RDMA_CTRL_0        (0x0418U)
//coverity[misra_c_2012_rule_5_4_violation:SUPPRESS], ## violation reason SYSSW_V_5.4_01
#define REG_BPU_SYS_REG_LOAD0_RDMA_CTRL_1        (0x041cU)
//coverity[misra_c_2012_rule_5_4_violation:SUPPRESS], ## violation reason SYSSW_V_5.4_01
#define REG_BPU_SYS_REG_LOAD0_RDMA_CTRL_OUTS_0   (0x0420U)
//coverity[misra_c_2012_rule_5_4_violation:SUPPRESS], ## violation reason SYSSW_V_5.4_01
#define REG_BPU_SYS_REG_LOAD0_RDMA_CTRL_OUTS_1   (0x0424U)
#define REG_BPU_SYS_REG_LOAD0_RDMA_STA           (0x0428U)
#define REG_BPU_SYS_REG_LOAD0_RDMA_STA_CH_OUTS_0  (0x042cU)
//coverity[misra_c_2012_rule_5_4_violation:SUPPRESS], ## violation reason SYSSW_V_5.4_01
#define REG_BPU_SYS_REG_LOAD0_RDMA_STA_CH_OUTS_1  (0x0430U)
#define REG_BPU_SYS_REG_LOAD1_RDMA_CTRL_0        (0x0434U)
//coverity[misra_c_2012_rule_5_4_violation:SUPPRESS], ## violation reason SYSSW_V_5.4_01
#define REG_BPU_SYS_REG_LOAD1_RDMA_CTRL_1        (0x0438U)
//coverity[misra_c_2012_rule_5_4_violation:SUPPRESS], ## violation reason SYSSW_V_5.4_01
#define REG_BPU_SYS_REG_LOAD1_RDMA_CTRL_OUTS_0   (0x043cU)
//coverity[misra_c_2012_rule_5_4_violation:SUPPRESS], ## violation reason SYSSW_V_5.4_01
#define REG_BPU_SYS_REG_LOAD1_RDMA_CTRL_OUTS_1   (0x0440U)
#define REG_BPU_SYS_REG_LOAD1_RDMA_STA           (0x0444U)
#define REG_BPU_SYS_REG_LOAD1_RDMA_STA_CH_OUTS_0  (0x0448U)
//coverity[misra_c_2012_rule_5_4_violation:SUPPRESS], ## violation reason SYSSW_V_5.4_01
#define REG_BPU_SYS_REG_LOAD1_RDMA_STA_CH_OUTS_1  (0x044cU)
#define REG_BPU_SYS_REG_ACU_RDMA_CTRL            (0x0450U)
#define REG_BPU_SYS_REG_ACU_RDMA_CTRL_OUTS       (0x0454U)
#define REG_BPU_SYS_REG_ACU_RDMA_STA             (0x0458U)
#define REG_BPU_SYS_REG_HPM_WDMA_CTRL_0          (0x045cU)
#define REG_BPU_SYS_REG_HPM_WDMA_CTRL_1          (0x0460U)
#define REG_BPU_SYS_REG_HPM_WDMA_CTRL_OUTS_0     (0x0464U)
//coverity[misra_c_2012_rule_5_4_violation:SUPPRESS], ## violation reason SYSSW_V_5.4_01
#define REG_BPU_SYS_REG_HPM_WDMA_CTRL_OUTS_1     (0x0468U)
#define REG_BPU_SYS_REG_HPM_WDMA_STA             (0x046cU)
#define REG_BPU_SYS_REG_HPM_WDMA_STA_CH_OUTS_0   (0x0470U)
//coverity[misra_c_2012_rule_5_4_violation:SUPPRESS], ## violation reason SYSSW_V_5.4_01
#define REG_BPU_SYS_REG_HPM_WDMA_STA_CH_OUTS_1   (0x0474U)
#define REG_BPU_SYS_REG_L2M_DMA_BASE_ADDR        (0x0480U)
#define REG_BPU_SYS_REG_PASSWORD                 (0x0FFCU)

#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
#define REG_BPU_CTRL_CLK0_EN_SET	(0x1004)
#define REG_BPU_CTRL_CLK1_EN_SET	(0x1014)
#define REG_BPU_CTRL_CLK0_EN_UNSET	(0x1008)
#define REG_BPU_CTRL_CLK1_EN_UNSET	(0x1018)
#define REG_BPU_CTRL_RST0_EN_SET	(0x1024)
#define REG_BPU_CTRL_RST1_EN_SET	(0x1034)
#define REG_BPU_CTRL_RST0_EN_UNSET	(0x1028)
#define REG_BPU_CTRL_RST1_EN_UNSET	(0x1038)
#define REG_BPU_CTRL_PASSWORD		(0x1FFC)
#endif

#ifndef CONFIG_ARCH_HOBOT_SOC_SIGIB
#define APM_SPU_RESETN_SET                       (0x00U)
#define APM_SPU_RESETN_UNSET                     (0x03U)
#define APM_SPU_CLK_ENA_SET                      (0x03U)
#else
#define APM_SPU_RESETN_SET                       (0x00U)
#define APM_SPU_RESETN_UNSET                     (0x01U)
#define APM_SPU_CLK_ENA_SET                      (0x01U)
#endif

#endif
