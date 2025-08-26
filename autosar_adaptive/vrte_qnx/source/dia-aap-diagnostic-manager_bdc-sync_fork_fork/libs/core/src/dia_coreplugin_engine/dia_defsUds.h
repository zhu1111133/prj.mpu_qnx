/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine
 *
 * \copyright  (c) 2018-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#ifndef DIA_PLUGIN_ENGINE_DEFS_UDS_H_INCLUDED
#define DIA_PLUGIN_ENGINE_DEFS_UDS_H_INCLUDED

#include <stdint.h>

namespace dia {

namespace engine {

namespace defsUds {

constexpr uint8_t DIA_C_U8_UDS_OFFSET_SID         = 0U;
constexpr uint8_t DIA_C_U8_UDS_OFFSET_SUBFUNCTION = 1U;

// 1 byte service identifiers
constexpr uint8_t DIA_C_U8_UDS_SID_INVALID   = 0x00U;
constexpr uint8_t DIA_C_U8_UDS_MAX_SID_VALUE = 0xFFU;

constexpr uint8_t DIA_C_U8_UDS_SID_SESSION_CONTROL                   = 0x10U;
constexpr uint8_t DIA_C_U8_UDS_SID_ECU_RESET                         = 0x11U;
constexpr uint8_t DIA_C_U8_UDS_SID_CLEAR_DIAG_INFO                   = 0x14U;
constexpr uint8_t DIA_C_U8_UDS_SID_READ_DTC_INFO                     = 0x19U;
constexpr uint8_t DIA_C_U8_UDS_SID_READ_DATA_BY_LOCAL_IDENTIFIER     = 0x21U;
constexpr uint8_t DIA_C_U8_UDS_SID_READ_DATA_BY_IDENTIFIER           = 0x22U;
constexpr uint8_t DIA_C_U8_UDS_SID_READ_MEMORY_BY_ADDRESS            = 0x23U;
constexpr uint8_t DIA_C_U8_UDS_SID_SECURITY_ACCESS                   = 0x27U;
constexpr uint8_t DIA_C_U8_UDS_SID_COMMUNICATION_CONTROL             = 0x28U;
constexpr uint8_t DIA_C_U8_UDS_SID_AUTHENTICATION                    = 0x29U;
constexpr uint8_t DIA_C_U8_UDS_SID_DYNMICALLY_DEFINE_DATA_IDENTIFIER = 0x2CU;
constexpr uint8_t DIA_C_U8_UDS_SID_WRITE_DATA_BY_IDENTIFIER          = 0x2EU;
constexpr uint8_t DIA_C_U8_UDS_SID_IOCONTROL_BY_LOCAL_IDENTIFIER     = 0x30U;
constexpr uint8_t DIA_C_U8_UDS_SID_REQUEST_DATA_DOWNLOAD             = 0x34U;
constexpr uint8_t DIA_C_U8_UDS_SID_REQUEST_DATA_UPLOAD               = 0x35U;
constexpr uint8_t DIA_C_U8_UDS_SID_TRANSFER_DATA                     = 0x36U;
constexpr uint8_t DIA_C_U8_UDS_SID_TRANSFER_EXIT                     = 0x37U;
constexpr uint8_t DIA_C_U8_UDS_SID_REQUEST_FILE_TRANSFER             = 0x38U;
constexpr uint8_t DIA_C_U8_UDS_SID_WRITE_DATA_BY_LOCAL_IDENTIFIER    = 0x3BU;
constexpr uint8_t DIA_C_U8_UDS_SID_TESTER_PRESENT                    = 0x3EU;
constexpr uint8_t DIA_C_U8_UDS_SID_IOCONTROL_BY_IDENTIFIER           = 0x2FU;
constexpr uint8_t DIA_C_U8_UDS_SID_ROUTINE_CONTROL                   = 0x31U;
constexpr uint8_t DIA_C_U8_UDS_SID_WRITE_MEMORY_BY_ADDRESS           = 0x3DU;
constexpr uint8_t DIA_C_U8_UDS_SID_ACCESS_TIMING_PARAMETER           = 0x83U;
constexpr uint8_t DIA_C_U8_UDS_SID_CONTROL_DTC_SETTING               = 0x85U;
constexpr uint8_t DIA_C_U8_UDS_SID_RESPONSE_ON_EVENT                 = 0x86U;
constexpr uint8_t DIA_C_U8_UDS_SID_LINK_CONTROL                      = 0x87U;

constexpr uint8_t DIA_C_U8_UDS_SID_NEGATIVE_RESPONSE      = 0x7FU;
constexpr uint8_t DIA_C_U8_UDS_SID_POSITIVE_RESPONSE_MASK = 0x40U;                            // this bit is set to signalize a positive response

// service identifier for internal requests
constexpr uint8_t DIA_C_U8_UDS_SID_DIAG_COMMAND                        = 0xFDU;
constexpr uint8_t DIA_C_U8_UDS_SID_DIAG_COMMAND_TRACE                  = 0xBAU;
constexpr uint8_t DIA_C_U8_UDS_SID_DIAG_COMMAND_UTILITIES              = 0xBBU;
constexpr uint8_t DIA_C_U8_UDS_SID_READEXTDATARECBYELEM                = 0xBCU; // in the range of service requests defined by system supplier.
constexpr uint8_t DIA_C_U8_UDS_SID_DIAG_COMMAND_CONTEXT_UPDATE_TRIGGER = 0xBDU;
constexpr uint8_t DIA_C_U8_UDS_SID_DIAG_COMMAND_PROFILING              = 0xBEU;

// Sessions
constexpr uint8_t DIA_C_U8_UDS_SESSION_INVALID         = 0x00U;
constexpr uint8_t DIA_C_U8_UDS_SESSION_DEFAULT         = 0x01U;
constexpr uint8_t DIA_C_U8_UDS_SESSION_PROGRAMMING     = 0x02U;
constexpr uint8_t DIA_C_U8_UDS_SESSION_EXTENDED        = 0x03U;
constexpr uint8_t DIA_C_U8_UDS_SESSION_RBCM_PRODUCTION = 0x60U;
constexpr uint8_t DIA_C_U8_UDS_SESSION_RBCM_ADR        = 0x61U;

// mask for suppress positive response bit in sub service id
constexpr uint8_t DIA_C_U8_UDS_SUPPRESS_POS_RESPONSE_MASK = 0x80U;

constexpr uint8_t DIA_C_U8_UDS_SUBID_MASK = 0x7FU;
// Reset-Types
constexpr uint8_t DIA_C_U8_UDS_RESET_HARD                     = 0x01U;
constexpr uint8_t DIA_C_U8_UDS_RESET_KEYONOFF                 = 0x02U;
constexpr uint8_t DIA_C_U8_UDS_RESET_SOFT                     = 0x03U;
constexpr uint8_t DIA_C_U8_UDS_RESET_ENABLE_RAPID_SHUTDOWN    = 0x04U;
constexpr uint8_t DIA_C_U8_UDS_RESET_DISABLE_RAPID_SHUTDOWN   = 0x05U;
constexpr uint8_t DIA_C_U8_UDS_SHUTDOWN_FAST                  = 0x60U;
constexpr uint8_t DIA_C_U8_UDS_RESET_ALTER_SW_TSTMGR_START    = 0x61U;
constexpr uint8_t DIA_C_U8_UDS_RESET_DOWNLOAD_START           = 0x62U;
constexpr uint8_t DIA_C_U8_UDS_RESET_ALTER_SW_NAC_TSTSW_START = 0x63U;

// DTC handling

// UDS DTCInformationTypes (subfunction of service $19)
constexpr uint8_t UDS_REPORT_NUMBER_OF_DTC_BY_STATUS_MASK          = 0x01U;
constexpr uint8_t UDS_REPORT_DTC_BY_STATUS_MASK                    = 0x02U;
constexpr uint8_t UDS_REPORT_DTC_SNAPSHOT_IDENTIFICATION           = 0x03U;
constexpr uint8_t UDS_REPORT_DTC_SNAPSHOT_RECORD_BY_DTC_NUMBER     = 0x04U;
constexpr uint8_t UDS_REPORT_DTC_EXTENDED_DATARECORD_BY_DTC_NUMBER = 0x06U;
constexpr uint8_t UDS_REPORT_NUMBER_OF_DTC_BY_SEVERITY_MASK_RECORD = 0x07U;
constexpr uint8_t UDS_REPORT_DTC_BY_SEVERITY_MASK_RECORD           = 0x08U;
constexpr uint8_t UDS_REPORT_SEVERITY_INFORMATION_OF_DTC           = 0x09U;
constexpr uint8_t UDS_REPORT_READ_SUPPORTED_DTCS                   = 0x0AU;
constexpr uint8_t UDS_REPORT_FIRST_FAILED_DTC                      = 0x0BU;
constexpr uint8_t UDS_REPORT_FIRST_CONFIRMED_DTC                   = 0x0CU;
constexpr uint8_t UDS_REPORT_MOST_RECENT_TEST_FAILED_DTC           = 0x0DU;
constexpr uint8_t UDS_REPORT_READ_LAST_CONFIRMED_DTC               = 0x0EU;
// 0x0F
// 0x10
// 0x11
constexpr uint8_t UDS_REPORT_NUMBER_OF_EMISSIONS_RELATED_DTC_BY_STATUS_MASK    = 0x12U;
constexpr uint8_t UDS_REPORT_EMISSIONS_RELATED_DTC_BY_STATUS_MASK              = 0x13U;
constexpr uint8_t UDS_REPORT_DTC_FAULT_DETECTION_COUNTER                       = 0x14U;
constexpr uint8_t UDS_REPORT_DTC_WITH_PERMANENT_STATUS                         = 0x15U;
constexpr uint8_t UDS_REPORT_DTC_EXT_DATA_RECORD_BY_RECORD_NUMBER              = 0x16U;
constexpr uint8_t UDS_REPORT_USER_DEF_MEMORY_DTC_BY_STATUS_MASK                = 0x17U;
constexpr uint8_t UDS_REPORT_USER_DEF_MEMORY_DTC_SNAPSHOT_RECORD_BY_DTC_NUMBER = 0x18U;
constexpr uint8_t UDS_REPORT_USER_DEF_MEMORY_DTC_EXT_DATA_RECORD_BY_DTC_NUMBER = 0x19U;
constexpr uint8_t UDS_REPORT_SUPPORTED_DTC_EXT_DATA_RECORD                     = 0x1AU;
// ...
constexpr uint8_t UDS_REPORT_WWHOBD_DTC_BY_MASK_RECORD = 0x42U;
// ...
constexpr uint8_t UDS_REPORT_WWHOBD_DTC_WITH_PERMANENT_STATUS                  = 0x55U;
constexpr uint8_t UDS_REPORT_DTC_INFORMATION_BY_DTC_READINESS_GROUP_IDENTIFIER = 0x56U;


// 1 byte error codes (see ISO14229 annex A.1)
constexpr uint8_t DIA_E_U8_UDS_GENERAL_REJECT                                 = 0x10U;
constexpr uint8_t DIA_E_U8_UDS_SERVICE_NOT_SUPPORTED                          = 0x11U;
constexpr uint8_t DIA_E_U8_UDS_SUBFUNCTION_NOT_SUPPORTED                      = 0x12U;
constexpr uint8_t DIA_E_U8_UDS_INVALID_MESSAGE_LENGTH_OR_INVALID_FORMAT       = 0x13U;
constexpr uint8_t DIA_E_U8_UDS_RESPONSE_TOO_LONG                              = 0x14U;
constexpr uint8_t DIA_E_U8_UDS_BUSY_REPEAT                                    = 0x21U;
constexpr uint8_t DIA_E_U8_UDS_CONDITIONS_NOT_CORRECT                         = 0x22U;
constexpr uint8_t DIA_E_U8_UDS_ROUTINE_NOT_COMPLETE                           = 0x23U;
constexpr uint8_t DIA_E_U8_UDS_SEQUENCE_ERROR                                 = 0x24U;
constexpr uint8_t DIA_E_U8_UDS_NO_RESPONSE_FROM_SUBNET_COMPONENT              = 0x25U;
constexpr uint8_t DIA_E_U8_UDS_FAILURE_PREVENTS_EXECUTION_OF_REQUESTED_ACTION = 0x26U;
constexpr uint8_t DIA_E_U8_UDS_OUT_OF_RANGE                                   = 0x31U;
constexpr uint8_t DIA_E_U8_UDS_SECURITY_ACCESS_DENIED                         = 0x33U;
constexpr uint8_t DIA_E_U8_UDS_AUTHENTICATION_REQUIRED                        = 0x34U;
constexpr uint8_t DIA_E_U8_UDS_INVALID_KEY                                    = 0x35U;
constexpr uint8_t DIA_E_U8_UDS_EXCEED_NUMBER_OF_ATTEMPTS                      = 0x36U;
constexpr uint8_t DIA_E_U8_UDS_REQUIRED_TIME_DELAY_NOT_EXPIRED                = 0x37U;

constexpr uint8_t DIA_E_U8_UDS_UPLOAD_DOWNLOAD_NOT_ACCEPTED                = 0x70U;
constexpr uint8_t DIA_E_U8_UDS_TRANSFER_DATA_SUSPENDED                     = 0x71U;
constexpr uint8_t DIA_E_U8_UDS_GENERAL_PROGRAMMING_FAILURE                 = 0x72U;
constexpr uint8_t DIA_E_U8_UDS_WRONG_BLOCK_SEQUENCE_NUMBER                 = 0x73U;
constexpr uint8_t DIA_E_U8_UDS_RESPONSE_PENDING                            = 0x78U;
constexpr uint8_t DIA_E_U8_UDS_SUBFUNCTION_NOT_SUPPORTED_IN_ACTIVE_SESSION = 0x7EU;
constexpr uint8_t DIA_E_U8_UDS_SERVICE_NOT_SUPPORTED_IN_ACTIVE_SESSION     = 0x7FU;
constexpr uint8_t DIA_E_U8_UDS_RPM_TOO_HIGH                                = 0x81U;
constexpr uint8_t DIA_E_U8_UDS_RPM_TOO_LOW                                 = 0x82U;
constexpr uint8_t DIA_E_U8_UDS_ENGINE_IS_RUNNING                           = 0x83U;
constexpr uint8_t DIA_E_U8_UDS_ENGINE_IS_NOT_RUNNING                       = 0x84U;
constexpr uint8_t DIA_E_U8_UDS_ENGINE_RUN_TIME_TOO_LOW                     = 0x85U;
constexpr uint8_t DIA_E_U8_UDS_TEMPERATURE_TOO_HIGH                        = 0x86U;
constexpr uint8_t DIA_E_U8_UDS_TEMPERATURE_TOO_LOW                         = 0x87U;
constexpr uint8_t DIA_E_U8_UDS_VEHICLE_SPEED_TOO_HIGH                      = 0x88U;
constexpr uint8_t DIA_E_U8_UDS_VEHICLE_SPEED_TOO_LOW                       = 0x89U;
constexpr uint8_t DIA_E_U8_UDS_THROTTLE_PEDAL_TOO_HIGH                     = 0x8AU;
constexpr uint8_t DIA_E_U8_UDS_THROTTLE_PEDAL_TOO_LOW                      = 0x8BU;
constexpr uint8_t DIA_E_U8_UDS_TRANSMISSION_RANGE_NOT_IN_NEUTRAL           = 0x8CU;
constexpr uint8_t DIA_E_U8_UDS_TRANSMISSION_RANGE_NOT_IN_GEAR              = 0x8DU;
constexpr uint8_t DIA_E_U8_UDS_BRAKE_SWITCH_NOT_CLOSED                     = 0x8FU;
constexpr uint8_t DIA_E_U8_UDS_SHIFTER_LEVER_NOT_IN_PARK                   = 0x90U;
constexpr uint8_t DIA_E_U8_UDS_TORQUE_CONVERTER_CLUTCH_LOCKED              = 0x91U;
constexpr uint8_t DIA_E_U8_UDS_VOLTAGE_TOO_HIGH                            = 0x92U;
constexpr uint8_t DIA_E_U8_UDS_VOLTAGE_TOO_LOW                             = 0x93U;

constexpr uint8_t DIA_E_U8_UDS_NO_PROCESSING_NO_RESPONSE = 0xFFU;


//! Max no of response pending default, will be overwritten by ConfigTree value
constexpr uint16_t DIA_C_U16_P2_COUNTER_DEFAULT { 6U };

} // namespace defsUds

} // namespace engine

} // namespace dia
#endif // DIA_PLUGIN_ENGINE_DEFS_UDS_H_INCLUDED
