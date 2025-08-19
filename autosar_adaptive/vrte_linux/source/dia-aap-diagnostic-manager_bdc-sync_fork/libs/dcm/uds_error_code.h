//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#ifndef LIB_LIBDMCOMMON_INCLUDE_DCM_CONNECTION_UDS_ERROR_CODE_H_
#define LIB_LIBDMCOMMON_INCLUDE_DCM_CONNECTION_UDS_ERROR_CODE_H_

namespace ara {
namespace diag {
namespace dcm {
namespace connection {

/**
 * \brief Enumerator with Uds negative response codes, positive response is needed for manufacturer/supplier indication
 */
enum UdsNegativeResponseCode : uint8_t {
  kPositiveResponse = 0x00,
  kGeneralReject = 0x10,
  kServiceNotSupported = 0x11,
  kSubFunctionNotSupported = 0x12,
  kIncorrectMessageLengthOrInvalidFormat = 0x13,
  kBusyRepeatRequest = 0x21,
  kConditionsNotCorrect = 0x22,
  kRequestSequenceError = 0x24,
  kNoResponseFromSubnetComponent = 0x25,
  kFailurePreventsExecutionOfRequestedAction = 0x26,
  kRequestOutOfRange = 0x31,
  kSecurityAccessDenied = 0x33,
  kInvalidKey = 0x35,
  kExceedNumberOfAttempts = 0x36,
  kRequiredTimeDelayNotExpired = 0x37,
  kUploadDownloadNotAccepted = 0x70,
  kTransferDataSuspended = 0x71,
  kGeneralProgrammingFailure = 0x72,
  kWrongBlockSequenceCounter = 0x73,
  kRequestCorrectlyReceived_responsePending = 0x78,
  kSubfunctionNotSupportedInActiveSession = 0x7E,
  kServiceNotSupportedInActiveSession = 0x7F
};

} /* namespace connection */
} /* namespace dcm */
} /* namespace diag */
} /* namespace ara */

#endif  // LIB_LIBDMCOMMON_INCLUDE_DCM_CONNECTION_UDS_ERROR_CODE_H_
