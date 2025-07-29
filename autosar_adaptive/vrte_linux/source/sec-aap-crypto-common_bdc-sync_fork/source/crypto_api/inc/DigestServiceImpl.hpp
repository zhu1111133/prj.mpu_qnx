/*
 * DigestServiceImpl.hpp
 *
 *  Created on: Jul 24, 2019
 *      Author: silvi
 */

#ifndef CRYPTOAPI_SERVICE_AND_LIB_LIBS_SRC_CRYPTO_API_INCLUDE_DIGESTSERVICEIMPL_HPP_
#define CRYPTOAPI_SERVICE_AND_LIB_LIBS_SRC_CRYPTO_API_INCLUDE_DIGESTSERVICEIMPL_HPP_

#include "AdaptiveCryptoUtils.hpp"
#include "AlgIdFuncs.hpp"
#include "CryptoHandlerCommon.hpp"
#include "CryptoHandlerIf.hpp"
#include "ServiceData.hpp"
#include "digest_service.h"
#include <memory>

namespace ara
{
namespace crypto
{
namespace cryp
{
class DigestServiceImpl : public DigestService
{
public:
    explicit DigestServiceImpl(CryptoPrimitiveId::AlgId iAlgId) noexcept;

    std::size_t GetDigestSize() const noexcept override;
    core::Result<bool> Compare(ReadOnlyMemRegion expected,
                               std::size_t offset = 0U) const noexcept override;
    bool IsStarted() const noexcept override;
    bool IsFinished() const noexcept override;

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

    void SetHandler(const std::shared_ptr<CryptoHandlerIf>& handler);

    ServiceData& getServiceData()
    {
        return m_ServiceData;
    }

public:
    bool IsIVNeeded{false};

private:
    std::shared_ptr<CryptoHandlerIf> m_handler{}; // TODO(aburdulescu): not thread safe

    void init(CryptoAlgId algId);

    ServiceData m_ServiceData;
};

} // namespace cryp
} // namespace crypto
} // namespace ara

#endif /* CRYPTOAPI_SERVICE_AND_LIB_LIBS_SRC_CRYPTO_API_INCLUDE_DIGESTSERVICEIMPL_HPP_ \
        */
