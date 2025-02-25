#ifndef FAULTEVENT_TYPE_HPP
#define FAULTEVENT_TYPE_HPP

#include "vfc/core/vfc_config.hpp"
#include "vfc/core/vfc_types.hpp"
#include <stdint.h>

namespace Degrade
{
    enum class EFaultEventId : vfc::uint16_t
    {
        //----------------sensor abstraction begin ------------------------
        FAULT_PAS_SYSTEM_STATE_ALL,
        FAULT_PAS_SYSTEM_STATE_FRONT,
        FAULT_PAS_SYSTEM_STATE_REAR,
        FAULT_TIMESTAMP_STATUS,
        FAULT_EPB_R_1_FLTLVL,
        FAULT_LHFPULSECOUNTERFAILSTS,
        FAULT_LHRPULSECOUNTERFAILSTS,
        FAULT_RHFPULSECOUNTERFAILSTS,
        FAULT_RHRPULSECOUNTERFAILSTS,
        FAULT_TOSIONBARTORQUEVALID,
        FAULT_FCM_2_AVL,
        FAULT_ASU_1_ASUSYSFAILRSTS,
        FAULT_BNCM_4_BLEERRSTATUS,
        FAULT_NOTIFYTRUNLIGHTFAULTS,
        FAULT_NOTIFYLOWBEAMFAULTS,
        FAULT_NOTIFYHIGHBEAMFAULTS,
        FAULT_NOTIFYBRKLIGHTFAULTS,
        FAULT_NOTIFYDMSMONITORSTS,
        FAULT_USS_TIMESYNC_ERROR,
        //----------------sensor abstraction End ------------------------

        //----------------calibration begin ------------------------
        FAULT_CALIB_DATA_INVALID_FL,
        FAULT_CALIB_DATA_INVALID_LL,
        FAULT_CALIB_DATA_INVALID_RL,
        FAULT_CALIB_DATA_INVALID_FWC,
        FAULT_CALIB_DATA_INVALID_FNC,
        FAULT_CALIB_DATA_INVALID_FLC,
        FAULT_CALIB_DATA_INVALID_FRC,
        FAULT_CALIB_DATA_INVALID_RLC,
        FAULT_CALIB_DATA_INVALID_RRC,
        FAULT_CALIB_DATA_INVALID_RC,
        FAULT_CALIB_DATA_INVALID_FCSVC,
        FAULT_CALIB_DATA_INVALID_RCSVC,
        FAULT_CALIB_DATA_INVALID_LSSVC,
        FAULT_CALIB_DATA_INVALID_RSSVC,
        FAULT_CALIB_RESULT_INVALID_FL,
        FAULT_CALIB_RESULT_INVALID_LL,
        FAULT_CALIB_RESULT_INVALID_RL,
        FAULT_CALIB_RESULT_INVALID_FWC,
        FAULT_CALIB_RESULT_INVALID_FNC,
        FAULT_CALIB_RESULT_INVALID_FLC,
        FAULT_CALIB_RESULT_INVALID_FRC,
        FAULT_CALIB_RESULT_INVALID_RLC,
        FAULT_CALIB_RESULT_INVALID_RRC,
        FAULT_CALIB_RESULT_INVALID_RC,
        FAULT_CALIB_RESULT_INVALID_FCSVC,
        FAULT_CALIB_RESULT_INVALID_RCSVC,
        FAULT_CALIB_RESULT_INVALID_LSSVC,
        FAULT_CALIB_RESULT_INVALID_RSSVC,
        FAULT_CALIB_DIFF_LARGE_FL,
        FAULT_CALIB_DIFF_LARGE_LL,
        FAULT_CALIB_DIFF_LARGE_RL,
        FAULT_CALIB_DIFF_LARGE_FWC,
        FAULT_CALIB_DIFF_LARGE_FNC,
        FAULT_CALIB_DIFF_LARGE_FLC,
        FAULT_CALIB_DIFF_LARGE_FRC,
        FAULT_CALIB_DIFF_LARGE_RLC,
        FAULT_CALIB_DIFF_LARGE_RRC,
        FAULT_CALIB_DIFF_LARGE_RC,
        FAULT_CALIB_DIFF_LARGE_FCSVC,
        FAULT_CALIB_DIFF_LARGE_RCSVC,
        FAULT_CALIB_DIFF_LARGE_LSSVC,
        FAULT_CALIB_DIFF_LARGE_RSSVC,
        FAULT_CALIB_PRE_CONDITION_NOT_MEET,
        FAULT_CALIB_SENSOR_INSTALL_UNKNOWN,
        FAULT_CALIB_CAMERA_INTRINSIC_INVALID_FWC,
        FAULT_CALIB_CAMERA_INTRINSIC_INVALID_FNC,
        FAULT_CALIB_CAMERA_INTRINSIC_INVALID_FLC,
        FAULT_CALIB_CAMERA_INTRINSIC_INVALID_FRC,
        FAULT_CALIB_CAMERA_INTRINSIC_INVALID_RLC,
        FAULT_CALIB_CAMERA_INTRINSIC_INVALID_RRC,
        FAULT_CALIB_CAMERA_INTRINSIC_INVALID_RC,
        FAULT_CALIB_CAMERA_INTRINSIC_INVALID_FCSVC,
        FAULT_CALIB_CAMERA_INTRINSIC_INVALID_RCSVC,
        FAULT_CALIB_CAMERA_INTRINSIC_INVALID_LSSVC,
        FAULT_CALIB_CAMERA_INTRINSIC_INVALID_RSSVC,
        FAULT_CALIB_VEHICLE_INFO_NOT_EXIST,
        FAULT_CALIB_TARGET_INVALID,
        //----------------calibration End ------------------------

