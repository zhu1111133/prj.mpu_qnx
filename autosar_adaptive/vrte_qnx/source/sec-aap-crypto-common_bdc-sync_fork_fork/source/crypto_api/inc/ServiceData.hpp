/// @copyright 2019 DENSO CORPORATION. All rights reserved.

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

    /// @brief Set the key length
    void setKeyLength(const std ::size_t iValue)
    {
        m_KeyLength = iValue;
    }
    /// @brief Get the key length
    std ::size_t getKeyLength() const
    {
        return m_KeyLength;
    }

    /// @brief Set minimum supported key length in bits
    void setMinKeyBitLength(const std ::size_t iValue)
    {
        m_MinKeyBitLength = iValue;
    }
    /// @brief Get minimum supported key length in bits
    std ::size_t getMinKeyBitLength() const
    {
        return m_MinKeyBitLength;
    }

    /// @brief Set maximum supported key length in bits
    void setMaxKeyBitLength(const std ::size_t iValue)
    {
        m_MaxKeyBitLength = iValue;
    }
    /// @brief Get maximum supported key length in bits
    std ::size_t getMaxKeyBitLength() const
    {
        return m_MaxKeyBitLength;
    }

    /// @brief Set the allowed usage flag
    void setAllowedFlags(const AllowedUsageFlags iValue)
    {
        m_AllowedFlags = iValue;
    }
    /// @brief Get the allowed usage flag
    AllowedUsageFlags getAllowedFlags() const
    {
        return m_AllowedFlags;
    }

    /// @brief Set the COUID of the key deployed to the context. If no key was set to the context
    /// yet then an empty COUID (Nil) is set.
    void setActualKeyCOUID(const CryptoObjectUid& iValue)
    {
        m_ActualKeyCOUID = iValue;
    }
    /// @brief Get the COUID of the key deployed to the context. If no key was set to the context
    /// yet then an empty COUID (Nil) is returned.
    const CryptoObjectUid& getActualKeyCOUID() const
    {
        return m_ActualKeyCOUID;
    }

    /// @brief Check if a key has been set to this context.
    bool isKeyAvailable() const
    {
        return m_KeyAvailable;
    }
    /// @brief Set the availability of the key. Set FALSE if no key has been set
    void setKeyAvailable(const bool iValue)
    {
        m_KeyAvailable = iValue;
    }

    // Block service

    /// @brief Set the IV size
    void setIvSize(const std ::size_t iValue)
    {
        m_IvSize = iValue;
    }
    /// @brief Get the IV size
    std ::size_t getIvSize() const
    {
        return m_IvSize;
    }

    /// @brief Set the IV length
    void setActualIvBitLength(const std ::size_t iValue)
    {
        m_ActualIvBitLength = iValue;
    }
    /// @brief Get the IV length
    std ::size_t getActualIvBitLength() const
    {
        return m_ActualIvBitLength;
    }

    // Block & Crypto service

    /// @brief Set the block size
    void setBlockSize(const std ::size_t iValue)
    {
        m_BlockSize = iValue;
    }
    /// @brief Get the block size
    std ::size_t getBlockSize() const
    {
        return m_BlockSize;
    }

    // Crypto service

    /// @brief Set maximum possible size of the input data block.
    void setMaxInputSize(const std ::size_t iValue)
    {
        m_MaxInputSize = iValue;
    }
    /// @brief Get maximum possible size of the input data block.
    std ::size_t getMaxInputSize() const
    {
        return m_MaxInputSize;
    }

    /// @brief Set maximum possible size of the output data block.
    void setMaxOutputSize(const std ::size_t iValue)
    {
        m_MaxOutputSize = iValue;
    }
    /// @brief Get maximum possible size of the output data block.
    std ::size_t getMaxOutputSize() const
    {
        return m_MaxOutputSize;
    }

    // Signature service

    /// @brief Set the required hash size
    void setRequiredHashSize(const std ::size_t iValue)
    {
        m_RequiredHashSize = iValue;
    }
    /// @brief Get the required hash size
    std ::size_t getRequiredHashSize() const
    {
        return m_RequiredHashSize;
    }

    /// @brief Set the required hash algId
    void setRequiredHashAlgId(const cryp ::CryptoPrimitiveId ::AlgId iValue)
    {
        m_RequiredHashAlgId = iValue;
    }
    /// @brief Get the required hash algId
    cryp ::CryptoPrimitiveId ::AlgId getRequiredHashAlgId() const
    {
        return m_RequiredHashAlgId;
    }

    /// @brief Set the signature size
    void setSignatureSize(const std ::size_t iValue)
    {
        m_SignatureSize = iValue;
    }
    /// @brief Get the signature size
    std ::size_t getSignatureSize() const
    {
        return m_SignatureSize;
    }

    // Digest service

    /// @brief Set the digest size
    void setDigestSize(const std ::size_t iValue)
    {
        m_DigestSize = iValue;
    }
    /// @brief Get the digest size
    std ::size_t getDigestSize() const
    {
        return m_DigestSize;
    }

    /// @brief Verify the state isStarted, if the context is initialized for a new data stream
    /// processing or generation.
    bool isStarted() const
    {
        return m_Started;
    }
    /// @brief Set the state as started or not
    void setStarted(const bool iValue)
    {
        m_Started = iValue;
    }

    /// @brief Verify the state isUpdated: the digest calculation context is updated by a new part
    /// of the message.
    bool isUpdated() const
    {
        return m_Updated;
    }
    /// @brief Set the state as updated or not
    void setUpdated(const bool iValue)
    {
        m_Updated = iValue;
    }

    /// @brief Verify the state isFinished : the digest calculation is finished
    bool isFinished() const
    {
        return m_Finished;
    }
    /// @brief Set the state as finished or not
    void setFinished(const bool iValue)
    {
        m_Finished = iValue;
    }

    // Common service members

    /// @brief Set the algId
    void setAlgId(const cryp ::CryptoPrimitiveId ::AlgId iValue)
    {
        m_AlgId = iValue;
    }
    /// @brief Get the algId
    cryp ::CryptoPrimitiveId ::AlgId getAlgId() const
    {
        return m_AlgId;
    }

    /// @brief Set the context ID
    void setCtxId(const std ::uint32_t iValue)
    {
        m_CtxId = iValue;
    }
    /// @brief Get the context ID
    std::uint32_t getCtxId() const
    {
        return m_CtxId;
    }

    CryptoTransform GetTransform() const
    {
        return mTransform;
    }

    void SetTransform(CryptoTransform transform)
    {
        mTransform = transform;
    }

