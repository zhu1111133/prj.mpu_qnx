//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         VRTE_UT/stdmocks/ucm/lib/fsm/types/ucm/lib/fsm/types.h
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCMS_PLATFORM__UCM_LIB_FSM__TYPES_H_
#define UCMS_PLATFORM__UCM_LIB_FSM__TYPES_H_

#include <cstdint>
#include <cstddef>

#include "ucm/mock/sequence.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace fsm {

using OpStateValue = uint8_t;

enum class OpStatusCode : uint8_t
{
    kOk,
    kInvalid,
};
// coverity[autosar_cpp14_a0_1_1_violation:FALSE] #49860: The constexpr is evaluated at compile time and used outside this unit.
constexpr std::size_t OpStatusCode_sz =
    static_cast<std::size_t>(OpStatusCode::kInvalid);

enum class SWPStateName : uint8_t
{
    kInvalid,
    kIdle,
    kUploadReady,
    kUploading,
    kUploadDone,
    kInstalling,
    kStreaming,
    kCancelling,
    kInstalled,
    kActivating,
    kActivated,
    kVerifying,
    kVerified,
    kRollingBack,
    kRolledBack,
    kCleaning,
    kFinish,
    kLastEnum
};

enum class SWPStateStep : uint8_t
{
    kNone,
    kInstalling_Authenticating,
    kInstalling_ExtractingData,
    kInstalling_ProcessingManifest,
    kInstalling_PackageProcessed,
    kInstalling_Installing,
    kInstalling_Updating,
    kInstalling_Removing,
    kLastEnum
};

struct SWPState
{
    SWPStateName st_name_{SWPStateName::kInvalid};
    SWPStateStep st_step_{SWPStateStep::kNone};
    OpStateValue op_value_{0U};
    OpStatusCode op_status_{OpStatusCode::kInvalid};
};

enum class UCMStateStep : uint8_t
{
    kInvalid,  // Invalid value
    kInitial,
    kComplete,
    kSTMResetPre,
    kSTMResetPost,
    kSTMVerifyPre,
    kSTMVerifyPost,
    kSTMRollbackPre,
    kSTMRollbackPost,
    kLastEnum
};

enum class UCMStateName : uint8_t
{
    kIdle,
    kReady,
    kProcessing,
    kActivating,
    kActivated,
    kRollingBack,
    kRolledBack,
    kCleaningUp,
    kVerifying,
    kInvalid  //do not use as state
};

// coverity[autosar_cpp14_a0_1_1_violation:FALSE] #49860: The constexpr is evaluated at compile time and used outside this unit.
constexpr std::size_t UCMStateName_sz =
    static_cast<std::size_t>(UCMStateName::kInvalid);

enum class UCMStateInput : uint8_t
{
    kTransferStart,
    kTransferData,
    kTransferExit,
    kProcessSwPackage,
    kSwPackagesProcessed,
    kNothingProcessed,
    kCancel,
    kCancelWithProcSwp,
    kActivate,
    kActivateSuccess,
    kActivateFailure,
    kVerifySuccess,
    kVerifyFailure,
    kFinish,
    kRollback,
    kRollbackSuccess,
    kRollbackFailure,
    kRevertProcessedSwPackages,
    kDeleteTransfer,
    kCleaningUpSuccess,
    kCleaningUpFailure,
    kInvalid  //do not use as command
};

// coverity[autosar_cpp14_a0_1_1_violation:FALSE] #49860: The constexpr is evaluated at compile time and used outside this unit.
constexpr std::size_t UCMStateInput_sz =
    static_cast<std::size_t>(UCMStateInput::kInvalid);

struct UCMState
{
    UCMStateName st_name_{UCMStateName::kInvalid};
    UCMStateStep st_step_{UCMStateStep::kInvalid};
    OpStateValue op_value_{0U};
    OpStatusCode op_status_{OpStatusCode::kInvalid};
};

enum class TransferStateName : uint8_t
{
    kTransferAtagPreamble,
    kTransferAtagFixed,
    kTransferAtagFloat,
    kTransferBITFixed,
    kTransferBITFloat,
    kTransferManifestFixed,
    kTransferManifestFloat,
    kTransferArtefacts,
    kTransferComplete,
    kInvalid
};

struct TransferState
{
    TransferStateName st_name_{TransferStateName::kInvalid};
};

inline const char* to_string(OpStatusCode) noexcept
{
    return "";
}

inline const char* to_string(SWPStateStep) noexcept
{
    return "";
}
inline const char* to_string(UCMStateStep) noexcept
{
    return "";
}

inline const char* to_string(SWPStateName) noexcept
{
    return "";
}
inline const char* to_string(UCMStateName) noexcept
{
    return "";
}
inline const char* to_string(UCMStateInput) noexcept
{
    return "";
}

inline uint32_t swpstate_make32(const SWPState&) noexcept
{
    return ucm::mock::Sequence::pop<uint32_t>();
}

inline uint32_t ucmstate_make32(const UCMState&) noexcept
{
    return ucm::mock::Sequence::pop<uint32_t>();
}

inline SWPState swpstate_parse32(uint32_t) noexcept
{
    return ucm::mock::Sequence::pop<SWPState>();
}

inline UCMState ucmstate_parse32(uint32_t) noexcept
{
    return ucm::mock::Sequence::pop<UCMState>();
}

}  // namespace fsm
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCMS_PLATFORM__UCM_LIB_FSM__TYPES_H_
