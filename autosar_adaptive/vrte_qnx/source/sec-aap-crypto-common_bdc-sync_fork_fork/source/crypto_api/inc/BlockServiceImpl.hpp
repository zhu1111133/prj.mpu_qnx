/// @copyright 2019 DENSO CORPORATION. All rights reserved.

#ifndef CRYPTO_API_LIBS_SRC_CRYPTO_API_INCLUDE_BLOCKSERVICEIMPL_HPP_
#define CRYPTO_API_LIBS_SRC_CRYPTO_API_INCLUDE_BLOCKSERVICEIMPL_HPP_

#include "ServiceData.hpp"
#include "block_service.h"

namespace ara
{
namespace crypto
{
namespace cryp
{
/// see parent BlockService interface
class BlockServiceImpl : public BlockService
{
public:
    /// Constructor explicit
    explicit BlockServiceImpl(CryptoPrimitiveId::AlgId iAlgId) noexcept;

    /// see parent BlockService::GetIvSize
    std::size_t GetIvSize() const noexcept override;
    /// see parent BlockService::GetBlockSize
    std::size_t GetBlockSize() const noexcept override;
    /// see parent BlockService::IsValidIvSize
    bool IsValidIvSize(std::size_t ivSize) const noexcept override;
    /// see parent BlockService::GetActualIvBitLength
    std::size_t GetActualIvBitLength(core::Optional<CryptoObjectUid> ivUid) const noexcept override;
    /// see parent ExtensionService::IsKeyBitLengthSupported
    bool IsKeyBitLengthSupported(std::size_t keyBitLength) const noexcept override;
    /// see parent ExtensionService::GetMinKeyBitLength
    std::size_t GetMinKeyBitLength() const noexcept override;
    /// see parent ExtensionService::GetMaxKeyBitLength
    std::size_t GetMaxKeyBitLength() const noexcept override;
    /// see parent ExtensionService::GetActualKeyBitLength
    std::size_t GetActualKeyBitLength() const noexcept override;
    /// see parent ExtensionService::GetAllowedUsage
    AllowedUsageFlags GetAllowedUsage() const noexcept override;
    /// see parent ExtensionService::GetActualKeyCOUID
    CryptoObjectUid GetActualKeyCOUID() const noexcept override;
    /// see parent ExtensionService::IsKeyAvailable
    bool IsKeyAvailable() const noexcept override;

    /// @brief Getter for ServiceData
    ServiceData& getServiceData() const
    {
        return m_ServiceData;
    }

    /// @brief Custom new
    static void* operator new(std::size_t count) noexcept;
    /// @brief Custom delete
    static void operator delete(void* ptr) noexcept;

public:
    /// @brief Data about if bytewise mood is on or off
    bool IsBytewiseMode{false};
    /// @brief Data about if bytewise mood is on or off
    bool IsSeekableMode{false};
    /// @brief Data about if IV is needed or not
    bool IsIVNeeded{false};
    /// @brief Data about algId has padding
    bool HasPadding{false};

    /// @brief Getter for the current seek offset
    std::int64_t CurrentSeekOffset() const
    {
        return m_CurrentSeekOffset;
    }

    /// @brief Verify if the offset operates between boundaries
    core::Result<void> CheckSeekOffsetBoundary(std::int64_t offset, bool fromBegin) const noexcept;
    /// @brief Update the current seek offset
    core::Result<void> UpdateCurrentSeekOffset(std::int64_t offset, bool fromBegin)
    {
        // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
        auto err = CheckSeekOffsetBoundary(offset, fromBegin);
        if (!err)
        {
            return err;
        }

        if (fromBegin)
        {
            m_CurrentSeekOffset = offset;
        }
        else
        {
            // clang-format off
            // coverity[autosar_cpp14_a4_7_1_violation:FALSE] -> False positive - overflow not possible since is checked in ErrorHandlerStreamCipher::ValidateSeek - PWI #63944
            m_CurrentSeekOffset += offset;
            // clang-format on
        }

        return {};
    }

    /// @brief Reset the current seek offset
    void ResetCurrentSeekOffset()
    {
        m_CurrentSeekOffset = 0;
    }

    /// @brief Verify if ProcessBytesCalled is true or false
    bool ProcessBytesCalled() const
    {
        return mProcessBytesCalled;
    }

    /// @brief Setter for mProcessBytesCalled
    void SetProcessBytesCalled(bool v)
    {
        mProcessBytesCalled = v;
    }

private:
    /// @brief initialize the fields in BlockServiceImpl
    void init(CryptoAlgId algId);

    /// @brief track current seek offset so we can tell if given offset is bellow boundary
    std::int64_t m_CurrentSeekOffset{0};

    /// @brief variable used to set and get ProcessBytesCalled
    bool mProcessBytesCalled{false};

    /// @brief variable used to get basic information from service
    mutable ServiceData m_ServiceData;
};

} // namespace cryp
} // namespace crypto
} // namespace ara

#endif /* CRYPTO_API_LIBS_SRC_CRYPTO_API_INCLUDE_BLOCKSERVICEIMPL_HPP_ */