        //----------------xLoc begin ------------------------
        //HVM
        FAULT_PER_HVM_YAW_RATE_OFFSET_NOT_CONFIRMED,
        FAULT_PER_HVM_VELOCITY_TIRE_SIZE_ALIGNMENT_UNSTEADY,
        FAULT_PER_HVM_SERVICE_OOS,
        //VHM
        FAULT_VHMWICFAILURE,
        FAULT_VHMOUTPUTCHECKFAILED,

        //APA SLAM
        FAULT_APASLAM_INIT_FAILED,
        FAULT_APASLAM_TIME_STAMP_SYNC_ERROR,
        //LOCAL
        FAULT_LOCALIMUINPUTERROR,
        FAULT_LOCALFILTERERROR,
        //GLOBAL
        FAULT_GLOBALPOSENOTINIT,
        FAULT_GLOBALPOSEOUTPUTERROR,
        FAULT_INSINPUTERROR,
        FAULT_LOCALPOSEINPUTERROR,
        FAULT_VIPERINPUTERROR,
        FAULT_MAPINPUTERROR,
        FAULT_VIPERTIMELANTENCYERROR,
        FAULT_MAPPROJECTIONERROR,
        FAULT_VHMWICTIMESTAMP_ERROR,
        FAULT_VHMPERSISTENCY_CRC_ERROR,
        //----------------xLoc End ------------------------

        //----------------DrivingMap begin ------------------------
        FAULT_NISDK_INIT_ERROR,
        FAULT_NISDK_STATUS_ERROR,
        FAULT_HDMAPDATA_DISK_INSUFFICIENT,
        FAULT_HDMAPDATA_FILE_DAMAGE,
        FAULT_HDMAPDATA_FILE_MISSING,
        FAULT_HDMAPDATA_PERMISSION_ERROR,
        FAULT_HDMAPDATA_ROLLBACK_FAILED,
        FAULT_HDMAPDATA_NOT_REGISTERED,
        //----------------DrivingMap end ------------------------

