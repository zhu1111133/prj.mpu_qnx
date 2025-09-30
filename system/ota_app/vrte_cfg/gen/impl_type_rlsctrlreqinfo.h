#ifndef IMPL_TYPE_RLSCTRLREQINFO_H
#define IMPL_TYPE_RLSCTRLREQINFO_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    impl_type_rlsctrlreqinfo.h
 * \\authors This file was generated with VRTE DataTypes Generator 
 *
 **********************************************************************************************************************/
#include "impl_type_rlsfrontlampworkmodereq.h"
#include "impl_type_rlshudbrightnessreq.h"
#include "impl_type_rlslampswitchreason.h"
#include "impl_type_rlspanellampworkmodereq.h"
#include "impl_type_rlswindowctrlreq.h"
#include "impl_type_rlswiperworkmodereq.h"
#include "impl_type_rlsfrontlampreqvalidst.h"

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
// RULECHECKER_comment(1, 9, check_incomplete_data_member_construction, "This data type is generated from AUTOSAR, init values are neither intended nor applicable", true);
using RLSCtrlReqInfo = struct RLSCtrlReqInfo {
                          RLSWiperWorkModeReq m_RLSWiperWorkModeReq;
                          RLSPanelLampWorkModeReq m_RLSPanelLampWorkModeReq;
                          RLSFrontLampWorkModeReq m_RLSFrontLampWorkModeReq;
                          RLSFrontLampReqValidSt m_RLSFrontLampReqValidSt;
                          RLSLampSwitchReason m_RLSLampSwitchReason;
                          RLSHUDBrightnessReq m_RLSHUDBrightnessReq;
                          RLSWindowCtrlReq m_RLSWindowCtrlReq;
                        };

#endif

