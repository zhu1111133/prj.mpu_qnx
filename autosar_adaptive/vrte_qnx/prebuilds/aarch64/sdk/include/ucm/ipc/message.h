//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2024 by ETAS GmbH. All rights reserved.
//
// This file is property of ETAS GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//==============================================================================

/// @file         exm/ucm/ipc/exm_message.h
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
    // coverity[autosar_cpp14_a0_1_1_violation:FALSE] #49860: The value assigned to this variable is used.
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

    enum class Result : unsigned  ///< Result pass or fail
    {
        kSuccess,
        kFailure
    };

    /// @brief Converts update action value to string
    /// @param[in] act Reference to Action enum type
    /// @return string of the update action
    static const char* action_cstr(const Action act) noexcept;

    /// @brief Converts update context value to string
    /// @param[in] upd Reference to UpdateContext enum type
    /// @return string of the update context
    static const char* update_context_cstr(const UpdateContext upd) noexcept;

    /// @brief Converts Result value to string
    /// @param[in] res     Referenace to Result enum type
    /// @return string of the Result
    static const char* result_cstr(const Result res) noexcept;

    /// @brief EXM Message constructor
    /// @param[in] ref    Referenace to UCM IPC message format structure.
    explicit Message() noexcept        = default;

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