        //----------------MotionCtl begin ------------------------
        FAULT_PLANNING_INPUT_ERROR,
        FAULT_LOCAL_LOC_INPUT_ERROR,
        FAULT_TIME_LANTENCY_ERROR,
        FAULT_VMC_INIT_ERROR,
        //----------------MotionCtl end ------------------------

        //----------------parkingmapFaultEvent begin ------------------------
        FAULT_ONBOARD_MAPPING_INITERROR,
        FAULT_ONBOARD_MAPPING_MAPODDERROR,
        FAULT_ONBOARD_MAPPING_MAPBUILDINGERROR,
        FAULT_ONBOARD_MAPPING_MAPSAVINGERROR,
        FAULT_HPA_MAP_SERVICE_INITERROR,
        FAULT_HPA_MAP_SERVICE_GLOBALLOCINPUTERROR,
        FAULT_HPA_MAP_SERVICE_VIPERINPUTERROR,
        FAULT_HPA_MAP_SERVICE_RELOCPOSEOUTPUTERROR,
        FAULT_HPA_MAP_SERVICE_FUSIONOUTPUTERROR,
        //----------------parkingmapFaultEvent end ------------------------

        //----------------weride begin ------------------------
        //weride Planner fault
        FAULT_PREDICTION_INPUT_FRAME_DROP,
        FAULT_PLANNING_INPUT_FRAME_DROP,
        //weride Viper fault
        FAULT_FRONT_WIDE_CAMERA_INPUT_ABNORMAL,
        FAULT_FRONT_NARROW_CAMERA_INPUT_ABNORMAL,
        FAULT_LEFT_FRONT_CAMERA_INPUT_ABNORMAL,
        FAULT_RIGHT_FRONT_CAMERA_INPUT_ABNORMAL,
        FAULT_LEFT_BACK_CAMERA_INPUT_ABNORMAL,
        FAULT_RIGHT_BACK_CAMERA_INPUT_ABNORMAL,
        FAULT_BACK_CAMERA_INPUT_ABNORMAL,
        FAULT_VIPER_OBSTACLE_MODULE_ABNORMAL,
        FAULT_VIPER_LANE_DETECTION_MODULE_ABNORMAL,
        FAULT_VIPER_TRAFFIC_LIGHT_MODULE_ABNORMAL,
        FAULT_VIPER_LANE_MARKING_MODULE_ABNORMAL,
        FAULT_VIPER_TRAFFIC_SIGN_MODULE_ABNORMAL,
        FAULT_VIPER_ODD_MODULE_ABNORMAL,
        FAULT_FRONT_WIDE_CAMERA_BLINDNESS,
        FAULT_FRONT_NARROW_CAMERA_BLINDNESS,
        FAULT_LEFT_FRONT_CAMERA_BLINDNESS,
        FAULT_RIGHT_FRONT_CAMERA_BLINDNESS,
        FAULT_LEFT_BACK_CAMERA_BLINDNESS,
        FAULT_RIGHT_BACK_CAMERA_BLINDNESS,
        FAULT_BACK_CAMERA_BLINDNESS,
        FAULT_WRCAMERA_CALIBRATION_DATA_ERROR,
        //weride Liper fault
        FAULT_M1_TIMESTAMP_ABNORMAL,
        FAULT_LIDAR_SENSOR_PARTIALLY_BLOCKED,
        FAULT_WRLIDAR_CALIBRATION_DATA_ERROR,
        //----------------weride end ------------------------


