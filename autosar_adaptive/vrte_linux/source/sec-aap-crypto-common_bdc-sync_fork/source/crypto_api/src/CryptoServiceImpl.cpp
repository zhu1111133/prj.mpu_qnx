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
/// @brief Adaptive Autosar Crypto Stack. Cryptographic API. Extension Service interface
/// definition.

#include "CryptoServiceImpl.hpp"

namespace ara
{
namespace crypto
{
namespace cryp
{
CryptoServiceImpl::CryptoServiceImpl(ara::crypto::cryp::CryptoPrimitiveId::AlgId iAlgId):
    CryptoService(),
    m_ServiceData()
{
    m_ServiceData.setAlgId(iAlgId);
}

std::size_t CryptoServiceImpl::GetMaxInputSize(bool suppressPadding) const noexcept
{
    static_cast<void>(
        suppressPadding); // static_cast added to avoid SCA warnings (unused_parameter_virtual)
    return m_ServiceData.getMaxInputSize();
}

std::size_t CryptoServiceImpl::GetMaxOutputSize(bool suppressPadding) const noexcept
{
    static_cast<void>(
        suppressPadding); // static_cast added to avoid SCA warnings (unused_parameter_virtual)
    return m_ServiceData.getMaxOutputSize();
}

std::size_t CryptoServiceImpl::GetBlockSize() const noexcept
{
    return m_ServiceData.getBlockSize();
}

bool CryptoServiceImpl::IsKeyBitLengthSupported(std::size_t keyBitLength) const noexcept
{
    return (m_ServiceData.getMinKeyBitLength() <= keyBitLength) &&
           (keyBitLength <= m_ServiceData.getMaxKeyBitLength());
}

std::size_t CryptoServiceImpl::GetMinKeyBitLength() const noexcept
{
    return m_ServiceData.getMinKeyBitLength();
}

std::size_t CryptoServiceImpl::GetMaxKeyBitLength() const noexcept
{
    return m_ServiceData.getMaxKeyBitLength();
}

std::size_t CryptoServiceImpl::GetActualKeyBitLength() const noexcept
{
    return m_ServiceData.getKeyLength();
}

AllowedUsageFlags CryptoServiceImpl::GetAllowedUsage() const noexcept
{
    return m_ServiceData.getAllowedFlags();
}

CryptoObjectUid CryptoServiceImpl::GetActualKeyCOUID() const noexcept
{
    return m_ServiceData.getActualKeyCOUID();
}

bool CryptoServiceImpl::IsKeyAvailable() const noexcept
{
    return m_ServiceData.isKeyAvailable();
}

} // namespace cryp
} // namespace crypto
} // namespace ara
