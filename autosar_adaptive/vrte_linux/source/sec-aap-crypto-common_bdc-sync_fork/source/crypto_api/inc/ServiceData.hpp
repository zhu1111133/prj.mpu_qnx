/*
 * ServiceData.hpp
 *
 *  Created on: Aug 2, 2019
 *      Author: silvi
 */

#ifndef CRYPTO_API_LIBS_SRC_CRYPTO_API_INCLUDE_SERVICEDATA_HPP_
#define CRYPTO_API_LIBS_SRC_CRYPTO_API_INCLUDE_SERVICEDATA_HPP_

#include "AdaptiveCryptoUtils.hpp"
#include "ara/crypto/common/base_id_types.h"
#include "ara/crypto/common/crypto_object_uid.h"
#include "ara/crypto/cryp/cryobj/crypto_primitive_id.h"

namespace ara
{
namespace crypto
{
namespace cryp
{
class ServiceData
{
public:
    // Extension Service

    void setKeyLength(const std ::size_t iValue)
    {
        m_KeyLength = iValue;
    }
    std ::size_t getKeyLength() const
    {
        return m_KeyLength;
    }

    void setMinKeyBitLength(const std ::size_t iValue)
    {
        m_MinKeyBitLength = iValue;
    }
    std ::size_t getMinKeyBitLength() const
    {
        return m_MinKeyBitLength;
    }

    void setMaxKeyBitLength(const std ::size_t iValue)
    {
        m_MaxKeyBitLength = iValue;
    }
    std ::size_t getMaxKeyBitLength() const
    {
        return m_MaxKeyBitLength;
    }

    void setAllowedFlags(const AllowedUsageFlags iValue)
    {
        m_AllowedFlags = iValue;
    }
    AllowedUsageFlags getAllowedFlags() const
    {
        return m_AllowedFlags;
    }

    void setActualKeyCOUID(const CryptoObjectUid& iValue)
    {
        m_ActualKeyCOUID = iValue;
    }
    const CryptoObjectUid& getActualKeyCOUID() const
    {
        return m_ActualKeyCOUID;
    }

    bool isKeyAvailable() const
    {
        return m_KeyAvailable;
    }
    void setKeyAvailable(const bool iValue)
    {
        m_KeyAvailable = iValue;
    }

    // Block service

    void setIvSize(const std ::size_t iValue)
    {
        m_IvSize = iValue;
    }
    std ::size_t getIvSize() const
    {
        return m_IvSize;
    }

    void setActualIvBitLength(const std ::size_t iValue)
    {
        m_ActualIvBitLength = iValue;
    }
    std ::size_t getActualIvBitLength() const
    {
        return m_ActualIvBitLength;
    }

    // Block & Crypto service

    void setBlockSize(const std ::size_t iValue)
    {
        m_BlockSize = iValue;
    }
    std ::size_t getBlockSize() const
    {
        return m_BlockSize;
    }

    // Crypto service

    void setMaxInputSize(const std ::size_t iValue)
    {
        m_MaxInputSize = iValue;
    }
    std ::size_t getMaxInputSize() const
    {
        return m_MaxInputSize;
    }

    void setMaxOutputSize(const std ::size_t iValue)
    {
        m_MaxOutputSize = iValue;
    }
    std ::size_t getMaxOutputSize() const
    {
        return m_MaxOutputSize;
    }

    // Signature service

    void setRequiredHashSize(const std ::size_t iValue)
    {
        m_RequiredHashSize = iValue;
    }
    std ::size_t getRequiredHashSize() const
    {
        return m_RequiredHashSize;
    }

    void setRequiredHashAlgId(const cryp ::CryptoPrimitiveId ::AlgId iValue)
    {
        m_RequiredHashAlgId = iValue;
    }
    cryp ::CryptoPrimitiveId ::AlgId getRequiredHashAlgId() const
    {
        return m_RequiredHashAlgId;
    }

    void setSignatureSize(const std ::size_t iValue)
    {
        m_SignatureSize = iValue;
    }
    std ::size_t getSignatureSize() const
    {
        return m_SignatureSize;
    }

    // Digest service

    void setDigestSize(const std ::size_t iValue)
    {
        m_DigestSize = iValue;
    }
    std ::size_t getDigestSize() const
    {
        return m_DigestSize;
    }

    bool isStarted() const
    {
        return m_Started;
    }
    void setStarted(const bool iValue)
    {
        m_Started = iValue;
    }

    bool isUpdated() const
    {
        return m_Updated;
    }
    void setUpdated(const bool iValue)
    {
        m_Updated = iValue;
    }

    bool isFinished() const
    {
        return m_Finished;
    }
    void setFinished(const bool iValue)
    {
        m_Finished = iValue;
    }

    // Common service members

    void setAlgId(const cryp ::CryptoPrimitiveId ::AlgId iValue)
    {
        m_AlgId = iValue;
    }
    cryp ::CryptoPrimitiveId ::AlgId getAlgId() const
    {
        return m_AlgId;
    }

    void setCtxId(const std ::uint32_t iValue)
    {
        m_CtxId = iValue;
    }
    std ::uint32_t getCtxId() const
    {
        return m_CtxId;
    }

private:
    std ::size_t m_KeyLength{0U};
    std ::size_t m_MinKeyBitLength{0U};
    std ::size_t m_MaxKeyBitLength{0U};
    AllowedUsageFlags m_AllowedFlags{kAllowPrototypedOnly};
    CryptoObjectUid m_ActualKeyCOUID{};
    bool m_KeyAvailable{false};
    std ::size_t m_IvSize{0U};
    std ::size_t m_ActualIvBitLength{0U};
    std ::size_t m_BlockSize{0U};
    std ::size_t m_MaxInputSize{0U};
    std ::size_t m_MaxOutputSize{0U};
    std ::size_t m_RequiredHashSize{0U};
    cryp ::CryptoPrimitiveId ::AlgId m_RequiredHashAlgId{0U};
    std ::size_t m_SignatureSize{0U};
    std ::size_t m_DigestSize{0U};
    bool m_Started{false};
    bool m_Updated{false};
    bool m_Finished{false};
    cryp ::CryptoPrimitiveId ::AlgId m_AlgId{0U};
    std ::uint32_t m_CtxId{0U};
};

} // namespace cryp
} // namespace crypto
} // namespace ara

#endif /* CRYPTO_API_LIBS_SRC_CRYPTO_API_INCLUDE_SERVICEDATA_HPP_ */
