/*!
 * \file
 *
 * \brief      Error and return codes for the diagnosis application
 *
 * \details    Error and return codes for the diagnosis application
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore
 *
 * \copyright  (c) 2011-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#ifndef DIA_UCORE_ERROR_H_INCLUDED
#define DIA_UCORE_ERROR_H_INCLUDED

// C++ standard library headers
#include <assert.h>

// project headers
#include "dia_types.h"


namespace dia {

// \TODO recluster values and make use of complete 32Bits
constexpr tDiaResult DIA_SUCCESS    = 0x00000000U;
constexpr tDiaResult DIA_E_NO_ERROR = DIA_SUCCESS;

constexpr tDiaResult DIA_FAILED  = 0x00000001U;
constexpr tDiaResult DIA_E_ERROR = DIA_FAILED;

constexpr tDiaResult DIA_E_TEMPORARY_NOT_AVAILABLE = 0x00010001U;
constexpr tDiaResult DIA_E_NOT_SUPPORTED           = 0x00010002U;
constexpr tDiaResult DIA_E_NOT_IMPLEMENTED         = 0x00010003U;
constexpr tDiaResult DIA_E_NOT_AVAILABLE           = 0x00010004U;
constexpr tDiaResult DIA_E_NOT_FOUND               = 0x00010005U;
constexpr tDiaResult DIA_E_TIMEOUT                 = 0x00010006U;
constexpr tDiaResult DIA_E_ALREADY_EXISTS          = 0x00010007U;
constexpr tDiaResult DIA_E_ALREADY_STARTED         = 0x00010008U;
constexpr tDiaResult DIA_E_OBSOLETE                = 0x00010009U;

constexpr tDiaResult DIA_E_INVALID_POINTER     = 0x00010010U;
constexpr tDiaResult DIA_E_INVALID_IDENTIFIER  = 0x00010011U;
constexpr tDiaResult DIA_E_INVALID_KEY         = 0x00010012U;
constexpr tDiaResult DIA_E_INVALID_PROP_TYPE   = 0x00010013U;
constexpr tDiaResult DIA_E_INVALID_LENGTH      = 0x00010014U;
constexpr tDiaResult DIA_E_INVALID_MESSAGE     = 0x00010015U;
constexpr tDiaResult DIA_E_INVALID_STATUS_MASK = 0x00010016U;
constexpr tDiaResult DIA_E_INVALID_FILE_NAME   = 0x00010017U;
constexpr tDiaResult DIA_E_INVALID_SOURCE      = 0x00010018U;
constexpr tDiaResult DIA_E_INVALID_FILE_HANDLE = 0x00010021U;
constexpr tDiaResult DIA_E_INVALID_HANDLE      = 0x00010022U;

constexpr tDiaResult DIA_E_FILE_DOES_NOT_EXIST = 0x00010023U;
constexpr tDiaResult DIA_E_FILE_OPEN_FAILED    = 0x00010024U;
constexpr tDiaResult DIA_E_FILE_CLOSE_FAILED   = 0x00010025U;
constexpr tDiaResult DIA_E_FILE_READ_FAILED    = 0x00010026U;
constexpr tDiaResult DIA_E_FILE_WRITE_FAILED   = 0x00010027U;

constexpr tDiaResult DIA_E_DIR_CREATE_FAILED = 0x00010028U;
constexpr tDiaResult DIA_E_DIR_DELETE_FAILED = 0x00010029U;

constexpr tDiaResult DIA_E_RESPONSE_PENDING = 0x00010019U;
constexpr tDiaResult DIA_E_UID_COLLISION    = 0x00010020U;

constexpr tDiaResult DIA_E_IDENTIFIER_NOT_FOUND = 0x00010030U;
constexpr tDiaResult DIA_E_KEY_NOT_FOUND        = 0x00010031U;
constexpr tDiaResult DIA_E_KEY_NOT_SUPPORTED    = 0x00010032U;
constexpr tDiaResult DIA_E_KEY_NOT_AVAILABLE    = 0x00010033U;
constexpr tDiaResult DIA_E_KEY_ALREADY_EXISTS   = 0x00010034U;

constexpr tDiaResult DIA_E_CHECKSUM_ERROR = 0x00000050U;

constexpr tDiaResult DIA_E_DRIVER_NOT_AVAILABLE  = 0x00010060U;
constexpr tDiaResult DIA_E_DRIVER_OPEN_FAILED    = 0x00010061U;
constexpr tDiaResult DIA_E_DRIVER_CLOSE_FAILED   = 0x00010062U;
constexpr tDiaResult DIA_E_DRIVER_IOCTRL_FAILED  = 0x00010063U;
constexpr tDiaResult DIA_E_DRIVER_FLUSH_FAILED   = 0x00010064U;
constexpr tDiaResult DIA_E_DRIVER_FLUSH_DISABLED = 0x00010065U;

constexpr tDiaResult DIA_E_OPEN_FAILED_TRACE = 0x00010066U;

constexpr tDiaResult DIA_E_OPEN_FAILED_REGISTRY = 0x00010070U;
constexpr tDiaResult DIA_E_OPEN_FAILED_KDS      = 0x00010071U;
constexpr tDiaResult DIA_E_OPEN_FAILED_GPIO     = 0x00010072U;
constexpr tDiaResult DIA_E_OPEN_FAILED_ADC      = 0x00010073U;

constexpr tDiaResult DIA_E_CLOSE_FAILED_REGISTRY = 0x00010074U;
constexpr tDiaResult DIA_E_CLOSE_FAILED_KDS      = 0x00010075U;
constexpr tDiaResult DIA_E_CLOSE_FAILED_GPIO     = 0x00010076U;
constexpr tDiaResult DIA_E_CLOSE_FAILED_ADC      = 0x00010077U;

constexpr tDiaResult DIA_E_READ_FAILED_REGISTRY = 0x00010078U;
constexpr tDiaResult DIA_E_READ_FAILED_KDS      = 0x00010079U;
constexpr tDiaResult DIA_E_READ_FAILED_GPIO     = 0x0001007AU;
constexpr tDiaResult DIA_E_READ_FAILED_ADC      = 0x0001007BU;

constexpr tDiaResult DIA_E_WRITE_FAILED_REGISTRY = 0x0001007CU;
constexpr tDiaResult DIA_E_WRITE_FAILED_KDS      = 0x0001007DU;
constexpr tDiaResult DIA_E_WRITE_FAILED_GPIO     = 0x0001007EU;
constexpr tDiaResult DIA_E_WRITE_FAILED_ADC      = 0x0001007FU;

constexpr tDiaResult DIA_E_DELETE_FAILED_KDS = 0x00010080U;

constexpr tDiaResult DIA_E_CONFMGR_INV_TYPE      = 0x00010090U;
constexpr tDiaResult DIA_E_CONFMGR_INV_PROPBAG   = 0x00010091U;
constexpr tDiaResult DIA_E_CONFMGR_NOT_AVAILABLE = 0x00010092U;
constexpr tDiaResult DIA_E_CONFMGR_INV_PROPID    = 0x00010093U;

constexpr tDiaResult DIA_E_INTERFACE_ID_MISMATCH   = 0x000100B0U;
constexpr tDiaResult DIA_E_INTERFACE_PTR_MISMATCH  = 0x000100B1U;                        // Not matching pointer provided to SysAdapterFacade.unsetInterface
constexpr tDiaResult DIA_E_INTERFACE_NOT_AVAILABLE = 0x000100B2U;

constexpr tDiaResult DIA_E_THREAD_ALREADY_REGISTERED = 0x000100D0U;
constexpr tDiaResult DIA_E_THREAD_ID_INVALID         = 0x000100D1U;

constexpr tDiaResult DIA_E_MEMALLOC_FAILED = 0x000100E0U;

constexpr tDiaResult DIA_E_ACCESS_DENIED                               = 0x000100F0U;
constexpr tDiaResult DIA_E_ACCESS_INVALID_FORMAT                       = 0x000100F1U;
constexpr tDiaResult DIA_E_ACCESS_SERVICE_NOT_SUPPORTED                = 0x000100F2U;
constexpr tDiaResult DIA_E_ACCESS_SERVICE_NOT_SUPPORTED_BY_SESSION     = 0x000100F3U;
constexpr tDiaResult DIA_E_ACCESS_SUBFUNC_NOT_SUPPORTED                = 0x000100F4U;
constexpr tDiaResult DIA_E_ACCESS_SUBFUNC_NOT_SUPPORTED_BY_SESSION     = 0x000100F5U;
constexpr tDiaResult DIA_E_ACCESS_REJECTED_BY_SECURITY_LEVEL           = 0x000100F6U;
constexpr tDiaResult DIA_E_ACCESS_SUBFUNC_NOT_SUPPORTED_BY_CALIBRATION = 0x000100F7U;
constexpr tDiaResult DIA_E_ACCESS_GENERAL_PROGRAMMING_FAILURE          = 0x000100F8U;
constexpr tDiaResult DIA_E_ACCESS_DID_NOT_SUPPORTED                    = 0x000100F9U;
constexpr tDiaResult DIA_E_ACCESS_DID_NOT_SUPPORTED_BY_SESSION         = 0x000100FAU;

constexpr tDiaResult DIA_E_LOCK_FAILED       = 0x00010100U;
constexpr tDiaResult DIA_E_LOCK_TIMEOUT      = 0x00010101U;
constexpr tDiaResult DIA_E_CONDVAR_FAILED    = 0x00010102U;
constexpr tDiaResult DIA_E_CONDVAR_TIMEOUT   = 0x00010103U;
constexpr tDiaResult DIA_E_CONDVAR_BROADCAST = 0x00010104U;

constexpr tDiaResult DIA_E_TEST_EXECUTION_FAILED = 0x00010105U;

constexpr tDiaResult DIA_E_CONDITIONS_NOT_CORRECT                         = 0x00010110U;
constexpr tDiaResult DIA_E_OUT_OF_RANGE                                   = 0x00010111U;
constexpr tDiaResult DIA_E_SEQUENCE_ERROR                                 = 0x00010112U;
constexpr tDiaResult DIA_E_BUSY_REPEAT                                    = 0x00010113U;
constexpr tDiaResult DIA_E_ROUTINE_NOT_COMPLETE                           = 0x00010114U;
constexpr tDiaResult DIA_E_SECURITY_ACCESS_DENIED                         = 0x00010115U;
constexpr tDiaResult DIA_E_INVALID_SECURITY_KEY                           = 0x00010116U;
constexpr tDiaResult DIA_E_EXCEED_NUMBER_OF_ATTEMPTS                      = 0x00010117U;
constexpr tDiaResult DIA_E_SUBFUNCTION_NOT_SUPPORTED                      = 0x00010118U;
constexpr tDiaResult DIA_E_SUBFUNCTION_NOT_SUPPORTED_IN_ACTIVE_SESSION    = 0x00010119U;
constexpr tDiaResult DIA_E_SERVICE_NOT_SUPPORTED                          = 0x0001011AU;
constexpr tDiaResult DIA_E_SERVICE_NOT_SUPPORTED_IN_ACTIVE_SESSION        = 0x0001011BU;
constexpr tDiaResult DIA_E_REQUIRED_TIME_DELAY_NOT_EXPIRED                = 0x0001011CU;
constexpr tDiaResult DIA_E_GENERAL_REJECT                                 = 0x0001011DU;
constexpr tDiaResult DIA_E_INVALID_MESSAGE_LENGTH_OR_INVALID_FORMAT       = 0x0001011EU;
constexpr tDiaResult DIA_E_GENERAL_PROGRAMMING_FAILURE                    = 0x0001011FU;
constexpr tDiaResult DIA_E_WRONG_BLOCK_SEQUENCE_NUMBER                    = 0x00010120U;
constexpr tDiaResult DIA_E_TRANSFER_DATA_SUSPENDED                        = 0x00010121U;
constexpr tDiaResult DIA_E_ENGINE_IS_RUNNING                              = 0x00010122U;
constexpr tDiaResult DIA_E_VEHICLE_SPEED_TOO_HIGH                         = 0x00010123U;
constexpr tDiaResult DIA_E_FAILURE_PREVENTS_EXECUTION_OF_REQUESTED_ACTION = 0x00010124U;
constexpr tDiaResult DIA_E_UPLOAD_DOWNLOAD_NOT_ACCEPTED                   = 0x00010125U;
constexpr tDiaResult DIA_E_UPLOAD_DOWNLOAD_NOT_ACCEPTED_DIR_READ          = 0x00010126U;
constexpr tDiaResult DIA_E_UPLOAD_DOWNLOAD_NOT_ACCEPTED_FILE_ADD          = 0x00010127U;
constexpr tDiaResult DIA_E_UPLOAD_DOWNLOAD_NOT_ACCEPTED_FILE_DELETE       = 0x00010128U;
constexpr tDiaResult DIA_E_UPLOAD_DOWNLOAD_NOT_ACCEPTED_FILE_READ         = 0x00010129U;
constexpr tDiaResult DIA_E_UPLOAD_DOWNLOAD_NOT_ACCEPTED_FILE_REPLACE      = 0x0001012AU;
constexpr tDiaResult DIA_E_RESPONSE_TOO_LONG                              = 0x0001012BU;
constexpr tDiaResult DIA_E_BRAKE_SWITCH_NOT_CLOSED                        = 0x0001012CU;
constexpr tDiaResult DIA_E_ENGINE_IS_NOT_RUNNING                          = 0x0001012DU;
constexpr tDiaResult DIA_E_ENGINE_RUN_TIME_TOO_LOW                        = 0x0001012EU;
constexpr tDiaResult DIA_E_NO_PROCESSING_NO_RESPONSE                      = 0x0001012FU;
constexpr tDiaResult DIA_E_NO_RESPONSE_FROM_SUBNET_COMPONENT              = 0x00010130U;
constexpr tDiaResult DIA_E_RPM_TOO_HIGH                                   = 0x00010131U;
constexpr tDiaResult DIA_E_RPM_TOO_LOW                                    = 0x00010132U;
constexpr tDiaResult DIA_E_SHIFTER_LEVER_NOT_IN_PARK                      = 0x00010133U;
constexpr tDiaResult DIA_E_TEMPERATURE_TOO_HIGH                           = 0x00010134U;
constexpr tDiaResult DIA_E_TEMPERATURE_TOO_LOW                            = 0x00010135U;
constexpr tDiaResult DIA_E_THROTTLE_PEDAL_TOO_HIGH                        = 0x00010136U;
constexpr tDiaResult DIA_E_THROTTLE_PEDAL_TOO_LOW                         = 0x00010137U;
constexpr tDiaResult DIA_E_TORQUE_CONVERTER_CLUTCH_LOCKED                 = 0x00010138U;
constexpr tDiaResult DIA_E_TRANSMISSION_RANGE_NOT_IN_GEAR                 = 0x00010139U;
constexpr tDiaResult DIA_E_TRANSMISSION_RANGE_NOT_IN_NEUTRAL              = 0x0001013AU;
constexpr tDiaResult DIA_E_VEHICLE_SPEED_TOO_LOW                          = 0x0001013BU;

constexpr tDiaResult DIA_E_TIMER_NOT_ACTIVE       = 0x00010200U;
constexpr tDiaResult DIA_E_TIMER_HAS_NO_LISTENERS = 0x00010201U;

constexpr tDiaResult DIA_E_DATASET_NOT_SUPPORTED                       = 0x00010300U;
constexpr tDiaResult DIA_E_DATASET_NOT_AVAILABLE                       = 0x00010301U;
constexpr tDiaResult DIA_E_DATASET_NOT_FOUND                           = 0x00010302U;
constexpr tDiaResult DIA_E_DATASET_INVALID_LENGTH                      = 0x00010303U;
constexpr tDiaResult DIA_E_DATASET_INVALID_HASH                        = 0x00010304U;
constexpr tDiaResult DIA_E_DATASET_INVALID_DATA_POINTER                = 0x00010305U;
constexpr tDiaResult DIA_E_DATASET_INVALID_DATA_RANGE                  = 0x00010306U;
constexpr tDiaResult DIA_E_DATASET_INVALID_DATA_RANGE_START_BYTE       = 0x00010307U;
constexpr tDiaResult DIA_E_DATASET_INVALID_DATA_RANGE_STOP_BYTE        = 0x00010308U;
constexpr tDiaResult DIA_E_DATASET_INVALID_BLOCK_SEQUENCE_NUMBER       = 0x00010309U;
constexpr tDiaResult DIA_E_DATASET_LOAD_ERROR                          = 0x0001030AU;
constexpr tDiaResult DIA_E_DATASET_STORE_ERROR                         = 0x0001030BU;
constexpr tDiaResult DIA_E_DATASET_ALREADY_COMPLETED                   = 0x0001030CU;
constexpr tDiaResult DIA_E_DATASET_INVALID_OPERATION_MODE              = 0x0001030DU;
constexpr tDiaResult DIA_E_DATASET_DATA_UPLOAD_FAILED                  = 0x0001030EU;
constexpr tDiaResult DIA_E_DATA_DOWNLOAD_NO_DATA                       = 0x0001030FU;
constexpr tDiaResult DIA_E_DATA_DOWNLOAD_INVALID_DATA                  = 0x00010310U;
constexpr tDiaResult DIA_E_UPLOAD_DOWNLOAD_REJECTED_DUE_TO_POWER_LEVEL = 0x00010312U;
constexpr tDiaResult DIA_E_UPLOAD_DOWNLOAD_REQUEST_NO_STRATEGY         = 0x00010313U;
constexpr tDiaResult DIA_E_UPLOAD_DOWNLOAD_TRANSFER_NO_STRATEGY        = 0x00010314U;
constexpr tDiaResult DIA_E_UPLOAD_DOWNLOAD_EXIT_NO_STRATEGY            = 0x00010315U;
constexpr tDiaResult DIA_E_FILE_TRANSFER_NO_STRATEGY                   = 0x00010316U;
constexpr tDiaResult DIA_E_FILE_TRANSFER_REJECTED_DUE_TO_POWER_LEVEL   = 0x00010317U;

constexpr tDiaResult DIA_E_MEDIA_NOT_FOUND = 0x00010400U;
constexpr tDiaResult DIA_E_MEDIA_INVALID   = 0x00010401U;

constexpr tDiaResult DIA_E_ROUTINE_COMPLETE                  = 0x00000000U;
constexpr tDiaResult DIA_E_ROUTINE_INCOMPLETE                = 0x00010410U;
constexpr tDiaResult DIA_E_ROUTINE_FAILED                    = 0x00010411U;
constexpr tDiaResult DIA_E_ROUTINE_ABORTED                   = 0x00010412U;
constexpr tDiaResult DIA_E_ROUTINE_BUSY                      = 0x00010413U;
constexpr tDiaResult DIA_E_ROUTINE_RESULT_PENDING            = 0x00010414U;
constexpr tDiaResult DIA_E_ROUTINE_SUBFUNCTION_NOT_SUPPORTED = 0x00010415U;
constexpr tDiaResult DIA_E_ROUTINE_START_FAILED              = 0x00010416U;
constexpr tDiaResult DIA_E_ROUTINE_TIMEOUT                   = 0x00010417U;

constexpr tDiaResult DIA_E_FILE_OPERATION_FAILED_OPEN  = 0x00010440U;
constexpr tDiaResult DIA_E_FILE_OPERATION_FAILED_CLOSE = 0x00010441U;
constexpr tDiaResult DIA_E_FILE_OPERATION_FAILED_READ  = 0x00010442U;
constexpr tDiaResult DIA_E_FILE_OPERATION_FAILED_WRITE = 0x00010443U;

constexpr tDiaResult DIA_E_OPERATION_INVALID = 0x00010444U;

constexpr tDiaResult DIA_E_VOLTAGE_TOO_HIGH = 0x00010500U;
constexpr tDiaResult DIA_E_VOLTAGE_TOO_LOW  = 0x00010501U;

constexpr tDiaResult DIA_E_SERVICE_HANDLER_NOT_AVAILABLE { 0x00010600U };
constexpr tDiaResult DIA_E_SERVICE_HANDLER_MESSAGE_NEEDS_TO_BE_CONSUMED_BY_SOMEONE_ELSE { 0x00010601U };

constexpr tDiaResult DIA_E_IOCTRL_PRECONDITIONS_NOT_MATCHED = 0x00010700U;

constexpr tDiaResult DIA_E_PROCESSING_FAILED = 0x00010800U;
constexpr tDiaResult DIA_E_INVALID_REQUEST   = 0x00010801U;

constexpr tDiaResult DIA_E_SYSSET_PLUGIN_PREPARATION_FAILED     = 0x00010900U;
constexpr tDiaResult DIA_E_SYSSET_PLUGIN_EXECUTION_FAILED       = 0x00010901U;
constexpr tDiaResult DIA_E_SYSSET_PLUGIN_FINALIZATION_FAILED    = 0x00010902U;
constexpr tDiaResult DIA_E_SYSSET_INVALID_TYPE                  = 0x00010903U;
constexpr tDiaResult DIA_E_SYSSET_INVALID_AREA                  = 0x00010904U;
constexpr tDiaResult DIA_E_SYSSET_INVALID_MODE                  = 0x00010905U;
constexpr tDiaResult DIA_E_SYSSET_REQUEST_REJECTED              = 0x00010906U;
constexpr tDiaResult DIA_E_SYSSET_REQUEST_REJECTED_INVALID_MODE = 0x00010907U;

constexpr tDiaResult DIA_E_SOCKET_CONFIG_NOT_AVAILABLE      = 0x00010A00U;
constexpr tDiaResult DIA_E_SOCKET_CREATION_BYPASSED         = 0x00010A01U;
constexpr tDiaResult DIA_E_SOCKET_CREATION_FAILED           = 0x00010A02U;
constexpr tDiaResult DIA_E_SOCKET_DGRAM_INIT_FAILED         = 0x00010A03U;
constexpr tDiaResult DIA_E_SOCKET_LOCAL_HOST_NOT_AVAILABLE  = 0x00010A04U;
constexpr tDiaResult DIA_E_SOCKET_LOCAL_BIND_FAILED         = 0x00010A05U;
constexpr tDiaResult DIA_E_SOCKET_SERVER_HOST_NOT_AVAILABLE = 0x00010A06U;
constexpr tDiaResult DIA_E_SOCKET_CONNECT_FAILED            = 0x00010A07U;
constexpr tDiaResult DIA_E_SOCKET_NOT_AVAILABLE             = 0x00010A08U;
constexpr tDiaResult DIA_E_SOCKET_WRITE_DATA_FAILED         = 0x00010A09U;
constexpr tDiaResult DIA_E_SOCKET_WRITE_DATA_FAILED_NO_DATA = 0x00010A0AU;
constexpr tDiaResult DIA_E_SOCKET_READ_DATA_FAILED          = 0x00010A0BU;

constexpr tDiaResult DIA_E_DYNLOAD_MANIFEST_NOT_AVAILABLE = 0x00010B00U;
constexpr tDiaResult DIA_E_DYNLOAD_INVALID_HANDLE         = 0x00010B01U;
constexpr tDiaResult DIA_E_DYNLOAD_INVALID_POINTER        = 0x00010B02U;
constexpr tDiaResult DIA_E_DYNLOAD_INVALID_SYMBOL         = 0x00010B03U;
constexpr tDiaResult DIA_E_DYNLOAD_INVALID_ITEM_TYPE      = 0x00010B04U;
constexpr tDiaResult DIA_E_DYNLOAD_OPEN_FAILED            = 0x00010B05U;
constexpr tDiaResult DIA_E_DYNLOAD_CLOSE_FAILED           = 0x00010B06U;
constexpr tDiaResult DIA_E_DYNLOAD_ITEM_NOT_FOUND         = 0x00010B07U;

constexpr tDiaResult DIA_E_ASF_PROXY_NOT_AVAILABLE = 0x00010C00U;
constexpr tDiaResult DIA_E_OUT_OF_MEMORY           = 0x00010C01U;

constexpr tDiaResult DIA_E_FSM_NOT_AVAILABLE = 0x00010D00U;

constexpr tDiaResult DIA_E_NO_INSTANCE_OF_APPLICATION               = 0x00010E00U;
constexpr tDiaResult DIA_E_NO_INSTANCE_OF_APPLICATION_CONTROLLER    = 0x00010E01U;
constexpr tDiaResult DIA_E_NO_INSTANCE_OF_COMMUNICATION_CHANNEL_INC = 0x00010E02U;
constexpr tDiaResult DIA_E_NO_INSTANCE_OF_CONFIG_MANAGER            = 0x00010E03U;
constexpr tDiaResult DIA_E_NO_INSTANCE_OF_DATA_DOWNLOAD_MANAGER     = 0x00010E04U;
constexpr tDiaResult DIA_E_NO_INSTANCE_OF_DYNAMIC_LOADER            = 0x00010E05U;
constexpr tDiaResult DIA_E_NO_INSTANCE_OF_ENGINE_MANAGER            = 0x00010E06U;
constexpr tDiaResult DIA_E_NO_INSTANCE_OF_FACTORY                   = 0x00010E07U;
constexpr tDiaResult DIA_E_NO_INSTANCE_OF_IO_CONTROL_MANAGER        = 0x00010E08U;
constexpr tDiaResult DIA_E_NO_INSTANCE_OF_ROUTINE_CONTROL_MANAGER   = 0x00010E09U;
constexpr tDiaResult DIA_E_NO_INSTANCE_OF_SECURITY_MANAGER          = 0x00010E0AU;
constexpr tDiaResult DIA_E_NO_INSTANCE_OF_SYSTEM_SETTINGS_MANAGER   = 0x00010E0BU;

constexpr tDiaResult DIA_E_AUDIO_CONNECTION_FAILED        = 0x00010F00U;
constexpr tDiaResult DIA_E_AUDIO_CONNECTION_NOT_SUPPORTED = 0x00010F01U;
constexpr tDiaResult DIA_E_AUDIO_SINK_NOT_SUPPORTED       = 0x00010F02U;
constexpr tDiaResult DIA_E_AUDIO_SOURCE_NOT_SUPPORTED     = 0x00010F03U;

constexpr tDiaResult DIA_E_EMPTY_STRING = 0x00010F04U;

constexpr tDiaResult DIA_E_FLASH_ENGINE_UNKNOWN_JOB            = 0x00011000U;
constexpr tDiaResult DIA_E_FLASH_ENGINE_UNPACKING_FAILED       = 0x00011001U;
constexpr tDiaResult DIA_E_FLASH_ENGINE_WDBI_ERROR             = 0x00011002U;
constexpr tDiaResult DIA_E_FLASH_ENGINE_SESSION_CHANGE_ERROR   = 0x00011003U;
constexpr tDiaResult DIA_E_FLASH_ENGINE_REQUEST_DOWNLOAD_ERROR = 0x00011004U;
constexpr tDiaResult DIA_E_FLASH_ENGINE_TRANSFER_DATA_ERROR    = 0x00011005U;
constexpr tDiaResult DIA_E_FLASH_ENGINE_TRANSFER_EXIT_ERROR    = 0x00011006U;
constexpr tDiaResult DIA_E_FLASH_ENGINE_FLASH_CONTAINER_ERROR  = 0x00011007U;
constexpr tDiaResult DIA_E_FLASH_ENGINE_EXPECTED_IDENT_ERROR   = 0x00011008U;
constexpr tDiaResult DIA_E_FLASH_ENGINE_DISABLE_FLUSH_ERROR    = 0x00011009U;
constexpr tDiaResult DIA_E_FLASH_ENGINE_ENABLE_FLUSH_ERROR     = 0x0001100AU;
constexpr tDiaResult DIA_E_FLASH_ENGINE_DATA_ERROR             = 0x0001100BU;
constexpr tDiaResult DIA_E_FLASH_ENGINE_CATALOG_ERROR          = 0x0001100CU;

constexpr tDiaResult DIA_E_SESSION_CONTROLLER_SETUP_LOAD_FAILED         = 0x00011100U;
constexpr tDiaResult DIA_E_SESSION_CONTROLLER_SETUP_DEFAULT_SESSION_NOK = 0x00011101U;

// misc
constexpr tDiaResult DIA_E_INCOMPATIBLE_SIGNATURE                  = 0x00011200U;
constexpr tDiaResult DIA_E_VALIDATION_CAN_BE_STOPPED_AFTER_SUCCESS = 0x00011201U;

// DEM related
constexpr tDiaResult DIA_E_ITC_IGNORED         = 0x00012000U;
constexpr tDiaResult DIA_E_MEMORY_ID_NOT_FOUND = 0x00012001U;
constexpr tDiaResult DIA_E_STORING_FAILED      = 0x00012002U;

// Authentication related
constexpr tDiaResult DIA_E_AUTHENTICATION_FAILED = 0x00013000U;

struct dia_ResultInfo
{
   tDiaResult  mResultValue;
   const char* mResultString;
};

const dia_ResultInfo
   aCommonResultData[] =
{
//    Value                                                       String
   { DIA_SUCCESS,                                                        "DIA_SUCCESS"                                                        },
   { DIA_FAILED,                                                         "DIA_FAILED"                                                         },
   { DIA_E_NOT_SUPPORTED,                                                "DIA_E_NOT_SUPPORTED"                                                },
   { DIA_E_NOT_IMPLEMENTED,                                              "DIA_E_NOT_IMPLEMENTED"                                              },
   { DIA_E_NOT_AVAILABLE,                                                "DIA_E_NOT_AVAILABLE"                                                },
   { DIA_E_NOT_FOUND,                                                    "DIA_E_NOT_FOUND"                                                    },
   { DIA_E_TIMEOUT,                                                      "DIA_E_TIMEOUT"                                                      },
   { DIA_E_ALREADY_EXISTS,                                               "DIA_E_ALREADY_EXISTS"                                               },
   { DIA_E_ALREADY_STARTED,                                              "DIA_E_ALREADY_STARTED"                                              },
   { DIA_E_OBSOLETE,                                                     "DIA_E_OBSOLETE"                                                     },
   { DIA_E_TEMPORARY_NOT_AVAILABLE,                                      "DIA_E_TEMPORARY_NOT_AVAILABLE"                                      },
   { DIA_E_INVALID_POINTER,                                              "DIA_E_INVALID_POINTER"                                              },
   { DIA_E_INVALID_IDENTIFIER,                                           "DIA_E_INVALID_IDENTIFIER"                                           },
   { DIA_E_INVALID_KEY,                                                  "DIA_E_INVALID_KEY"                                                  },
   { DIA_E_INVALID_PROP_TYPE,                                            "DIA_E_INVALID_PROP_TYPE"                                            },
   { DIA_E_INVALID_LENGTH,                                               "DIA_E_INVALID_LENGTH"                                               },
   { DIA_E_INVALID_MESSAGE,                                              "DIA_E_INVALID_MESSAGE"                                              },
   { DIA_E_INVALID_STATUS_MASK,                                          "DIA_E_INVALID_STATUS_MASK"                                          },
   { DIA_E_INVALID_FILE_NAME,                                            "DIA_E_INVALID_FILE_NAME"                                            },
   { DIA_E_INVALID_SOURCE,                                               "DIA_E_INVALID_SOURCE"                                               },
   { DIA_E_RESPONSE_PENDING,                                             "DIA_E_RESPONSE_PENDING"                                             },
   { DIA_E_UID_COLLISION,                                                "DIA_E_UID_COLLISION"                                                },
   { DIA_E_IDENTIFIER_NOT_FOUND,                                         "DIA_E_IDENTIFIER_NOT_FOUND"                                         },
   { DIA_E_KEY_NOT_FOUND,                                                "DIA_E_KEY_NOT_FOUND"                                                },
   { DIA_E_KEY_NOT_SUPPORTED,                                            "DIA_E_KEY_NOT_SUPPORTED"                                            },
   { DIA_E_KEY_NOT_AVAILABLE,                                            "DIA_E_KEY_NOT_AVAILABLE"                                            },
   { DIA_E_KEY_ALREADY_EXISTS,                                           "DIA_E_KEY_ALREADY_EXISTS"                                           },
   { DIA_E_CHECKSUM_ERROR,                                               "DIA_E_CHECKSUM_ERROR"                                               },
   { DIA_E_DRIVER_NOT_AVAILABLE,                                         "DIA_E_DRIVER_NOT_AVAILABLE"                                         },
   { DIA_E_DRIVER_OPEN_FAILED,                                           "DIA_E_DRIVER_OPEN_FAILED"                                           },
   { DIA_E_DRIVER_CLOSE_FAILED,                                          "DIA_E_DRIVER_CLOSE_FAILED"                                          },
   { DIA_E_DRIVER_IOCTRL_FAILED,                                         "DIA_E_DRIVER_IOCTRL_FAILED"                                         },
   { DIA_E_DRIVER_FLUSH_FAILED,                                          "DIA_E_DRIVER_FLUSH_FAILED"                                          },
   { DIA_E_DRIVER_FLUSH_DISABLED,                                        "DIA_E_DRIVER_FLUSH_DISABLED"                                        },
   { DIA_E_OPEN_FAILED_TRACE,                                            "DIA_E_OPEN_FAILED_TRACE"                                            },
   { DIA_E_OPEN_FAILED_REGISTRY,                                         "DIA_E_OPEN_FAILED_REGISTRY"                                         },
   { DIA_E_OPEN_FAILED_KDS,                                              "DIA_E_OPEN_FAILED_KDS"                                              },
   { DIA_E_OPEN_FAILED_GPIO,                                             "DIA_E_OPEN_FAILED_GPIO"                                             },
   { DIA_E_OPEN_FAILED_ADC,                                              "DIA_E_OPEN_FAILED_ADC"                                              },
   { DIA_E_CLOSE_FAILED_REGISTRY,                                        "DIA_E_CLOSE_FAILED_REGISTRY"                                        },
   { DIA_E_CLOSE_FAILED_KDS,                                             "DIA_E_CLOSE_FAILED_KDS"                                             },
   { DIA_E_CLOSE_FAILED_GPIO,                                            "DIA_E_CLOSE_FAILED_GPIO"                                            },
   { DIA_E_CLOSE_FAILED_ADC,                                             "DIA_E_CLOSE_FAILED_ADC"                                             },
   { DIA_E_READ_FAILED_REGISTRY,                                         "DIA_E_READ_FAILED_REGISTRY"                                         },
   { DIA_E_READ_FAILED_KDS,                                              "DIA_E_READ_FAILED_KDS"                                              },
   { DIA_E_READ_FAILED_GPIO,                                             "DIA_E_READ_FAILED_GPIO"                                             },
   { DIA_E_READ_FAILED_ADC,                                              "DIA_E_READ_FAILED_ADC"                                              },
   { DIA_E_WRITE_FAILED_REGISTRY,                                        "DIA_E_WRITE_FAILED_REGISTRY"                                        },
   { DIA_E_WRITE_FAILED_KDS,                                             "DIA_E_WRITE_FAILED_KDS"                                             },
   { DIA_E_WRITE_FAILED_GPIO,                                            "DIA_E_WRITE_FAILED_GPIO"                                            },
   { DIA_E_WRITE_FAILED_ADC,                                             "DIA_E_WRITE_FAILED_ADC"                                             },
   { DIA_E_DELETE_FAILED_KDS,                                            "DIA_E_DELETE_FAILED_KDS"                                            },
   { DIA_E_CONFMGR_INV_TYPE,                                             "DIA_E_CONFMGR_INV_TYPE"                                             },
   { DIA_E_CONFMGR_INV_PROPBAG,                                          "DIA_E_CONFMGR_INV_PROPBAG"                                          },
   { DIA_E_CONFMGR_NOT_AVAILABLE,                                        "DIA_E_CONFMGR_NOT_AVAILABLE"                                        },
   { DIA_E_CONFMGR_INV_PROPID,                                           "DIA_E_CONFMGR_INV_PROPID"                                           },
   { DIA_E_INTERFACE_ID_MISMATCH,                                        "DIA_E_INTERFACE_ID_MISMATCH"                                        },
   { DIA_E_INTERFACE_PTR_MISMATCH,                                       "DIA_E_INTERFACE_PTR_MISMATCH"                                       },
   { DIA_E_THREAD_ALREADY_REGISTERED,                                    "DIA_E_THREAD_ALREADY_REGISTERED"                                    },
   { DIA_E_THREAD_ID_INVALID,                                            "DIA_E_THREAD_ID_INVALID"                                            },
   { DIA_E_MEMALLOC_FAILED,                                              "DIA_E_MEMALLOC_FAILED"                                              },
   { DIA_E_ACCESS_DENIED,                                                "DIA_E_ACCESS_DENIED"                                                },
   { DIA_E_ACCESS_INVALID_FORMAT,                                        "DIA_E_ACCESS_INVALID_FORMAT"                                        },
   { DIA_E_ACCESS_SERVICE_NOT_SUPPORTED,                                 "DIA_E_ACCESS_SERVICE_NOT_SUPPORTED"                                 },
   { DIA_E_ACCESS_SERVICE_NOT_SUPPORTED_BY_SESSION,                      "DIA_E_ACCESS_SERVICE_NOT_SUPPORTED_BY_SESSION"                      },
   { DIA_E_ACCESS_SUBFUNC_NOT_SUPPORTED,                                 "DIA_E_ACCESS_SUBFUNC_NOT_SUPPORTED"                                 },
   { DIA_E_ACCESS_SUBFUNC_NOT_SUPPORTED_BY_SESSION,                      "DIA_E_ACCESS_SUBFUNC_NOT_SUPPORTED_BY_SESSION"                      },
   { DIA_E_ACCESS_REJECTED_BY_SECURITY_LEVEL,                            "DIA_E_ACCESS_REJECTED_BY_SECURITY_LEVEL"                            },
   { DIA_E_ACCESS_SUBFUNC_NOT_SUPPORTED_BY_CALIBRATION,                  "DIA_E_ACCESS_SUBFUNC_NOT_SUPPORTED_BY_CALIBRATION"                  },
   { DIA_E_ACCESS_GENERAL_PROGRAMMING_FAILURE,                           "DIA_E_ACCESS_GENERAL_PROGRAMMING_FAILURE"                           },
   { DIA_E_ACCESS_DID_NOT_SUPPORTED,                                     "DIA_E_ACCESS_DID_NOT_SUPPORTED"                                     },
   { DIA_E_ACCESS_DID_NOT_SUPPORTED_BY_SESSION,                          "DIA_E_ACCESS_DID_NOT_SUPPORTED_BY_SESSION"                          },
   { DIA_E_LOCK_FAILED,                                                  "DIA_E_LOCK_FAILED"                                                  },
   { DIA_E_LOCK_TIMEOUT,                                                 "DIA_E_LOCK_TIMEOUT"                                                 },
   { DIA_E_CONDVAR_FAILED,                                               "DIA_E_CONDVAR_FAILED"                                               },
   { DIA_E_CONDVAR_TIMEOUT,                                              "DIA_E_CONDVAR_TIMEOUT"                                              },
   { DIA_E_CONDITIONS_NOT_CORRECT,                                       "DIA_E_CONDITIONS_NOT_CORRECT"                                       },
   { DIA_E_OUT_OF_RANGE,                                                 "DIA_E_OUT_OF_RANGE"                                                 },
   { DIA_E_SEQUENCE_ERROR,                                               "DIA_E_SEQUENCE_ERROR"                                               },
   { DIA_E_BUSY_REPEAT,                                                  "DIA_E_BUSY_REPEAT"                                                  },
   { DIA_E_ROUTINE_NOT_COMPLETE,                                         "DIA_E_ROUTINE_NOT_COMPLETE"                                         },
   { DIA_E_SECURITY_ACCESS_DENIED,                                       "DIA_E_SECURITY_ACCESS_DENIED"                                       },
   { DIA_E_INVALID_SECURITY_KEY,                                         "DIA_E_INVALID_SECURITY_KEY"                                         },
   { DIA_E_EXCEED_NUMBER_OF_ATTEMPTS,                                    "DIA_E_EXCEED_NUMBER_OF_ATTEMPTS"                                    },
   { DIA_E_SUBFUNCTION_NOT_SUPPORTED,                                    "DIA_E_SUBFUNCTION_NOT_SUPPORTED"                                    },
   { DIA_E_SUBFUNCTION_NOT_SUPPORTED_IN_ACTIVE_SESSION,                  "DIA_E_SUBFUNCTION_NOT_SUPPORTED_IN_ACTIVE_SESSION"                  },
   { DIA_E_SERVICE_NOT_SUPPORTED,                                        "DIA_E_SERVICE_NOT_SUPPORTED"                                        },
   { DIA_E_SERVICE_NOT_SUPPORTED_IN_ACTIVE_SESSION,                      "DIA_E_SERVICE_NOT_SUPPORTED_IN_ACTIVE_SESSION"                      },
   { DIA_E_REQUIRED_TIME_DELAY_NOT_EXPIRED,                              "DIA_E_REQUIRED_TIME_DELAY_NOT_EXPIRED"                              },
   { DIA_E_GENERAL_REJECT,                                               "DIA_E_GENERAL_REJECT"                                               },
   { DIA_E_INVALID_MESSAGE_LENGTH_OR_INVALID_FORMAT,                     "DIA_E_INVALID_MESSAGE_LENGTH_OR_INVALID_FORMAT"                     },
   { DIA_E_GENERAL_PROGRAMMING_FAILURE,                                  "DIA_E_GENERAL_PROGRAMMING_FAILURE"                                  },
   { DIA_E_WRONG_BLOCK_SEQUENCE_NUMBER,                                  "DIA_E_WRONG_BLOCK_SEQUENCE_NUMBER"                                  },
   { DIA_E_TRANSFER_DATA_SUSPENDED,                                      "DIA_E_TRANSFER_DATA_SUSPENDED"                                      },
   { DIA_E_ENGINE_IS_RUNNING,                                            "DIA_E_ENGINE_IS_RUNNING"                                            },
   { DIA_E_VEHICLE_SPEED_TOO_HIGH,                                       "DIA_E_VEHICLE_SPEED_TOO_HIGH"                                       },
   { DIA_E_TIMER_NOT_ACTIVE,                                             "DIA_E_TIMER_NOT_ACTIVE"                                             },
   { DIA_E_TIMER_HAS_NO_LISTENERS,                                       "DIA_E_TIMER_HAS_NO_LISTENERS"                                       },
   { DIA_E_DATASET_NOT_SUPPORTED,                                        "DIA_E_DATASET_NOT_SUPPORTED"                                        },
   { DIA_E_DATASET_NOT_AVAILABLE,                                        "DIA_E_DATASET_NOT_AVAILABLE"                                        },
   { DIA_E_DATASET_NOT_FOUND,                                            "DIA_E_DATASET_NOT_FOUND"                                            },
   { DIA_E_DATASET_INVALID_LENGTH,                                       "DIA_E_DATASET_INVALID_LENGTH"                                       },
   { DIA_E_DATASET_INVALID_HASH,                                         "DIA_E_DATASET_INVALID_HASH"                                         },
   { DIA_E_DATASET_INVALID_DATA_POINTER,                                 "DIA_E_DATASET_INVALID_DATA_POINTER"                                 },
   { DIA_E_DATASET_INVALID_DATA_RANGE,                                   "DIA_E_DATASET_INVALID_DATA_RANGE"                                   },
   { DIA_E_DATASET_INVALID_DATA_RANGE_START_BYTE,                        "DIA_E_DATASET_INVALID_DATA_RANGE_START_BYTE"                        },
   { DIA_E_DATASET_INVALID_DATA_RANGE_STOP_BYTE,                         "DIA_E_DATASET_INVALID_DATA_RANGE_STOP_BYTE"                         },
   { DIA_E_DATASET_INVALID_BLOCK_SEQUENCE_NUMBER,                        "DIA_E_DATASET_INVALID_BLOCK_SEQUENCE_NUMBER"                        },
   { DIA_E_DATASET_LOAD_ERROR,                                           "DIA_E_DATASET_LOAD_ERROR"                                           },
   { DIA_E_DATASET_STORE_ERROR,                                          "DIA_E_DATASET_STORE_ERROR"                                          },
   { DIA_E_DATASET_ALREADY_COMPLETED,                                    "DIA_E_DATASET_ALREADY_COMPLETED"                                    },
   { DIA_E_DATASET_INVALID_OPERATION_MODE,                               "DIA_E_DATASET_INVALID_OPERATION_MODE"                               },
   { DIA_E_DATASET_DATA_UPLOAD_FAILED,                                   "DIA_E_DATASET_DATA_UPLOAD_FAILED"                                   },
   { DIA_E_DATA_DOWNLOAD_NO_DATA,                                        "DIA_E_DATA_DOWNLOAD_NO_DATA"                                        },
   { DIA_E_DATA_DOWNLOAD_INVALID_DATA,                                   "DIA_E_DATA_DOWNLOAD_INVALID_DATA"                                   },
   { DIA_E_UPLOAD_DOWNLOAD_NOT_ACCEPTED,                                 "DIA_E_UPLOAD_DOWNLOAD_NOT_ACCEPTED"                                 },
   { DIA_E_UPLOAD_DOWNLOAD_REJECTED_DUE_TO_POWER_LEVEL,                  "DIA_E_UPLOAD_DOWNLOAD_REJECTED_DUE_TO_POWER_LEVEL"                  },
   { DIA_E_MEDIA_NOT_FOUND,                                              "DIA_E_MEDIA_NOT_FOUND"                                              },
   { DIA_E_MEDIA_INVALID,                                                "DIA_E_MEDIA_INVALID"                                                },
   { DIA_E_ROUTINE_COMPLETE,                                             "DIA_E_ROUTINE_COMPLETE"                                             },
   { DIA_E_ROUTINE_INCOMPLETE,                                           "DIA_E_ROUTINE_INCOMPLETE"                                           },
   { DIA_E_ROUTINE_FAILED,                                               "DIA_E_ROUTINE_FAILED"                                               },
   { DIA_E_ROUTINE_ABORTED,                                              "DIA_E_ROUTINE_ABORTED"                                              },
   { DIA_E_ROUTINE_BUSY,                                                 "DIA_E_ROUTINE_BUSY"                                                 },
   { DIA_E_ROUTINE_RESULT_PENDING,                                       "DIA_E_ROUTINE_RESULT_PENDING"                                       },
   { DIA_E_ROUTINE_SUBFUNCTION_NOT_SUPPORTED,                            "DIA_E_ROUTINE_SUBFUNCTION_NOT_SUPPORTED"                            },
   { DIA_E_ROUTINE_START_FAILED,                                         "DIA_E_ROUTINE_START_FAILED"                                         },
   { DIA_E_ROUTINE_TIMEOUT,                                              "DIA_E_ROUTINE_TIMEOUT"                                              },
   { DIA_E_FILE_OPERATION_FAILED_OPEN,                                   "DIA_E_FILE_OPERATION_FAILED_OPEN"                                   },
   { DIA_E_FILE_OPERATION_FAILED_CLOSE,                                  "DIA_E_FILE_OPERATION_FAILED_CLOSE"                                  },
   { DIA_E_FILE_OPERATION_FAILED_READ,                                   "DIA_E_FILE_OPERATION_FAILED_READ"                                   },
   { DIA_E_FILE_OPERATION_FAILED_WRITE,                                  "DIA_E_FILE_OPERATION_FAILED_WRITE"                                  },
   { DIA_E_OPERATION_INVALID,                                            "DIA_E_OPERATION_INVALID"                                            },
   { DIA_E_VOLTAGE_TOO_HIGH,                                             "DIA_E_VOLTAGE_TOO_HIGH"                                             },
   { DIA_E_VOLTAGE_TOO_LOW,                                              "DIA_E_VOLTAGE_TOO_LOW"                                              },
   { DIA_E_SERVICE_HANDLER_NOT_AVAILABLE,                                "DIA_E_SERVICE_HANDLER_NOT_AVAILABLE"                                },
   { DIA_E_SERVICE_HANDLER_MESSAGE_NEEDS_TO_BE_CONSUMED_BY_SOMEONE_ELSE, "DIA_E_SERVICE_HANDLER_MESSAGE_NEEDS_TO_BE_CONSUMED_BY_SOMEONE_ELSE" },
   { DIA_E_IOCTRL_PRECONDITIONS_NOT_MATCHED,                             "DIA_E_IOCTRL_PRECONDITIONS_NOT_MATCHED"                             },
   { DIA_E_PROCESSING_FAILED,                                            "DIA_E_PROCESSING_FAILED"                                            },
   { DIA_E_INVALID_REQUEST,                                              "DIA_E_INVALID_REQUEST"                                              },
   { DIA_E_SYSSET_PLUGIN_PREPARATION_FAILED,                             "DIA_E_SYSSET_PLUGIN_PREPARATION_FAILED"                             },
   { DIA_E_SYSSET_PLUGIN_EXECUTION_FAILED,                               "DIA_E_SYSSET_PLUGIN_EXECUTION_FAILED"                               },
   { DIA_E_SYSSET_PLUGIN_FINALIZATION_FAILED,                            "DIA_E_SYSSET_PLUGIN_FINALIZATION_FAILED"                            },
   { DIA_E_SYSSET_INVALID_TYPE,                                          "DIA_E_SYSSET_INVALID_TYPE"                                          },
   { DIA_E_SYSSET_INVALID_AREA,                                          "DIA_E_SYSSET_INVALID_AREA"                                          },
   { DIA_E_SYSSET_INVALID_MODE,                                          "DIA_E_SYSSET_INVALID_MODE"                                          },
   { DIA_E_SYSSET_REQUEST_REJECTED,                                      "DIA_E_SYSSET_REQUEST_REJECTED"                                      },
   { DIA_E_SYSSET_REQUEST_REJECTED_INVALID_MODE,                         "DIA_E_SYSSET_REQUEST_REJECTED_INVALID_MODE"                         },
   { DIA_E_FILE_DOES_NOT_EXIST,                                          "DIA_E_FILE_DOES_NOT_EXIST"                                          },
   { DIA_E_FILE_OPEN_FAILED,                                             "DIA_E_FILE_OPEN_FAILED"                                             },
   { DIA_E_FILE_CLOSE_FAILED,                                            "DIA_E_FILE_CLOSE_FAILED"                                            },
   { DIA_E_FILE_READ_FAILED,                                             "DIA_E_FILE_READ_FAILED"                                             },
   { DIA_E_FILE_WRITE_FAILED,                                            "DIA_E_FILE_WRITE_FAILED"                                            },
   { DIA_E_DIR_CREATE_FAILED,                                            "DIA_E_DIR_CREATE_FAILED"                                            },
   { DIA_E_DIR_DELETE_FAILED,                                            "DIA_E_DIR_DELETE_FAILED"                                            },
   { DIA_E_AUDIO_CONNECTION_FAILED,                                      "DIA_E_AUDIO_CONNECTION_FAILED"                                      },
   { DIA_E_AUDIO_CONNECTION_NOT_SUPPORTED,                               "DIA_E_AUDIO_CONNECTION_NOT_SUPPORTED"                               },
   { DIA_E_AUDIO_SINK_NOT_SUPPORTED,                                     "DIA_E_AUDIO_SINK_NOT_SUPPORTED"                                     },
   { DIA_E_AUDIO_SOURCE_NOT_SUPPORTED,                                   "DIA_E_AUDIO_SOURCE_NOT_SUPPORTED"                                   },
   { DIA_E_FLASH_ENGINE_UNKNOWN_JOB,                                     "DIA_E_FLASH_ENGINE_UNKNOWN_JOB"                                     },
   { DIA_E_FLASH_ENGINE_UNPACKING_FAILED,                                "DIA_E_FLASH_ENGINE_UNPACKING_FAILED"                                },
   { DIA_E_FLASH_ENGINE_WDBI_ERROR,                                      "DIA_E_FLASH_ENGINE_WDBI_ERROR"                                      },
   { DIA_E_FLASH_ENGINE_SESSION_CHANGE_ERROR,                            "DIA_E_FLASH_ENGINE_SESSION_CHANGE_ERROR"                            },
   { DIA_E_FLASH_ENGINE_REQUEST_DOWNLOAD_ERROR,                          "DIA_E_FLASH_ENGINE_REQUEST_DOWNLOAD_ERROR"                          },
   { DIA_E_FLASH_ENGINE_TRANSFER_DATA_ERROR,                             "DIA_E_FLASH_ENGINE_TRANSFER_DATA_ERROR"                             },
   { DIA_E_FLASH_ENGINE_TRANSFER_EXIT_ERROR,                             "DIA_E_FLASH_ENGINE_TRANSFER_EXIT_ERROR"                             },
   { DIA_E_FLASH_ENGINE_FLASH_CONTAINER_ERROR,                           "DIA_E_FLASH_ENGINE_FLASH_CONTAINER_ERROR"                           },
   { DIA_E_FLASH_ENGINE_EXPECTED_IDENT_ERROR,                            "DIA_E_FLASH_ENGINE_EXPECTED_IDENT_ERROR"                            },
   { DIA_E_FLASH_ENGINE_DISABLE_FLUSH_ERROR,                             "DIA_E_FLASH_ENGINE_DISABLE_FLUSH_ERROR"                             },
   { DIA_E_FLASH_ENGINE_ENABLE_FLUSH_ERROR,                              "DIA_E_FLASH_ENGINE_ENABLE_FLUSH_ERROR"                              },
   { DIA_E_FLASH_ENGINE_DATA_ERROR,                                      "DIA_E_FLASH_ENGINE_DATA_ERROR"                                      },
   { DIA_E_FLASH_ENGINE_CATALOG_ERROR,                                   "DIA_E_FLASH_ENGINE_CATALOG_ERROR"                                   },
   { DIA_E_EMPTY_STRING,                                                 "DIA_E_EMPTY_STRING"                                                 },
   { DIA_E_ITC_IGNORED,                                                  "DIA_E_ITC_IGNORED"                                                  },
   { DIA_E_BRAKE_SWITCH_NOT_CLOSED,                                      "DIA_E_BRAKE_SWITCH_NOT_CLOSED"                                      },
   { DIA_E_ENGINE_IS_NOT_RUNNING,                                        "DIA_E_ENGINE_IS_NOT_RUNNING"                                        },
   { DIA_E_ENGINE_RUN_TIME_TOO_LOW,                                      "DIA_E_ENGINE_RUN_TIME_TOO_LOW"                                      },
   { DIA_E_FAILURE_PREVENTS_EXECUTION_OF_REQUESTED_ACTION,               "DIA_E_FAILURE_PREVENTS_EXECUTION_OF_REQUESTED_ACTION"               },
   { DIA_E_NO_PROCESSING_NO_RESPONSE,                                    "DIA_E_NO_PROCESSING_NO_RESPONSE"                                    },
   { DIA_E_NO_RESPONSE_FROM_SUBNET_COMPONENT,                            "DIA_E_NO_RESPONSE_FROM_SUBNET_COMPONENT"                            },
   { DIA_E_RPM_TOO_HIGH,                                                 "DIA_E_RPM_TOO_HIGH"                                                 },
   { DIA_E_RPM_TOO_LOW,                                                  "DIA_E_RPM_TOO_LOW"                                                  },
   { DIA_E_SHIFTER_LEVER_NOT_IN_PARK,                                    "DIA_E_SHIFTER_LEVER_NOT_IN_PARK"                                    },
   { DIA_E_TEMPERATURE_TOO_HIGH,                                         "DIA_E_TEMPERATURE_TOO_HIGH"                                         },
   { DIA_E_TEMPERATURE_TOO_LOW,                                          "DIA_E_TEMPERATURE_TOO_LOW"                                          },
   { DIA_E_THROTTLE_PEDAL_TOO_HIGH,                                      "DIA_E_THROTTLE_PEDAL_TOO_HIGH"                                      },
   { DIA_E_THROTTLE_PEDAL_TOO_LOW,                                       "DIA_E_THROTTLE_PEDAL_TOO_LOW"                                       },
   { DIA_E_TORQUE_CONVERTER_CLUTCH_LOCKED,                               "DIA_E_TORQUE_CONVERTER_CLUTCH_LOCKED"                               },
   { DIA_E_TRANSMISSION_RANGE_NOT_IN_GEAR,                               "DIA_E_TRANSMISSION_RANGE_NOT_IN_GEAR"                               },
   { DIA_E_TRANSMISSION_RANGE_NOT_IN_NEUTRAL,                            "DIA_E_TRANSMISSION_RANGE_NOT_IN_NEUTRAL"                            },
   { DIA_E_VEHICLE_SPEED_TOO_LOW,                                        "DIA_E_VEHICLE_SPEED_TOO_LOW"                                        },
   { DIA_E_MEMORY_ID_NOT_FOUND,                                          "DIA_E_MEMORY_ID_NOT_FOUND"                                          },
   { DIA_E_STORING_FAILED,                                               "DIA_E_STORING_FAILED"                                               }
};

} // namespace dia

#define DIA_ASSERT_ALWAYS()                                                       \
   do                                                                             \
   {                                                                              \
      DIA_TR_ERR( "DIA_ASSERT (UNIT_TEST_MODE) %s line#%d", __FILE__, __LINE__ ); \
      assert( 0 );                                                                \
   } while( false )

#define DIA_FATAL_ASSERT_ALWAYS()                                                       \
   do                                                                                   \
   {                                                                                    \
      DIA_TR_ERR( "DIA_FATAL_ASSERT (UNIT_TEST_MODE) %s line#%d", __FILE__, __LINE__ ); \
      assert( 0 );                                                                      \
   } while( false )

#define DIA_ASSERT( a )   (void) ( a )

#endif // DIA_UCORE_ERROR_H_INCLUDED
