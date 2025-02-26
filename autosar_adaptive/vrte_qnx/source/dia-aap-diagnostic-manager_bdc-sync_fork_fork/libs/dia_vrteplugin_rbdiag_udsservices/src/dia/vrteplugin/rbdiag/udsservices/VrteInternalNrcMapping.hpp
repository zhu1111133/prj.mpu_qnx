//! @copyright 2020-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#ifndef LIBS_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_SRC_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_VRTEINTERNALNRCMAPPING_H_INCLUDED
#define LIBS_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_SRC_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_VRTEINTERNALNRCMAPPING_H_INCLUDED

#include <bosch/vrte/dia/rb_diag_udsservices/UdsServiceNegativeResponseCode.h>
#include <dia_core.h>
#include <map>
namespace {

class VrteNrcInternalMapping
{
public:
   static std::map<bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode, dia::tDiaResult> mInternalNrcMap;
   static dia::tDiaResult getInternalNrc( bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode nrc )
   {
      dia::tDiaResult errCode { dia::DIA_E_CONDITIONS_NOT_CORRECT };
      auto            iter = mInternalNrcMap.find( nrc );

      if( VrteNrcInternalMapping::mInternalNrcMap.end() != iter )
      {
         errCode = iter->second;
      }

      return errCode;
   };
};
std::map<bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode, dia::tDiaResult> VrteNrcInternalMapping::mInternalNrcMap = {
   { bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kConditionsNotCorrect,                      dia::DIA_E_CONDITIONS_NOT_CORRECT                      },
   { bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kExceedNumberOfAttempts,                    dia::DIA_E_EXCEED_NUMBER_OF_ATTEMPTS                   },
   { bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject,                             dia::DIA_E_GENERAL_REJECT                              },
   { bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kIncorrectMessageLengthOrInvalidFormat,     dia::DIA_E_INVALID_MESSAGE_LENGTH_OR_INVALID_FORMAT    },
   { bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kInvalidKey,                                dia::DIA_E_INVALID_SECURITY_KEY                        },
   { bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kRequestOutOfRange,                         dia::DIA_E_OUT_OF_RANGE                                },
   { bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kRequestSequenceError,                      dia::DIA_E_SEQUENCE_ERROR                              },
   { bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kRequiredTimeDelayNotExpired,               dia::DIA_E_REQUIRED_TIME_DELAY_NOT_EXPIRED             },
   { bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kServiceNotSupported,                       dia::DIA_E_ACCESS_SERVICE_NOT_SUPPORTED                },
   { bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kSubfunctionNotSupported,                   dia::DIA_E_SUBFUNCTION_NOT_SUPPORTED                   },
   { bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralProgrammingFailure,                 dia::DIA_E_GENERAL_PROGRAMMING_FAILURE                 },
   { bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kVoltageTooHigh,                            dia::DIA_E_VOLTAGE_TOO_HIGH                            },
   { bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kVoltageTooLow,                             dia::DIA_E_VOLTAGE_TOO_LOW                             },
   { bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kTransferDataSuspended,                     dia::DIA_E_TRANSFER_DATA_SUSPENDED                     },
   { bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kWrongBlockSequenceCounter,                 dia::DIA_E_WRONG_BLOCK_SEQUENCE_NUMBER                 },
   { bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kUploadDownloadNotAccepted,                 dia::DIA_E_UPLOAD_DOWNLOAD_NOT_ACCEPTED                },
   { bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kResponseTooLong,                           dia::DIA_E_RESPONSE_TOO_LONG                           },
   { bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kBrakeSwitchNotClosed,                      dia::DIA_E_BRAKE_SWITCH_NOT_CLOSED                     },
   { bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kBusyRepeatRequest,                         dia::DIA_E_BUSY_REPEAT                                 },
   { bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kEngineIsNotRunning,                        dia::DIA_E_ENGINE_IS_NOT_RUNNING                       },
   { bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kEngineIsRunning,                           dia::DIA_E_ENGINE_IS_RUNNING                           },
   { bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kEngineRunTimeTooLow,                       dia::DIA_E_ENGINE_RUN_TIME_TOO_LOW                     },
   { bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kFailurePreventsExecutionOfRequestedAction,
     dia::DIA_E_FAILURE_PREVENTS_EXECUTION_OF_REQUESTED_ACTION },
   { bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kNoProcessingNoResponse,                    dia::DIA_E_NO_PROCESSING_NO_RESPONSE                   },
   { bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kNoResponseFromSubnetComponent,             dia::DIA_E_NO_RESPONSE_FROM_SUBNET_COMPONENT           },
   { bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kRpmTooHigh,                                dia::DIA_E_RPM_TOO_HIGH                                },
   { bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kRpmTooLow,                                 dia::DIA_E_RPM_TOO_LOW                                 },
   { bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kSecurityAccessDenied,                      dia::DIA_E_SECURITY_ACCESS_DENIED                      },
   { bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kServiceNotSupportedInActiveSession,        dia::DIA_E_SERVICE_NOT_SUPPORTED_IN_ACTIVE_SESSION     },
   { bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kShifterLeverNotInPark,                     dia::DIA_E_SHIFTER_LEVER_NOT_IN_PARK                   },
   { bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kSubFunctionNotSupportedInActiveSession,    dia::DIA_E_SUBFUNCTION_NOT_SUPPORTED_IN_ACTIVE_SESSION },
   { bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kTemperatureTooHigh,                        dia::DIA_E_TEMPERATURE_TOO_HIGH                        },
   { bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kTemperatureTooLow,                         dia::DIA_E_TEMPERATURE_TOO_LOW                         },
   { bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kThrottlePedalTooHigh,                      dia::DIA_E_THROTTLE_PEDAL_TOO_HIGH                     },
   { bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kThrottlePedalTooLow,                       dia::DIA_E_THROTTLE_PEDAL_TOO_LOW                      },
   { bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kTorqueConverterClutchLocked,               dia::DIA_E_TORQUE_CONVERTER_CLUTCH_LOCKED              },
   { bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kTransmissionRangeNotInGear,                dia::DIA_E_TRANSMISSION_RANGE_NOT_IN_GEAR              },
   { bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kTransmissionRangeNotInNeutral,             dia::DIA_E_TRANSMISSION_RANGE_NOT_IN_NEUTRAL           },
   { bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kVehicleSpeedTooHigh,                       dia::DIA_E_VEHICLE_SPEED_TOO_HIGH                      },
   { bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kVehicleSpeedTooLow,                        dia::DIA_E_VEHICLE_SPEED_TOO_LOW                       },
   { bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kResourceTemporarilyNotAvailable,           dia::DIA_E_TEMPORARY_NOT_AVAILABLE                     }
};

} // namespace
#endif
