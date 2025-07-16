// --------------------------------------------------------------------------
// |              _    _ _______     .----.      _____         _____        |
// |         /\  | |  | |__   __|  .  ____ .    / ____|  /\   |  __ \       |
// |        /  \ | |  | |  | |    .  / __ \ .  | (___   /  \  | |__) |      |
// |       / /\ \| |  | |  | |   .  / / / / v   \___ \ / /\ \ |  _  /       |
// |      / /__\ \ |__| |  | |   . / /_/ /  .   ____) / /__\ \| | \ \       |
// |     /________\____/   |_|   ^ \____/  .   |_____/________\_|  \_\      |
// |                              . _ _  .                                  |
// --------------------------------------------------------------------------
//
// All Rights Reserved.
// Any use of this source code is subject to a license agreement with the
// AUTOSAR development cooperation.
// More information is available at www.autosar.org.
//
// Disclaimer
//
// This work (specification and/or software implementation) and the material
// contained in it, as released by AUTOSAR, is for the purpose of information
// only. AUTOSAR and the companies that have contributed to it shall not be
// liable for any use of the work.
//
// The material contained in this work is protected by copyright and other
// types of intellectual property rights. The commercial exploitation of the
// material contained in this work requires a license to such intellectual
// property rights.
//
// This work may be utilized or reproduced without any modification, in any
// form or by any means, for informational purposes only. For any other
// purpose, no part of the work may be utilized or reproduced, in any form
// or by any means, without permission in writing from the publisher.
//
// The work has been developed for automotive applications only. It has
// neither been developed, nor tested for non-automotive applications.
//
// The word AUTOSAR and the AUTOSAR logo are registered trademarks.
// --------------------------------------------------------------------------

/// @file
/// @brief Adaptive Autosar Crypto Stack. Cryptographic API. Extension Service interface definition.

#ifndef CRYPTO_API_LIBS_SRC_CRYPTO_API_INCLUDE_SERVICE_IMPL_HPP_
#define CRYPTO_API_LIBS_SRC_CRYPTO_API_INCLUDE_SERVICE_IMPL_HPP_

#include "ServiceData.hpp"
#include "crypto_service.h"

namespace ara
{
namespace crypto
{
namespace cryp
{
class CryptoServiceImpl : public CryptoService
{
public:
    explicit CryptoServiceImpl(ara::crypto::cryp::CryptoPrimitiveId::AlgId iAlgId);

    std::size_t GetMaxInputSize(bool suppressPadding = false) const noexcept override;
    std::size_t GetMaxOutputSize(bool suppressPadding = false) const noexcept override;
    std::size_t GetBlockSize() const noexcept override;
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

#endif /* CRYPTO_API_LIBS_SRC_CRYPTO_API_INCLUDE_SERVICE_IMPL_HPP_ */
