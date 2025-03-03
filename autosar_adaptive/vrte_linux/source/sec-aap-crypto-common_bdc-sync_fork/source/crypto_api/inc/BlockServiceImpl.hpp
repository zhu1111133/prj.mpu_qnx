/*
 * BlockServiceImpl.hpp
 *
 *  Created on: Apr 25, 2019
 *      Author: silvi
 */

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
class BlockServiceImpl : public BlockService
{
public:
    explicit BlockServiceImpl(CryptoPrimitiveId::AlgId iAlgId) noexcept;

    std::size_t GetIvSize() const noexcept override;
    std::size_t GetBlockSize() const noexcept override;
    bool IsValidIvSize(std::size_t ivSize) const noexcept override;
    std::size_t GetActualIvBitLength(core::Optional<CryptoObjectUid> ivUid) const noexcept override;
    bool IsKeyBitLengthSupported(std::size_t keyBitLength) const noexcept override;
    std::size_t GetMinKeyBitLength() const noexcept override;
    std::size_t GetMaxKeyBitLength() const noexcept override;
    std::size_t GetActualKeyBitLength() const noexcept override;
    AllowedUsageFlags GetAllowedUsage() const noexcept override;
    CryptoObjectUid GetActualKeyCOUID() const noexcept override;
    bool IsKeyAvailable() const noexcept override;

    ServiceData& getServiceData()
    {
        return m_ServiceData;
    }

public:
    bool IsBytewiseMode{false};
    bool IsSeekableMode{false};
    bool IsIVNeeded{false};
    bool HasPadding{false};

    std::int64_t CurrentSeekOffset() const
    {
        return m_CurrentSeekOffset;
    }

    void UpdateCurrentSeekOffset(std::int64_t offset)
    {
        m_CurrentSeekOffset += offset;
    }

    void ResetCurrentSeekOffset()
    {
        m_CurrentSeekOffset = 0;
    }

    bool ProcessBytesCalled() const
    {
        return mProcessBytesCalled;
    }

    void SetProcessBytesCalled(bool v)
    {
        mProcessBytesCalled = v;
    }

private:
    void init(CryptoAlgId algId);

    // track current seek offset so we can tell if given offset is bellow boundary
    std::int64_t m_CurrentSeekOffset{0};

    bool mProcessBytesCalled{false};

    ServiceData m_ServiceData;
};

} // namespace cryp
} // namespace crypto
} // namespace ara

#endif /* CRYPTO_API_LIBS_SRC_CRYPTO_API_INCLUDE_BLOCKSERVICEIMPL_HPP_ */
