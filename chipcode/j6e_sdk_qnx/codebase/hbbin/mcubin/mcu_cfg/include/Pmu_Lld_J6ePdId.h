/*======================================================================================================================
 *  COPYRIGHT NOTICE
 *
 *  Copyright (C) 2023-2025 Horizon Robotics, Inc.
 *
 *  All Rights Reserved.
 *
 *  This program contains proprietary information belonging to Horizon Robotics. Passing on and copying of this
 *  document, use and communication of its contents is not permitted without prior written authorization.
========================================================================================================================
 *  Project              : J6
 *  Platform             : CORTEXR
 *  Peripheral           : MCU
 *  Dependencies         : NONE
 *
 *  SW Version           :
 *  Build Version        :
 *  Author               :
 *  Vendor               : Horizon Robotics
 *
 *  Autosar Version      : 4.4.0
 *  Autosar Revision     : ASR_REL_4_4_REV_0000
 *  Autosar Conf.Variant :
======================================================================================================================*/
/**
 * @file  Pmu_Lld_J6ePdId.h
 *
 * @NO{S01E13C05}
 * @ASIL{D}
 * @brief    Pmu Power Domain Id
 */

#ifndef PMU_LLD_J6EPDID_H
#define PMU_LLD_J6EPDID_H

#ifdef __cplusplus
extern "C"{
#endif
#ifdef  SOC_CHIP_ID_J6E
/*======================================================================================================================
 *                                                   INCLUDE FILES
======================================================================================================================*/

/*======================================================================================================================
 *                                          SOURCE FILE VERSION INFORMATION
======================================================================================================================*/


/*======================================================================================================================
 *                                                       MACROS
======================================================================================================================*/
/*PowerDomain DEV SUBSYSTEM ID*/
#define     PD_SUB_AON      1U
#define     PD_SUB_MCU      2U
#define     PD_SUB_TOP      3U
#define     PD_SUB_DDR      4U
#define     PD_SUB_L2SRAM   5U
#define     PD_SUB_CPU      6U
#define     PD_SUB_BPU      7U
#define     PD_SUB_LSPERI   8U
#define     PD_SUB_HSPERI   9U
#define     PD_SUB_CAM      10U
#define     PD_SUB_VIDEO    11U
#define     PD_SUB_VDSP     12U
#define     PD_SUB_GPU      13U
#define     PD_SUB_CMN      14U

/*PowerDomain DEV CLUSTER ID*/
#define     PD_ID_CLUST_TOP      0U
#define     PD_ID_CLUST_ID0      1U
#define     PD_ID_CLUST_ID1      2U
#define     PD_ID_CLUST_ID2      3U
#define     PD_ID_CLUST_ID3      4U
#define     PD_ID_CLUST_ID4      5U
#define     PD_ID_CLUST_ID5      6U

/*PowerDomain DEV CORE ID*/
#define     PD_ID_CORE_TOP      0U
#define     PD_ID_CORE_ID0      1U
#define     PD_ID_CORE_ID1      2U
#define     PD_ID_CORE_ID2      3U
#define     PD_ID_CORE_ID3      4U
#define     PD_ID_CORE_ID4      5U
#define     PD_ID_CORE_ID5      6U

/** @brief Autogen:MACRO_PD_CLUSTER_NO                                                                  */
#define PD_CLUSTER_DEV_NO       14U

/** @brief Autogen:MACRO_PD_CLUSTER_CORE_NO                                                            */
#define PD_ID_DEV_NO ((uint32_t)24)

/** @brief Autogen:MACRO_PD_CLUSTER_CORE_NO                                                            */
#define PD_CLUSTER_DDR_TOP_DEV_NO        3U
#define PD_CLUSTER_CPU_CLUST0_DEV_NO     5U
#define PD_CLUSTER_CPU_CLUST1_DEV_NO     3U
#define PD_CLUSTER_BPU_CLUST0_DEV_NO     1U
#define PD_CLUSTER_TOP_TOP_DEV_NO        1U
#define PD_CLUSTER_LSPERI_TOP_DEV_NO     1U
#define PD_CLUSTER_HSPERI_TOP_DEV_NO     1U
#define PD_CLUSTER_CAM_TOP_DEV_NO        3U
#define PD_CLUSTER_VIDEO_TOP_DEV_NO      1U
#define PD_CLUSTER_VDSP_TOP_DEV_NO       1U
#define PD_CLUSTER_GPU_TOP_DEV_NO        1U
#define PD_CLUSTER_MCU_TOP_DEV_NO        4U
#define PD_CLUSTER_AON_TOP_DEV_NO        1U

#define PD_ID_SUB_OFFSET      8U
#define PD_ID_CLUST_OFFSET    4U

#define PD_ID_NONE            0U

/** @brief Autogen:MACRO_PD_ID                                                                  */
/** @brief power domain cluster subsystem:DDR SYS */
#define PD_ID_DDR_TOP_C0 ((uint32_t)((PD_SUB_DDR << PD_ID_SUB_OFFSET) + (PD_ID_CLUST_TOP << PD_ID_CLUST_OFFSET) + PD_ID_CORE_ID0))
#define PD_ID_DDR_TOP_C1 ((uint32_t)((PD_SUB_DDR << PD_ID_SUB_OFFSET) + (PD_ID_CLUST_TOP << PD_ID_CLUST_OFFSET) + PD_ID_CORE_ID1))
#define PD_ID_DDR_TOP_C2 ((uint32_t)((PD_SUB_DDR << PD_ID_SUB_OFFSET) + (PD_ID_CLUST_TOP << PD_ID_CLUST_OFFSET) + PD_ID_CORE_ID2))
#define PD_ID_DDR_TOP_BASE (PD_ID_DDR_TOP_C0)

/** @brief power domain cluster subsystem:cpu0 SYS */
#define PD_ID_CPU_CLUST0_TOP ((uint32_t)((PD_SUB_CPU << PD_ID_SUB_OFFSET) + (PD_ID_CLUST_ID0 << PD_ID_CLUST_OFFSET) + PD_ID_CORE_TOP))
#define PD_ID_CPU_CLUST0_C0 ((uint32_t)((PD_SUB_CPU << PD_ID_SUB_OFFSET) + (PD_ID_CLUST_ID0 << PD_ID_CLUST_OFFSET) + PD_ID_CORE_ID0))
#define PD_ID_CPU_CLUST0_C1 ((uint32_t)((PD_SUB_CPU << PD_ID_SUB_OFFSET) + (PD_ID_CLUST_ID0 << PD_ID_CLUST_OFFSET) + PD_ID_CORE_ID1))
#define PD_ID_CPU_CLUST0_C2 ((uint32_t)((PD_SUB_CPU << PD_ID_SUB_OFFSET) + (PD_ID_CLUST_ID0 << PD_ID_CLUST_OFFSET) + PD_ID_CORE_ID2))
#define PD_ID_CPU_CLUST0_C3 ((uint32_t)((PD_SUB_CPU << PD_ID_SUB_OFFSET) + (PD_ID_CLUST_ID0 << PD_ID_CLUST_OFFSET) + PD_ID_CORE_ID3))
#define PD_ID_CPU_CLUST0_BASE (PD_ID_CPU_CLUST0_TOP)

/** @brief power domain cluster subsystem:cpu1 SYS */
#define PD_ID_CPU_CLUST1_TOP ((uint32_t)((PD_SUB_CPU << PD_ID_SUB_OFFSET) + (PD_ID_CLUST_ID1 << PD_ID_CLUST_OFFSET) + PD_ID_CORE_TOP))
#define PD_ID_CPU_CLUST1_C0 ((uint32_t)((PD_SUB_CPU << PD_ID_SUB_OFFSET) + (PD_ID_CLUST_ID1 << PD_ID_CLUST_OFFSET) + PD_ID_CORE_ID0))
#define PD_ID_CPU_CLUST1_C1 ((uint32_t)((PD_SUB_CPU << PD_ID_SUB_OFFSET) + (PD_ID_CLUST_ID1 << PD_ID_CLUST_OFFSET) + PD_ID_CORE_ID1))
#define PD_ID_CPU_CLUST1_BASE (PD_ID_CPU_CLUST1_TOP)

/** @brief power domain cluster subsystem:bpu0 SYS */
#define PD_ID_BPU_CLUST0_TOP ((uint32_t)((PD_SUB_BPU << PD_ID_SUB_OFFSET) + (PD_ID_CLUST_ID0 << PD_ID_CLUST_OFFSET) + PD_ID_CORE_TOP))
#define PD_ID_BPU_CLUST0_BASE (PD_ID_BPU_CLUST0_TOP)

/** @brief power domain cluster subsystem:top SYS */
#define PD_ID_TOP_TOP ((uint32_t)((PD_SUB_TOP << PD_ID_SUB_OFFSET) + (PD_ID_CLUST_TOP << PD_ID_CLUST_OFFSET) + PD_ID_CORE_TOP))
#define PD_ID_TOP_TOP_BASE (PD_ID_TOP_TOP)

/** @brief power domain cluster subsystem:lsperi SYS */
#define PD_ID_LSPERI_TOP ((uint32_t)((PD_SUB_LSPERI << PD_ID_SUB_OFFSET) + (PD_ID_CLUST_TOP << PD_ID_CLUST_OFFSET) + PD_ID_CORE_TOP))
#define PD_ID_LSPERI_TOP_BASE (PD_ID_LSPERI_TOP)

/** @brief power domain cluster subsystem:hsperi SYS */
#define PD_ID_HSPERI_TOP ((uint32_t)((PD_SUB_HSPERI << PD_ID_SUB_OFFSET) + (PD_ID_CLUST_TOP << PD_ID_CLUST_OFFSET) + PD_ID_CORE_TOP))
#define PD_ID_HSPERI_TOP_BASE (PD_ID_HSPERI_TOP)

/** @brief power domain cluster subsystem:cam SYS */
#define PD_ID_CAM_TOP ((uint32_t)((PD_SUB_CAM << PD_ID_SUB_OFFSET) + (PD_ID_CLUST_TOP << PD_ID_CLUST_OFFSET) + PD_ID_CORE_TOP))
#define PD_ID_CAM_CPE0 ((uint32_t)((PD_SUB_CAM << PD_ID_SUB_OFFSET) + (PD_ID_CLUST_TOP << PD_ID_CLUST_OFFSET) + PD_ID_CORE_ID0))
#define PD_ID_CAM_CPE1 ((uint32_t)((PD_SUB_CAM << PD_ID_SUB_OFFSET) + (PD_ID_CLUST_TOP << PD_ID_CLUST_OFFSET) + PD_ID_CORE_ID1))
#define PD_ID_CAM_TOP_BASE (PD_ID_CAM_TOP)


/** @brief power domain cluster subsystem:cmn SYS */
#define PD_ID_CMN_TOP ((uint32_t)((PD_SUB_CMN << PD_ID_SUB_OFFSET) + (PD_ID_CLUST_TOP << PD_ID_CLUST_OFFSET) + PD_ID_CORE_TOP))
#define PD_ID_CMN_TOP_BASE (PD_ID_CMN_TOP)


/** @brief power domain cluster subsystem:video SYS */
#define PD_ID_VIDEO_TOP ((uint32_t)((PD_SUB_VIDEO << PD_ID_SUB_OFFSET) + (PD_ID_CLUST_TOP << PD_ID_CLUST_OFFSET) + PD_ID_CORE_TOP))
#define PD_ID_VIDEO_TOP_BASE (PD_ID_VIDEO_TOP)

/** @brief power domain cluster subsystem:vdsp SYS */
#define PD_ID_VDSP_TOP ((uint32_t)((PD_SUB_VDSP << PD_ID_SUB_OFFSET) + (PD_ID_CLUST_TOP << PD_ID_CLUST_OFFSET) + PD_ID_CORE_TOP))
#define PD_ID_VDSP_TOP_BASE (PD_ID_VDSP_TOP)

/** @brief power domain cluster subsystem:gpu SYS */
#define PD_ID_GPU_TOP ((uint32_t)((PD_SUB_GPU << PD_ID_SUB_OFFSET) + (PD_ID_CLUST_TOP << PD_ID_CLUST_OFFSET) + PD_ID_CORE_TOP))
#define PD_ID_GPU_TOP_BASE (PD_ID_GPU_TOP)

/** @brief power domain cluster subsystem:mcu SYS */
#define PD_ID_MCU_C0_SEC ((uint32_t)((PD_SUB_MCU << PD_ID_SUB_OFFSET) + (PD_ID_CLUST_TOP << PD_ID_CLUST_OFFSET) + PD_ID_CORE_ID0))
#define PD_ID_MCU_C1_XCU ((uint32_t)((PD_SUB_MCU << PD_ID_SUB_OFFSET) + (PD_ID_CLUST_ID0 << PD_ID_CLUST_OFFSET) + PD_ID_CORE_ID0))
#define PD_ID_MCU_C2     ((uint32_t)((PD_SUB_MCU << PD_ID_SUB_OFFSET) + (PD_ID_CLUST_ID1 << PD_ID_CLUST_OFFSET) + PD_ID_CORE_ID1))
#define PD_ID_MCU_C3     ((uint32_t)((PD_SUB_MCU << PD_ID_SUB_OFFSET) + (PD_ID_CLUST_ID1 << PD_ID_CLUST_OFFSET) + PD_ID_CORE_ID0))
#define PD_ID_MCU_CLUST0_BASE (PD_ID_MCU_C1_XCU)
#define PD_ID_MCU_CLUST1_BASE (PD_ID_MCU_C2)
#define PD_ID_MCU_TOP_BASE (PD_ID_MCU_C0_SEC)

/** @brief power domain cluster subsystem:aon SYS */
#define PD_ID_AON_TOP ((uint32_t)((PD_SUB_AON << PD_ID_SUB_OFFSET) + (PD_ID_CLUST_TOP << PD_ID_CLUST_OFFSET) + PD_ID_CORE_TOP))
#define PD_ID_AON_TOP_BASE (PD_ID_AON_TOP)

/*======================================================================================================================
 *                                        TYPEDEFS (STRUCTURES, UNIONS, ENUMS)
======================================================================================================================*/


#endif /*#ifdef  SOC_CHIP_ID_J6E*/
#ifdef __cplusplus
}
#endif

#endif /* PMU_LLD_J6EPDID_H */