private:
    /// @brief the key length
    std ::size_t m_KeyLength{0U};
    /// @brief the minimum supported key length in bits
    std ::size_t m_MinKeyBitLength{0U};
    /// @brief the maximum supported key length in bits
    std ::size_t m_MaxKeyBitLength{0U};
    /// @brief the allowed usage scope of the target key
    AllowedUsageFlags m_AllowedFlags{kAllowPrototypedOnly};
    /// @brief the key's COIdentifier, which includes the object's type and UID
    CryptoObjectUid m_ActualKeyCOUID{};
    /// @brief verify if key is set
    bool m_KeyAvailable{false};
    /// @brief the size of the IV
    std ::size_t m_IvSize{0U};
    /// @brief the legth of the IV in bits
    std ::size_t m_ActualIvBitLength{0U};
    /// @brief the block size
    std ::size_t m_BlockSize{0U};
    /// @brief  the maximum possible size of the input data block
    std ::size_t m_MaxInputSize{0U};
    /// @brief the  maximum possible size of the output data block
    std ::size_t m_MaxOutputSize{0U};
    /// @brief the required hash size
    std ::size_t m_RequiredHashSize{0U};
    /// @brief the required hash crypto algorithm identifier
    cryp ::CryptoPrimitiveId ::AlgId m_RequiredHashAlgId{0U};
    /// @brief  the signature size
    std ::size_t m_SignatureSize{0U};
    /// @brief the digest size
    std ::size_t m_DigestSize{0U};
    /// @brief the current status of the stream processing: started or no
    bool m_Started{false};
    /// @brief the current status of the stream processing: updated or no
    bool m_Updated{false};
    /// @brief the current status of the stream processing: finished or no
    bool m_Finished{false};
    /// @brief identifier of the target crypto algorithm
    cryp ::CryptoPrimitiveId ::AlgId m_AlgId{0U};
    /// @brief the context ID
    std ::uint32_t m_CtxId{0U};
    /// @brief CryptoTransform
    CryptoTransform mTransform{};
};

} // namespace cryp
} // namespace crypto
} // namespace ara

#endif /* CRYPTO_API_LIBS_SRC_CRYPTO_API_INCLUDE_SERVICEDATA_HPP_ */
