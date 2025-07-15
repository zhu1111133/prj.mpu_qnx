//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2024 by ETAS GmbH. All rights reserved.
//
// This file is property of ETAS GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//==============================================================================

/// @file         tests/VRTE_UT/stdmocks/ucm/ipc/message/ucm/ipc/message.h
/// @brief
/// @copyright    ETAS GmbH 2024
/// @author       Arthur Pichlkostner
/// @version
/// @remarks

#ifndef UCM_AAP_IPC__EXM_UCM_IPC__MESSAGE__H_
#define UCM_AAP_IPC__EXM_UCM_IPC__MESSAGE__H_

#include <cstddef>
#include <cstdint>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

/// @addtogroup bosch_vrte_ucm_ipc
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace ipc {

/// @brief IPC message implementation
class alignas(8) Message final
{
public:
    static constexpr size_t UCM_MSG_DATA_SIZE = 256U;

    enum class Action : uint32_t  ///< Update action
    {
        kUpdate,
        kInstall,
        kRemove,
        kFailure
    };

    enum class UpdateContext : uint32_t  ///< Update context
    {
        kActivate,
        kRollback
    };

    /// @brief Converts update action value to string
    /// @param[in] act     Referenace to Action enum type
    /// @return string of the update action
    static const char* action_cstr(const Action act) noexcept
    {
        const char* action;
        switch (act) {
            case Action::kUpdate:
                action = "update";
                break;
            case Action::kInstall:
                action = "install";
                break;
            case Action::kRemove:
                action = "remove";
                break;
            case Action::kFailure:
                action = "failure";
                break;
            default:
                action = "unknown";
                break;
        }
        return action;
    }

    enum class Result : unsigned  ///< Result pass or fail
    {
        kSuccess,
        kFailure
    };

    /// @brief Converts Result value to string
    /// @param[in] res     Referenace to Result enum type
    /// @return string of the Result
    static const char* result_cstr(const Result res) noexcept
    {
        const char* result;
        switch (res) {
            case Result::kSuccess:
                result = "success";
                break;
            case Result::kFailure:
                result = "failure";
                break;
            default:
                result = "unknown";
                break;
        }
        return result;
    }

    /// @brief EXM Message constructor
    /// @param[in] ref    Referenace to UCM IPC message format structure.
    explicit Message() noexcept {}

    /// @brief move
    Message(Message&&)                 = delete;
    Message& operator=(Message&&)      = delete;
    /// @brief copy
    Message(Message const&)            = default;
    Message& operator=(Message const&) = default;

    ~Message()                         = default;

    Action action{};
    UpdateContext update_context{};
    Result result{};
    char data[UCM_MSG_DATA_SIZE]{};
};

}  // namespace ipc
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCM_AAP_IPC__EXM_UCM_IPC__MESSAGE__H_
