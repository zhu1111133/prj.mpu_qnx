/***************************************************************************
* COPYRIGHT NOTICE
* Copyright 2019 Horizon Robotics, Inc.
* All rights reserved.
***************************************************************************/
#ifndef __ISP_STL_DIAG_H__
#define __ISP_STL_DIAG_H__ /*PRQA S 0603*/

#include <hobot_diag.h>
#include "system_types.h"
#include "isp_stl_fault.h"

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif /* __cplusplus */

#define ISP_VERSION (0x01000006u)

#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
#define ISP_HW0_FCHM_ID (37u)
#define ISP_HW1_FCHM_ID (38u)
#define ISP_HW2_FCHM_ID (39u)
#define ISP_HW3_FCHM_ID (40u)
#elif defined (CONFIG_ARCH_HOBOT_SOC_SIGIE)
#define ISP_HW0_FCHM_ID (12u)
#define ISP_HW1_FCHM_ID (13u)
#elif defined (CONFIG_ARCH_HOBOT_SOC_SIGIB)
#define ISP_HW0_FCHM_ID (12u)
#endif

#define MIN_SND_MS (1)
#define MAX_SND_MS (512)

extern int32_t isp_stl_diag_report_fault(uint32_t hw_id, uint32_t slot_id, uint32_t isp_fault, aid_module_t module_id);
extern int32_t isp_stl_diagnose_register(uint32_t hw_id);
extern int32_t isp_stl_diagnose_unregister(uint32_t hw_id);
#ifdef __QNX__
extern uint16_t isp_stl_get_module_id(uint32_t hw_id);
#endif


#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif /* __cplusplus */

#endif
