//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2025 by ETAS GmbH. All rights reserved.
//
// This file is property of ETAS GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//==============================================================================

/// @file         ucm/ipc_processing/message_data.h
/// @brief
/// @copyright    ETAS GmbH 2025
/// @author       Arthur Pichlkostner
/// @version
/// @remarks

#ifndef UCMS_IPC__UCM_IPC_PROCESSING__MESSAGE_DATA__H_
#define UCMS_IPC__UCM_IPC_PROCESSING__MESSAGE_DATA__H_

#include "ucm/ipc_processing/lib/fun/span.h"
#include "ucm/ipc_processing/lib/fun/string_view.h"
#include "ucm/ipc_processing/ipc_error.h"
#include "ara/core/variant.h"
#include <cstring>
#include <atomic>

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
/// @tparam DATA_SIZE The size of the data
template <size_t DATA_SIZE>
class alignas(8) MessageData final
{
public:
    /// @brief Enum for data type
    enum class DataType : uint32_t
    {
        kPaths,
        kTransferData
    };

    /// @brief Structure for message paths
    struct Msg_paths
    {
        char src_[PATH_MAX];
        char dst_[PATH_MAX];

        /// @brief Constructor for Msg_paths
        /// @param src The source path
        /// @param dst The destination path
        Msg_paths(const lib::fun::string_view& src,
                  const lib::fun::string_view& dst) noexcept
        {
            size_t copy_size{std::min(src.size() + 1U, sizeof(src_))};
            std::strncpy(src_, src.data(), copy_size);
            size_t copy_size_dst{std::min(dst.size() + 1U, sizeof(dst_))};
            std::strncpy(dst_, dst.data(), copy_size_dst);
        }
    };

    /// @brief Structure for message transfer data
    struct Msg_TransferData
    {
        size_t size_{0U};                        ///< Size of the data
        std::array<uint8_t, DATA_SIZE> data_{};  ///< Data buffer

        /// @brief Constructor for Msg_TransferData
        /// @param src The source data
        Msg_TransferData(const lib::fun::ByteSpan& src) noexcept
        {
            if (data_.size() >= src.size()) {
                std::memcpy(data_.data(), src.data(), src.size());
                size_ = src.size();
            }
        }
    };

    using Msg_Variant = ara::core::Variant<Msg_paths, Msg_TransferData>;

    // Constructor
    MessageData() noexcept : data_type_{}, msg_variant_{Msg_paths{"", ""}} {}

    /// @brief move
    MessageData(MessageData&&)                       = delete;
    MessageData& operator=(MessageData&&)            = delete;
    /// @brief copy
    MessageData(MessageData const& other)            = delete;
    MessageData& operator=(MessageData const& other) = delete;

    /// @brief Write data to the message using span
    /// @param src Span containing the source data
    /// @return IPC_ErrorCode The error code
    IPC_ErrorCode write(const lib::fun::ByteSpan& src) noexcept
    {
        if (src.size() > DATA_SIZE) {
            return IPC_ErrorCode::kUcmsIpcMessageTooLarge;
        }

        data_type_ = DataType::kTransferData;
        msg_variant_.template emplace<Msg_TransferData>(src);

        return IPC_ErrorCode::kOk;
    }

    /// @brief Starts the data transfer
    /// @param src The source path
    /// @param dst The destination path
    /// @return IPC_ErrorCode The error code
    IPC_ErrorCode transfer_start(const lib::fun::string_view& src,
                                 const lib::fun::string_view& dst) noexcept
    {
        if (src.size() > DATA_SIZE) {
            return IPC_ErrorCode::kUcmsIpcMessageTooLarge;
        }

        data_type_ = DataType::kPaths;
        msg_variant_.template emplace<Msg_paths>(src, dst);

        return IPC_ErrorCode::kOk;
    }

    /// @brief Gets a span of the data with size size_
    /// @return Span of the data
    lib::fun::ByteSpan data_span() const noexcept
    {
        const auto& msg = ara::core::get<Msg_TransferData>(msg_variant_);
        return lib::fun::ByteSpan(msg.data_.data(), msg.size_);
    }

    /// @brief Gets the source path
    /// @return The source path
    lib::fun::string_view data_src() const noexcept
    {
        const auto& msg = ara::core::get<Msg_paths>(msg_variant_);
        return msg.src_;
    }

    /// @brief Gets the destination path
    /// @return The destination path
    lib::fun::string_view data_dst() const noexcept
    {
        const auto& msg = ara::core::get<Msg_paths>(msg_variant_);
        return msg.dst_;
    }

    /// @brief Unlocks the data
    void unlock() noexcept { lock_.clear(std::memory_order_release); }

    /// @brief Locks the data
    /// @return true if the data was locked successfully, false otherwise
    bool lock() noexcept
    {
        return lock_.test_and_set(std::memory_order_acquire);
    }

    ~MessageData() = default;

    DataType data_type() const noexcept { return data_type_; }

    /// @brief Gets the maximum size of the data
    /// @return The maximum size of the data
    static constexpr size_t max_size() noexcept { return max_size_; }

private:
    static constexpr size_t max_size_{DATA_SIZE};  ///< Size of the data
    std::atomic_flag lock_{ATOMIC_FLAG_INIT};      ///< Lock for the data
    DataType data_type_{};
    Msg_Variant msg_variant_;  ///< Message variant
};

}  // namespace ipc_processing
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCMS_IPC__UCM_IPC_PROCESSING__MESSAGE_DATA__H_
