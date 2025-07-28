//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH and ETAS GmbH.
// Any unauthorized copy, use or distribution is an offensive act
// against international law and may be prosecuted under federal law.
// Its content is company confidential.
//==============================================================================

/// @file         ucm/lib/err/ara_error_codes.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2023
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCMS_PLATFORM__UCM_LIB_ERR__ARA_ERROR_CODES_H_
#define UCMS_PLATFORM__UCM_LIB_ERR__ARA_ERROR_CODES_H_

#include "ucm/lib/err/types.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace err {

enum class ARACode : value_type
{
    Ok,
    InsufficientMemory,
    IncorrectBlock,
    IncorrectSize,
    InvalidTransferId,
    OperationNotPermitted,
    InsufficientData,
    PackageInconsistent,
    AuthenticationFailed,
    OldVersion,
    GeneralReject,
    GeneralMemoryError,
    ServiceBusy,
    NothingToRevert,
    NotAbleToRevertPackages,
    CancelFailed,
    NothingToRollback,
    NotAbleToRollback,
    PreActivationFailed,
    ErrorNoValidProcessing,
    MissingDependencies,
    ProcessSwPackageCancelled,
    ProcessedSoftwarePackageInconsistent,
    IncompatiblePackageVersion,
    BlockInconsistent,
    TransferInterrupted,
    IncompatibleDelta,
    IncorrectBlockSize,
    InvalidChecksumDescription,
    InvalidPackageManifest,
    SoftwareClusterMissing,
    UnexpectedPackage,
    RequestedPackage,
    UpdateSessionRejected,
    VerificationFailed,
    NewCampaignDisabled,
    BusyWithCampaign,
    TransferFailed,
    ArchiveExtractionFailed,
    STM_EXT_Failure,
    STM_EXT_Pending,
    STM_EXT_Timeout,
    STM_EXT_Service,
    STM_EXT_Missing,
    STM_EXT_Working,
    STM_EXT_Mismatch,
    STM_EXT_Internal,
    STM_EXT_External,
    STM_EXT_InvalidState,
    STM_EXT_Duplicate,
    STM_INT_Invalid,
    STM_INT_Failed,
    STM_INT_Delay,
    STM_INT_Rejected,
    STM_INT_VerifyFailed,
    STM_INT_PrepareFailed,
    STM_INT_RollbackFailed,
    STM_INT_NotAllowedMultipleUpdateSessions,
};

}  // namespace err
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCMS_PLATFORM__UCM_LIB_ERR__ARA_ERROR_CODES_H_
