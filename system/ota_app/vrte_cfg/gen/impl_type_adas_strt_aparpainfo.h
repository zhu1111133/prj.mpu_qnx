#ifndef IMPL_TYPE_ADAS_STRT_APARPAINFO_H
#define IMPL_TYPE_ADAS_STRT_APARPAINFO_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    impl_type_adas_strt_aparpainfo.h
 * \\authors This file was generated with VRTE DataTypes Generator 
 *
 **********************************************************************************************************************/
#include "impl_type_adas_val_parkingdist.h"
#include "impl_type_adas_enum_apaactivefuncind.h"
#include "impl_type_adas_enum_aparpasts.h"
#include "impl_type_adas_enum_parkindirectionsts.h"
#include "impl_type_adas_enum_parkingoperationresp.h"
#include "impl_type_adas_enum_parkoutdirectionst.h"
#include "impl_type_adas_enum_picpoctype.h"
#include "impl_type_adas_val_slotid.h"
#include "impl_type_gen_enum_availablests.h"
#include "impl_type_gen_enum_validitystatus.h"
#include "impl_type_adas_strt_egopose.h"
#include "impl_type_adas_arr_trajectorypoint.h"
#include "impl_type_adas_strt_apatargetslotinfo.h"

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
// RULECHECKER_comment(1, 23, check_incomplete_data_member_construction, "This data type is generated from AUTOSAR, init values are neither intended nor applicable", true);
using ADAS_strt_APARPAInfo = struct ADAS_strt_APARPAInfo {
                                ADAS_enum_ParkingOperationResp m_ApaOperationResp;
                                ADAS_enum_ApaRpaSts m_ApaRpaSts;
                                ADAS_enum_PicPocType m_ParkingTypeSelectFb;
                                ADAS_enum_ParkinDirectionSts m_ParkinDirectionSts;
                                Gen_enum_AvailableSts m_FreeParkSlotAvaSts;
                                ADAS_enum_ParkOutDirectionSt m_ParkOutDirectionSt;
                                Gen_enum_ValidityStatus m_POCFLParallelSts;
                                Gen_enum_ValidityStatus m_POCFLCorssSts;
                                Gen_enum_ValidityStatus m_POCFRParallelSts;
                                Gen_enum_ValidityStatus m_POCFRCrossSts;
                                Gen_enum_ValidityStatus m_POCFrontCrossSts;
                                Gen_enum_ValidityStatus m_POCRearCrossSts;
                                Gen_enum_ValidityStatus m_POCRLCrossSts;
                                Gen_enum_ValidityStatus m_POCRRCrossSts;
                                ADAS_enum_APAActiveFuncInd m_APAActiveFuncInd;
                                ADAS_val_SlotID m_ApaSelectIDInd;
                                ADAS_val_ParkingDist m_ParkingStopDist;
                                ADAS_arr_TrajectoryPoint m_APARPATrajectory;
                                Gen_enum_AvailableSts m_RpaAvaliableStatus;
                                ADAS_strt_EgoPose m_ApaEgoVehPos;
                                ADAS_strt_ApaTargetSlotInfo m_ApaTargetSlotInfo;
                              };

#endif

