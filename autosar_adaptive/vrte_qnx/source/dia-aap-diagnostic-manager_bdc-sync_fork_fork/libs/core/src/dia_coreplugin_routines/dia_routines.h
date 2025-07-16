/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_routines
 *
 * \copyright  (c) 2019-2021 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2022-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#ifndef __DIA_ROUTINES__
#define __DIA_ROUTINES__

#include <dia_core.h>

namespace dia {

namespace routines {

////////////////////////////////////////////////////////////////////////////////
//
// Defines
//
////////////////////////////////////////////////////////////////////////////////

constexpr uint8_t DIA_C_U8_UDS_RTCTRL_ROUTINE_START  = 0x01U;
constexpr uint8_t DIA_C_U8_UDS_RTCTRL_ROUTINE_STOP   = 0x02U;
constexpr uint8_t DIA_C_U8_UDS_RTCTRL_ROUTINE_RESULT = 0x03U;

constexpr uint8_t  DIA_C_U8_UDS_RTCTRL_TIMER_VALUE_INFINITE = 0xFFU;
constexpr uint16_t DIA_C_U16_RTCTRL_TIMER_TIMEOUT_INFINITE  = 0xFFFFU;

typedef UID RoutineID;

////////////////////////////////////////////////////////////////////////////////
//
// Types
//
////////////////////////////////////////////////////////////////////////////////

// Enum that specifies the type of routine

enum class RoutineType
{
   UNKNOWN = 0,
   SHORT_TERM,
   LONG_TERM,
   COUNT
};

constexpr UID DIA_EN_RTCTRL_ID_UNKNOWN = 0U;

//// Enum of unique identifiers for concrete routines
//
//enum dia_eRoutineID
//{
//   DIA_EN_RTCTRL_ID_UNKNOWN = 0,
//   DIA_EN_RTCTRL_ID_SELFTEST_DIAGNOSIS,
//   DIA_EN_RTCTRL_ID_RESET_CONFIGURATION,
//   DIA_EN_RTCTRL_ID_ALIGNMENT_TOUCHPANEL,
//   DIA_EN_RTCTRL_ID_IPOD_SELFTEST,
//   DIA_EN_RTCTRL_ID_START_DOWNLOAD,
//   DIA_EN_RTCTRL_ID_RESET_SYSTEM_RESET_INFORMATION,
//   DIA_EN_RTCTRL_ID_RESET_TO_DELIVERY,
//   DIA_EN_RTCTRL_ID_RESET_TO_DELIVERY_CUSTOMER,
//   DIA_EN_RTCTRL_ID_START_CD_DRIVE_SELFTEST,
//   DIA_EN_RTCTRL_ID_START_SW_UPDATE_OF_SUB_MODULE,
//   DIA_EN_RTCTRL_ID_SYSTEM_OPERATION_TIME_RESET,
//   DIA_EN_RTCTRL_ID_BT_PAIRED_DEVICE_DELETE,
//   DIA_EN_RTCTRL_ID_CALC_SUPPLIER_CONFIG_FINGERPRINT,
//   DIA_EN_RTCTRL_ID_CALC_CUSTOMER_DEFAULT_CONFIG_FINGERPRINT,
//   DIA_EN_RTCTRL_ID_CALC_CUSTOMER_CONFIG_FINGERPRINT,
//   DIA_EN_RTCTRL_ID_ROUTE_CALCULATION,
//   DIA_EN_RTCTRL_ID_PHONE_BT_CONNECTION,
//   DIA_EN_RTCTRL_ID_CALC_AND_VERIFY_CHECKSUM_NOR_RAW,
//   DIA_EN_RTCTRL_ID_CALC_AND_VERIFY_CHECKSUM_V850_APP,
//   DIA_EN_RTCTRL_ID_CALC_AND_VERIFY_CHECKSUM_V850_BOOT,
//   DIA_EN_RTCTRL_ID_CALC_AND_VERIFY_CHECKSUM_EMMC_FFS,
//   DIA_EN_RTCTRL_ID_CALC_AND_VERIFY_CHECKSUM_EMMC_FFS_ROOT,
//   DIA_EN_RTCTRL_ID_CALC_AND_VERIFY_CHECKSUM_EMMC_FFS_STATIC,
//   DIA_EN_RTCTRL_ID_CALC_AND_VERIFY_CHECKSUM_EMMC_FFS_MAP_DATA,
//   DIA_EN_RTCTRL_ID_CALC_AND_VERIFY_CHECKSUM_EMMC_FFS_SDB,
//   DIA_EN_RTCTRL_ID_CALC_AND_VERIFY_CHECKSUM_EMMC_FFS_GRACENOTE,
//   DIA_EN_RTCTRL_ID_CALC_AND_VERIFY_CHECKSUM_EMMC_FASTBOOT,
//   DIA_EN_RTCTRL_ID_CALC_AND_VERIFY_CHECKSUM_EMMC_RAW,
//   DIA_EN_RTCTRL_ID_CALC_AND_VERIFY_CHECKSUM_NAVI_RAW,
//   DIA_EN_RTCTRL_ID_CLEAR_MCAN_CONNECTION_HISTORY,
//   DIA_EN_RTCTRL_ID_DEFAULT_SETTING_ADVANCED_WARNING,
//   DIA_EN_RTCTRL_ID_TLIN_SELFTEST,
//   DIA_EN_RTCTRL_ID_BLUETOOTH_FIELDSTRENGTH,
//   DIA_EN_RTCTRL_ID_GET_WIFI_SNR,
//   DIA_EN_RTCTRL_ID_SIMULATE_ITC,
//   DIA_EN_RTCTRL_ID_EM_ERASE,
//   DIA_EN_RTCTRL_ID_EM_PRINT_TO_TRACE,
//   DIA_EN_RTCTRL_ID_GET_PROC_STAT_BY_PROCESSNAME,
//   DIA_EN_RTCTRL_ID_GET_PROC_STATM_BY_PROCESSNAME,
//   DIA_EN_RTCTRL_ID_TOUCH_SELFTEST,
//   DIA_EN_RTCTRL_ID_LOCK_PRODUCTION_DIAGNOSIS,
//   DIA_EN_RTCTRL_ID_GYRO_SELFTEST,
//   DIA_EN_RTCTRL_ID_ACC_SELFTEST,
//   DIA_EN_RTCTRL_ID_GNSS_FIRMWARE,
//   DIA_EN_RTCTRL_ID_DIAG_RUN_IN,
//   DIA_EN_RTCTRL_ID_DIAG_RUN_IN_CLEAR_RESULTS,
//   DIA_EN_RTCTRL_ID_DIAG_STRESS_TEST_1,
//   DIA_EN_RTCTRL_ID_DIAG_STRESS_TEST_2,
//   DIA_EN_RTCTRL_ID_DIAG_DIAGNOSIS_DISPLAY_SLIDESHOW,
//   DIA_EN_RTCTRL_ID_SELF_DIAGNOSIS,
//
//   DIA_EN_RTCTRL_ID_READ_RESET_INFORMATION_FOR_SW_VERSION,
//   DIA_EN_RTCTRL_ID_READ_WAKEUP_HISTORY_FOR_SW_VERSION,
//   DIA_EN_RTCTRL_ID_READ_RESET_HISTORY_FOR_SW_VERSION,
//   DIA_EN_RTCTRL_ID_READ_STATE_HISTORY_FOR_SW_VERSION,
//   DIA_EN_RTCTRL_ID_READ_ERROR_STATE_HISTORY_FOR_SW_VERSION,
//   DIA_EN_RTCTRL_ID_READ_SYSTEM_OPERATION_TIME_FOR_SW_VERSION,
//   DIA_EN_RTCTRL_ID_READ_AVERAGE_CPU_LOAD_FOR_SW_VERSION,
//   DIA_EN_RTCTRL_ID_READ_MAXIMUM_RAM_CONSUMPTION_FOR_SW_VERSION,
//   DIA_EN_RTCTRL_ID_READ_STARTUP_TIME_STATISTIC_FOR_SW_VERSION,
//
//
//   DIA_EN_RTCTRL_ID_PROJECT_01,     // may be redefined in project/framework/dia_defsProject.h
//   DIA_EN_RTCTRL_ID_PROJECT_02,
//   DIA_EN_RTCTRL_ID_PROJECT_03,
//   DIA_EN_RTCTRL_ID_PROJECT_04,
//   DIA_EN_RTCTRL_ID_PROJECT_05,
//   DIA_EN_RTCTRL_ID_PROJECT_06,
//   DIA_EN_RTCTRL_ID_PROJECT_07,
//   DIA_EN_RTCTRL_ID_PROJECT_08,
//   DIA_EN_RTCTRL_ID_PROJECT_09,
//   DIA_EN_RTCTRL_ID_PROJECT_10,
//   DIA_EN_RTCTRL_ID_PROJECT_11,
//   DIA_EN_RTCTRL_ID_PROJECT_12,
//   DIA_EN_RTCTRL_ID_PROJECT_13,
//   DIA_EN_RTCTRL_ID_PROJECT_14,
//   DIA_EN_RTCTRL_ID_PROJECT_15,
//   DIA_EN_RTCTRL_ID_PROJECT_16,
//   DIA_EN_RTCTRL_ID_PROJECT_17,
//   DIA_EN_RTCTRL_ID_PROJECT_18,
//   DIA_EN_RTCTRL_ID_PROJECT_19,
//
//   DIA_EN_RTCTRL_ID_UNIT_TEST,
//
//   DIA_EN_RTCTRL_ID_COUNT
//};

// Enum that specifies who controls the signal. Either ECU itself or the tester

//! Define the different states of a routine
enum class RoutineStatus
{
   UNKNOWN = 0,         //!< Routine status is unknown
   IDLE,                //!<
   IN_PROGRESS,         //!< Routine is in progress (set by RoutineManager in case we start on the routine)
   COMPLETED_AND_OK,    //!< Routine is completed and the result is OK (set by routine implementation)
   COMPLETED_AND_NOK,   //!< Routine is completed and the result is NOK (set by routine implementation)
   STOPPED,             //!< Routine was stopped by external diagnostic command (stop request for a long term routines)
   ABORTED,             //!< Routine is aborted (set by RoutineManager in case we remove a routine which is still in progress)
   TIMED_OUT,           //!< Routine is timed out (set by routine implementation)
   COUNT
};

// Enum that specifies if the remote control mode is controlled by a timer

enum class RoutineMonitoringMode
{
   UNDEFINED = 0,
   ENABLED,
   DISABLED,
   NOT_SUPPORTED,
   COUNT
};

//! Enum that specifies if an async routine can trigger multiple start requests
enum class RoutineMultipleStartTriggerSupport
{
   UNDEFINED = 0,
   ENABLED,
   DISABLED,
   NOT_SUPPORTED,
   COUNT
};

// Enum that specifies the type of routine

enum class RoutineOption
{
   UNKNOWN = 0,
   START,
   STOP,
   RESULT_GET,
   COUNT
};

//// Enum that specifies the bytes order in RoutineControl message
//
//enum dia_eRoutineMessageIndex
//{
//   DIA_EN_RTCTRL_INDX_OPTION_BYTE1 = 0,
//   DIA_EN_RTCTRL_INDX_OPTION_BYTE2,
//   DIA_EN_RTCTRL_INDX_OPTION_BYTE3
//};
//
//////////////////////////////////////////////////////////////////////////////////
////
//// Forward Declarations
////
//////////////////////////////////////////////////////////////////////////////////
//
//class dia_Routine;
//class dia_RoutineShortTerm;
//class dia_RoutineLongTerm;
//class dia_RtCtrlTimer;
//class dia_RtCtrlTimerClient;

} // namespace routines

} // namespace dia
#endif /* __DIA_ROUTINES__ */