        //----------------dynamic fusion begin ------------------------
        FAULT_FRM_1_OBJHD_OBJDETFAIL,
        FAULT_FRL_LCR_HDR_RADAR_STATUS,
        FAULT_FRR_RCR_HDR_RADAR_STATUS,
        FAULT_RRL_LCR_HDR_RADAR_STATUS,
        FAULT_RRR_RCR_HDR_RADAR_STATUS,
        FAULT_LIDAR_TIMEOUT,    //Not uesed, can be deleted
        FAULT_VIPER_DRIVING_TIMEOUT,
        FAULT_VIPER_PARKING_TIMEOUT,
        FAULT_RADAR_FC_TIMEOUT,
        FAULT_RADAR_FL_TIMEOUT,
        FAULT_RADAR_FR_TIMEOUT,
        FAULT_RADAR_RL_TIMEOUT,
        FAULT_RADAR_RR_TIMEOUT,
        FAULT_LOCAL_LOC_TIMEOUT,
        FAULT_XLOC_EGO_POSE_TIMEOUT,     //Not uesed, can be deleted
        FAULT_ZERO_ID_TRACK_EXISTS,
        FAULT_FRONT_RADAR_TIMESYNC_ERROR,
        FAULT_FRONTLEFT_RADAR_TIMESYNC_ERROR,
        FAULT_FRONTRIGHT_RADAR_TIMESYNC_ERROR,
        FAULT_REARLEFT_RADAR_TIMESYNC_ERROR,
        FAULT_REARRIGHT_RADAR_TIMESYNC_ERROR,
        //----------------dynamic fusion end ------------------------

        //----------------static fusion begin ------------------------
        //lan fusion
        FAULT_VIPERLANEERROR,
        FAULT_VIPERROADEDGEERROR,
        FAULT_MAPERROR,
        FAULT_GLOBALLOCERROR,
        FAULT_LOCALLOCERROR,
        FAULT_TIMESYNCERROR,
        //freespace fusion
        FAULT_FREESPACEFUSIONALGERROR,
        //contour
        FAULT_VIPERSEMSEGERROR,
        FAULT_CONTOUR_VIPERFREESPACEERROR,
        FAULT_VIPERDEPTHIMAGEERROR,
        FAULT_VIPERROADMARKERERROR,
        FAULT_USSPOINTCLOUDERROR,
        FAULT_CONTOUR_LOCALIZATIONERROR,
        FAULT_CONTOUR_TIMESYNCFAILERROR,
        FAULT_CONTOURFUSIONALGERROR,
        //----------------static fusion end ------------------------

        //----------------hpaPlanning begin ------------------------
        //HPA
        FAULT_ASW_SCE_MGR_CONF_FILE_PARSE_ERROR,
        FAULT_ASW_MOTION_INPUT_FAULT,
        //L2 Driving
        FAULT_ASW_ALC_CONF_FILE_READ_ERROR,
        //----------------hpaPlanning end ------------------------
        
        //----------------planning safety begin ------------------------
        FAULT_ASW_OCP_INVALID_INPUT,
        //----------------planning safety end ------------------------

        //----------------hpaprediction begin ------------------------
        //----------------hpaprediction end ------------------------

        //----------------apa begin ------------------------
        FAULT_APA_PLANNING_ERROR,
        FAULT_PSS_ERROR,
        //----------------apa end ------------------------

        //----------------viper parking begin ------------------------
        FAULT_PARKINGVIPER_OUT_OF_ODD,
        FAULT_PARKINGVIPER_FRONT_WIDE_BLOCK,
        FAULT_PARKINGVIPER_FRONT_NRC_BLOCK,
        FAULT_PARKINGVIPER_REAR_NRC_BLOCK,
        FAULT_PARKINGVIPER_LEFT_NRC_BLOCK,
        FAULT_PARKINGVIPER_RIGHT_NRC_BLOCK,
        FAULT_CAMERA_CALIBRATION_DATA_ERROR,
        FAULT_LIDAR_CALIBRATION_DATA_ERROR,
        //----------------viper parking end ------------------------

        //----------------esme begin----------------------
        // esme supervised faultevent go through esmeifgateway,configed in EVM directly
        //FAULT_SensorAbstraction_alive,
        //FAULT_NetComGatewayMaster_alive,
        //FAULT_VhmProvider_alive,
        //FAULT_Odom_alive,
        //FAULT_PlanningSafety_alive,
        //FAULT_FctStateMachine_alive,
        //FAULT_SafetyFusion_alive,
        //FAULT_SafetyFusion_Deadline,
        //----------------esme end------------------------

