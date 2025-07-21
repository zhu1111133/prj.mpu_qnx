//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2025 by ETAS GmbH. All rights reserved.
//
// This file is property ofETAS GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//==============================================================================

/// @file         tests/VRTE_UT/stdmocks/ucm/ipc_processing/message_data/ucm/ipc_processing/message_data.h
/// @brief
/// @copyright    ETAS GmbH 2025
/// @author       Arthur Pichlkoster
/// @version
/// @remarks

#ifndef UCMS_IPC__UCM_IPC_PROCESSING__MESSAGE_DATA__H_
#define UCMS_IPC__UCM_IPC_PROCESSING__MESSAGE_DATA__H_

#include "ucm/ipc_processing/lib/fun/span.h"
#include "ara/core/variant.h"
#include <cstring>
#include <atomic>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#include "gmock/gmock.h"
#endif

/// @addtogroup bosch_vrte_ucm_ipc
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace ipc_processing {

constexpr size_t SIZE_MESSAGE_DATA{131072U};

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Weffc++"
template <size_t DATA_SIZE>
class MessageData_Mock
{
public:
    enum class data_type : uint32_t
    {
        kPaths,
        kTransferData
    };

    struct Msg_paths
    {
        char src_[PATH_MAX];
        char dst_[PATH_MAX];

        Msg_paths(const lib::fun::string_view& src,
                  const lib::fun::string_view& dst) noexcept
        {
            size_t copy_size{std::min(src.size() + 1U, sizeof(src_))};
            std::strncpy(src_, src.data(), copy_size);
            size_t copy_size_dst{std::min(dst.size() + 1U, sizeof(dst_))};
            std::strncpy(dst_, dst.data(), copy_size_dst);
        }
    };

    struct Msg_TransferData
    {
        size_t size_{0U};                        ///< Size of the data
        std::array<uint8_t, DATA_SIZE> data_{};  ///< Data buffer

        Msg_TransferData(const lib::fun::ByteSpan& src) noexcept
        {
            if (data_.size() >= src.size()) {
                std::memcpy(data_.data(), src.data(), src.size());
                size_ = src.size();
            }
        }
    };

    using Msg_Variant = ara::core::Variant<Msg_paths, Msg_TransferData>;

    MOCK_METHOD(IPC_ErrorCode, write, (const lib::fun::ByteSpan& src),
                (noexcept));
    MOCK_METHOD(IPC_ErrorCode, transfer_start,
                (const lib::fun::string_view& src,
                 const lib::fun::string_view& dst),
                (noexcept));
    MOCK_METHOD(lib::fun::ByteSpan, data_span, (), (noexcept));
    MOCK_METHOD(lib::fun::string_view, data_dst, (), (noexcept));
    MOCK_METHOD(void, unlock, (), (noexcept));
    MOCK_METHOD(bool, lock, (), (noexcept));

    MessageData_Mock()
    {
        using ::testing::Return;
        using ::testing::ReturnRef;  // Add this line
        ON_CALL(*this, write).WillByDefault(Return(IPC_ErrorCode::kOk));
        ON_CALL(*this, transfer_start)
            .WillByDefault(Return(IPC_ErrorCode::kOk));
        ON_CALL(*this, data_span)
            .WillByDefault(
                Return(lib::fun::ByteSpan(data_.data(), data_.size())));
        ON_CALL(*this, data_dst).WillByDefault(Return(data_dst_));
        ON_CALL(*this, unlock).WillByDefault(Return());
        ON_CALL(*this, lock).WillByDefault(Return(false));
    }

private:
    std::array<uint8_t, DATA_SIZE> data_{};  ///< Data buffer
    lib::fun::string_view data_dst_;
};

#pragma GCC diagnostic pop

using MessageData_NiceMock =
    ::testing::NiceMock<MessageData_Mock<SIZE_MESSAGE_DATA>>;
using MessageData_MockPtr = std::unique_ptr<MessageData_NiceMock>;
extern MessageData_MockPtr MessageData_mock;

template <size_t DATA_SIZE>
class MessageData
{
public:
    static MessageData_MockPtr make_mock()
    {
        return std::make_unique<MessageData_NiceMock>();
    }

    static MessageData_Mock<SIZE_MESSAGE_DATA>& mock()
    {
        return *MessageData_mock;
    }

    MessageData() noexcept                           = default;

    /// @brief move
    MessageData(MessageData&&)                       = delete;
    MessageData& operator=(MessageData&&)            = delete;
    /// @brief copy
    MessageData(MessageData const& other)            = default;

    MessageData& operator=(MessageData const& other) = default;

    IPC_ErrorCode write(const lib::fun::ByteSpan& src) noexcept
    {
        return mock().write(src);
    }

    IPC_ErrorCode transfer_start(const lib::fun::string_view& src,
                                 const lib::fun::string_view& dst) noexcept
    {
        return mock().transfer_start(src, dst);
    }

    lib::fun::ByteSpan data_span() noexcept { return mock().data_span(); }

    lib::fun::string_view data_dst() noexcept { return mock().data_dst(); }

    void unlock() noexcept { mock().unlock(); }

    bool lock() noexcept { return mock().lock(); }
    static constexpr size_t max_size() noexcept { return max_size_; }

private:
    static constexpr size_t max_size_{DATA_SIZE};  ///< Size of the data
};

}  // namespace ipc_processing
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCMS_IPC__UCM_IPC_PROCESSING__MESSAGE_DATA__H_
