/*
 * ExtensionServiceImpl.hpp
 *
 *  Created on: Aug 2, 2019
 *      Author: silvi
 */

#ifndef CRYPTO_API_LIBS_SRC_CRYPTO_API_INCLUDE_EXTENSIONSERVICEIMPL_HPP_
#define CRYPTO_API_LIBS_SRC_CRYPTO_API_INCLUDE_EXTENSIONSERVICEIMPL_HPP_

#include "ServiceData.hpp"
#include "extension_service.h"

namespace ara
{
namespace crypto
{
namespace cryp
{
class ExtensionServiceImpl : public ExtensionService
{
public:
    explicit ExtensionServiceImpl(CryptoPrimitiveId::AlgId iAlgId) noexcept;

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

private:
    ServiceData m_ServiceData;
};

} // namespace cryp
} // namespace crypto
} // namespace ara

#endif /* CRYPTO_API_LIBS_SRC_CRYPTO_API_INCLUDE_EXTENSIONSERVICEIMPL_HPP_ */
