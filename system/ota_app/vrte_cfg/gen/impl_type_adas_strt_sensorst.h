#ifndef IMPL_TYPE_ADAS_STRT_SENSORST_H
#define IMPL_TYPE_ADAS_STRT_SENSORST_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    impl_type_adas_strt_sensorst.h
 * \\authors This file was generated with VRTE DataTypes Generator 
 *
 **********************************************************************************************************************/
#include "impl_type_gen_enum_calibrationsts.h"
#include "impl_type_gen_enum_systemsts.h"

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
// RULECHECKER_comment(1, 31, check_incomplete_data_member_construction, "This data type is generated from AUTOSAR, init values are neither intended nor applicable", true);
using ADAS_strt_SensorSt = struct ADAS_strt_SensorSt {
                              Gen_enum_SystemSts m_ADASSysSts;
                              Gen_enum_SystemSts m_FLCameraSysSts;
                              Gen_enum_CalibrationSts m_FLCameraCalSts;
                              Gen_enum_SystemSts m_FRCameraSysSts;
                              Gen_enum_CalibrationSts m_FRCameraCalSts;
                              Gen_enum_SystemSts m_RLCameraSysSts;
                              Gen_enum_CalibrationSts m_RLCameraCalSts;
                              Gen_enum_SystemSts m_RRCameraSysSts;
                              Gen_enum_CalibrationSts m_RRCameraCalSts;
                              Gen_enum_SystemSts m_RearCameraSysSts;
                              Gen_enum_CalibrationSts m_RearCameraCalSts;
                              Gen_enum_SystemSts m_FrontFarCameraSysSts;
                              Gen_enum_CalibrationSts m_FrontFarCameraCalSts;
                              Gen_enum_SystemSts m_FrontNearCameraSysSts;
                              Gen_enum_CalibrationSts m_FrontNearCameraCalSts;
                              Gen_enum_SystemSts m_MainLidarSysSts;
                              Gen_enum_CalibrationSts m_MainLidarCalSts;
                              Gen_enum_SystemSts m_FLLidarSysSts;
                              Gen_enum_CalibrationSts m_FLLidarCalSts;
                              Gen_enum_SystemSts m_FRLidarSysSts;
                              Gen_enum_CalibrationSts m_FRLidarCalSts;
                              Gen_enum_SystemSts m_SVSFrontCameraSysSts;
                              Gen_enum_SystemSts m_SVSLeftCameraSysSts;
                              Gen_enum_SystemSts m_SVSRightCameraSysSts;
                              Gen_enum_SystemSts m_SVSRearCameraSysSts;
                              Gen_enum_CalibrationSts m_SVSFrontCameraCalSts;
                              Gen_enum_CalibrationSts m_SVSLeftCameraCalSts;
                              Gen_enum_CalibrationSts m_SVSRightCameraCalSts;
                              Gen_enum_CalibrationSts m_SVSRearCameraCalSts;
                            };

#endif

