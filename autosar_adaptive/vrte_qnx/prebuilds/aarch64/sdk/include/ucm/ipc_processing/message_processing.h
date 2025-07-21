//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2025 by ETAS GmbH. All rights reserved.
//
// This file is property of ETAS GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//==============================================================================

/// @file         ucm/ipc_processing/message_processing.h
/// @brief
/// @copyright    ETAS GmbH 2025
/// @author       Arthur Pichlkostner
/// @version
/// @remarks

#ifndef UCMS_IPC__UCM_IPC__MESSAGE_PROCESSING__H_
#define UCMS_IPC__UCM_IPC__MESSAGE_PROCESSING__H_

#include <cstddef>
#include <cstdint>
#include <cstring>
#include "ara/core/variant.h"
#include "ucm/ipc_processing/lib/fun/string_view.h"
#include "ucm/ipc_processing/processing_types.h"

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

/// @addtogroup bosch_vrte_ucm_ipc
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace ipc_processing {

/// @brief IPC message implementation
class alignas(8) MessageProcessing final
{
public:
    /// @brief Enum for result status
    enum class Result : unsigned
    {
        kSuccess,
        kFailure
    };

    /// @brief Structure for start data processing message
    struct Msg_StartDataProcessing
    {
        DataFormat data_format;
        TransferType transfer_type;
    };

    /// @brief Empty message structure
    struct Msg_empty
    {};

    using Msg_Variant = ara::core::Variant<Msg_StartDataProcessing, Msg_empty>;

    /// @brief Converts update action value to string
    /// @param[in] act Reference to Action enum type
    /// @return string of the update action
    static const char* to_string(const Action act) noexcept;

    /// @brief Converts Result value to string
    /// @param[in] res Reference to Result enum type
    /// @return string of the Result
    static const char* to_string(const Result res) noexcept;

    /// @brief MessageProcessing constructor
    explicit MessageProcessing() noexcept : msg_variant_(Msg_empty{}) {};

    /// @brief Constructor with action
    /// @param[in] action The action to be performed
    MessageProcessing(Action action) noexcept
        : action_(action), msg_variant_(Msg_empty{})
    {}

    /// @brief Constructor with action, data format, and transfer type
    /// @param[in] action The action to be performed
    /// @param[in] data_format The data format
    /// @param[in] transfer_type The transfer type
    MessageProcessing(Action action, DataFormat data_format,
                      TransferType transfer_type) noexcept
        : action_(action)
        , msg_variant_(Msg_StartDataProcessing{data_format, transfer_type})
    {}

    /// @brief move
    MessageProcessing(MessageProcessing&&)                 = default;
    MessageProcessing& operator=(MessageProcessing&&)      = default;
    /// @brief copy
    MessageProcessing(MessageProcessing const&)            = default;
    MessageProcessing& operator=(MessageProcessing const&) = default;

    ~MessageProcessing()                                   = default;

    /// @brief Gets the action
    /// @return The action
    Action action() const noexcept { return action_; }

    /// @brief Sets the action
    /// @param[in] act The action to be set
    void action(Action act) noexcept { action_ = act; }

    /// @brief Gets the result
    /// @return The result
    Result result() const noexcept { return result_; }

    /// @brief Sets the result
    /// @param[in] res The result to be set
    void result(Result res) noexcept { result_ = res; }

    /// @brief Gets the message variant
    /// @return The message variant
    const Msg_Variant& msg_variant() const noexcept { return msg_variant_; }

    /// @brief Sets the message variant
    /// @param[in] variant The message variant to be set
    void msg_variant(Msg_Variant& variant) noexcept { msg_variant_ = variant; }

private:
    Action action_{};            ///< Action to be performed
    Result result_{};            ///< Result of the action
    Msg_Variant msg_variant_{};  ///< Message variant
};

}  // namespace ipc_processing
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCMS_IPC__UCM_IPC__MESSAGE_PROCESSING__H_