        //----------------safety fusion begin----------------------
        FAULT_LOW_PRIORITY_TRACK_DELETED_SAFETY_FUSION,
        FAULT_NEW_TRACK_DELETED_SAFETY_FUSION,
        FAULT_SENSOR_TIMESTAMP_CROSSCHECK_FAILED,
        FAULT_USS_out_of_range_FOV,
        //----------------esme end------------------------

        //20240222
        //DF
        FAULT_DRIVING_LIPER_TIMEOUT,
        FAULT_PARKING_LIPER_TIMEOUT,
        //ODOM
        FAULT_ODOM_INPUT_ERROR,
        //LMSF
        FAULT_IMU_ERROR,
        //LOCAL GATEWAY
        FAULT_XLIOINPUTERROR,
        //PARKING VIPER
        FAULT_PARKINGVIPER_FRONT_WIDE_INPUT_ABNORMAL,
        FAULT_PARKINGVIPER_FRONT_NRC_INPUT_ABNORMAL,
        FAULT_PARKINGVIPER_REAR_NRC_INPUT_ABNORMAL,
        FAULT_PARKINGVIPER_LEFT_NRC_INPUT_ABNORMAL,
        FAULT_PARKINGVIPER_RIGHT_NRC_INPUT_ABNORMAL,
        FAULT_PARKINGVIPER_APA_INTERNAL_FAULT,
        FAULT_PARKINGVIPER_HPA_INTERNAL_FAULT,
        //PARKING LIPER
        FAULT_PARKINGLIPER_INTERNAL_FAULT,
        FAULT_PARKINGLIPER_INPUT_ABNORMAL,
        //onboard mapping
        FAULT_ONBOARD_MAPPING_LOCINPUTERROR,
        FAULT_ONBOARD_MAPPING_VIPERINPUTERROR,


        //20240508
        //WR VIPER
        FAULT_FRONT_WIDECMRA_BLINDNESS_WARNNING,
        FAULT_FRONT_LONGCMRA_BLINDNESS_WARNNING,
        FAULT_FRONT_LEFT_WINGCMRA_BLINDNESS_WARNNING,
        FAULT_FRONT_RIGHT_WINGCMRA_BLINDNESS_WARNNING,
        FAULT_REAR_LEFT_WINGCMRA_BLINDNESS_WARNNING,
        FAULT_REAR_RIGHT_WINGCMRA_BLINDNESS_WARNNING,
        FAULT_REAR_CENTER_WINGCMRA_BLINDNESS_WARNNING,
        //PARKING VIPER
        FAULT_PARKINGVIPER_FRONT_WIDE_BLOCK_WARNNING,
        FAULT_PARKINGVIPER_FRONT_NRC_BLOCK_WARNNING,
        FAULT_PARKINGVIPER_REAR_NRC_BLOCK_WARNNING,
        FAULT_PARKINGVIPER_LEFT_NRC_BLOCK_WARNNING,
        FAULT_PARKINGVIPER_RIGHT_NRC_BLOCK_WARNNING,
        EFAULTEVENTID_MAX_COUNT
    };

    enum class EFaultEventStatus : vfc::uint8_t
    {
        EFAULTEVENT_STATUS_PASSED,
        EFAULTEVENT_STATUS_FAILED,
        EFAULTEVENT_STATUS_PREPASSED,
        EFAULTEVENT_STATUS_PREFAILED,
        EFAULTEVENT_STATUS_INVALID
    };

    struct FaultEventListItem{
        EFaultEventId   FAULTEVENT_ID{EFaultEventId::EFAULTEVENTID_MAX_COUNT};
        EFaultEventStatus   FAULTEVENT_STATUS{EFaultEventStatus::EFAULTEVENT_STATUS_INVALID};
    };
}

#endif
