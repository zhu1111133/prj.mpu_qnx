//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/lib/fsm/types.h
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCMS_PLATFORM__UCM_LIB_FSM__TYPES_H_
#define UCMS_PLATFORM__UCM_LIB_FSM__TYPES_H_

#include <cstdint>
#include <cstddef>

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
// coverity[autosar_cpp14_m3_4_1_violation:FALSE] #49231: The constexpr is evaluated at compile time and used outside this unit.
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

const char* to_string(OpStatusCode code) noexcept;

const char* to_string(SWPStateName name) noexcept;
const char* to_string(SWPStateStep step) noexcept;

const char* to_string(UCMStateName name) noexcept;
const char* to_string(UCMStateStep step) noexcept;
const char* to_string(UCMStateInput input) noexcept;

uint32_t swpstate_make32(const SWPState& values) noexcept;
uint32_t ucmstate_make32(const UCMState& values) noexcept;

SWPState swpstate_parse32(uint32_t exstate) noexcept;
UCMState ucmstate_parse32(uint32_t exstate) noexcept;

}  // namespace fsm
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCMS_PLATFORM__UCM_LIB_FSM__TYPES_H_
