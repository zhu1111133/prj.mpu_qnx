#ifndef IMPL_TYPE_ADAS_STRT_ADVANCEPARKINGINFO_H
#define IMPL_TYPE_ADAS_STRT_ADVANCEPARKINGINFO_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    impl_type_adas_strt_advanceparkinginfo.h
 * \\authors This file was generated with VRTE DataTypes Generator 
 *
 **********************************************************************************************************************/
#include "impl_type_adas_val_parkingdist.h"
#include "impl_type_adas_enum_hpaactivechecksts.h"
#include "impl_type_adas_enum_hparequestapaui.h"
#include "impl_type_adas_enum_hpasts.h"
#include "impl_type_adas_enum_hpavparepalyremind.h"
#include "impl_type_adas_enum_parkingoperationresp.h"
#include "impl_type_adas_enum_vpadropoffposselectreq.h"
#include "impl_type_adas_enum_vpafunctiontype.h"
#include "impl_type_adas_enum_vpapickupposselectreq.h"
#include "impl_type_adas_enum_vpasts.h"
#include "impl_type_adas_enum_vpawarninginfo.h"
#include "impl_type_adas_val_parkingprogressbarind.h"
#include "impl_type_adas_val_slotid.h"
#include "impl_type_gen_enum_availablests.h"
#include "impl_type_gen_val_id.h"
#include "impl_type_adas_strt_egopose.h"
#include "impl_type_adas_strt_hpausedata.h"
#include "impl_type_adas_arr_trajectorypoint.h"

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
// RULECHECKER_comment(1, 24, check_incomplete_data_member_construction, "This data type is generated from AUTOSAR, init values are neither intended nor applicable", true);
using ADAS_strt_AdvanceParkingInfo = struct ADAS_strt_AdvanceParkingInfo {
                                        ADAS_enum_HPASts m_HPASts;
                                        ADAS_val_SlotID m_HPASearchOnWaySelectSlotID;
                                        ADAS_strt_HpaUseData m_HPAUseData;
                                        ADAS_enum_VPAWarningInfo m_VPAWarningInfo;
                                        Gen_val_ID m_HPAPathSelectIDInd;
                                        ADAS_enum_HPAVPARepalyRemind m_HPAVPARepalyRemind;
                                        ADAS_arr_TrajectoryPoint m_HPAVPATrajectory;
                                        ADAS_enum_ParkingOperationResp m_HpaOperationResp;
                                        ADAS_strt_EgoPose m_HpaEgoVehPos;
                                        Gen_enum_AvailableSts m_VPADropOffVld;
                                        Gen_enum_AvailableSts m_VPAPickUpVld;
                                        Gen_enum_AvailableSts m_VPASelfMapBuildVld;
                                        ADAS_val_ParkingProgressBarInd m_VPAProcessBarInd;
                                        Gen_enum_AvailableSts m_VPAVld;
                                        ADAS_enum_VPAPickUpPosSelectReq m_VPAPickUpPosSelectReq;
                                        ADAS_enum_VPADropOffPosSelectReq m_VPADropOffPosSelectReq;
                                        ADAS_enum_VPASts m_VPASts;
                                        ADAS_enum_VPAFunctionType m_VPAFuncTypeFb;
                                        ADAS_val_ParkingDist m_VPARemainingDist;
                                        ADAS_enum_HPARequestAPAUI m_HPARequestAPAUI;
                                        ADAS_enum_HpaActiveCheckSts m_HpaActiveCheckSts;
                                        Gen_enum_AvailableSts m_HPAReplayRecAvl;
                                      };

#endif

