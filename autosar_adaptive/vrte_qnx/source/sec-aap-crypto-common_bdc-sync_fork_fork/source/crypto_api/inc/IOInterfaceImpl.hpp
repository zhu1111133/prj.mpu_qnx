/// @copyright 2021 DENSO CORPORATION. All rights reserved.

#ifndef LIBS_SRC_CRYPTO_API_INCLUDE_IOINTERFACEIMPL_HPP_
#define LIBS_SRC_CRYPTO_API_INCLUDE_IOINTERFACEIMPL_HPP_

#include "IOInterfaceHandler.hpp"
#include "ObjectHandles.hpp"
#include "io_interface.h"

#include "AdaptiveCryptoUtils.hpp"
#include "ara/crypto/cryp/cryobj/crypto_object.h"

namespace ara
{
namespace crypto
{
/// See parent IOInterface
class IOInterfaceImpl : public IOInterface
{
public:
    /// @brief Constructor
    IOInterfaceImpl(ipc::Connection::Uptr&& conn,
                    IOIHandle ioiHandle = 0U,
                    IOIVersion ioiVersion = 0UL);

    /// @brief Destructor
    ~IOInterfaceImpl() noexcept override;

    /// See parent IOInterface
    IOInterfaceImpl(const IOInterfaceImpl&) = delete;
    /// See parent IOInterface
    IOInterfaceImpl& operator=(const IOInterfaceImpl&) = delete;
    /// See parent IOInterface
    IOInterfaceImpl(IOInterfaceImpl&&) = delete;
    /// See parent IOInterface
    IOInterfaceImpl& operator=(IOInterfaceImpl&&) = delete;

    /// See parent IOInterface::GetObjectId
    CryptoObjectUid GetObjectId() const noexcept override;
    /// See parent IOInterface::GetCryptoObjectType
    CryptoObjectType GetCryptoObjectType() const noexcept override;
    /// See parent IOInterface::GetCapacity
    std::size_t GetCapacity() const noexcept override;
    /// See parent IOInterface::GetCapacity
    bool IsVolatile() const noexcept override;
    /// See parent IOInterface::IsObjectSession
    bool IsObjectSession() const noexcept override;
    /// See parent IOInterface::IsObjectSession
    bool IsObjectExportable() const noexcept override;
    /// See parent IOInterface::GetPayloadSize
    std::size_t GetPayloadSize() const noexcept override;
    /// See parent IOInterface::GetTypeRestriction
    CryptoObjectType GetTypeRestriction() const noexcept override;
    /// See parent IOInterface::GetAllowedUsage
    AllowedUsageFlags GetAllowedUsage() const noexcept override;
    /// See parent IOInterface::IsWritable
    bool IsWritable() const noexcept override;
    /// See parent IOInterface::GetPrimitiveId
    CryptoAlgId GetPrimitiveId() const noexcept override;
    /// See parent IOInterface::IsValid
    bool IsValid() const noexcept override;

    /// @brief Update to a new version
    void UpdateVersion(IOIVersion version) const noexcept;
    /// @brief Update the crypto object identifier
    void UpdateCOIdentifier(const cryp::CryptoObject::COIdentifier& coid) const noexcept;

    /// @brief Set the crypto object identifier
    void setCOIdentifier(const cryp ::CryptoObject ::COIdentifier& iValue)
    {
        m_coid = iValue;
    }

    /// @brief Get the crypto object identifier
    const cryp ::CryptoObject ::COIdentifier& getCOIdentifier() const
    {
        return m_coid;
    }

    /// @brief Set the capacity of the underlying buffer of this IOInterface
    void setCapacity(const std ::size_t iValue)
    {
        m_capacity = iValue;
    }

    /// @brief Set the crypto object type
    void setTypeRestriction(const CryptoObjectType iValue)
    {
        m_typeRestriction = iValue;
    }

    /// @brief Set allowed usages of this context (according to the key object attributes loaded to
    /// this context). If the context is not initialized by a key object then set it on zero.
    void setAllowedUsage(const AllowedUsageFlags iValue)
    {
        m_allowedUsage = iValue;
    }

    /// @brief Set the primitive ID
    void setPrimitiveId(const CryptoAlgId iValue)
    {
        m_primitiveId = iValue;
    }

    /// @brief Set the payload size
    void setPayloadSize(const std ::size_t iValue)
    {
        m_payloadSize = iValue;
    }

    /// @brief Set to be volatile or not
    void setIsVolatile(const bool iValue)
    {
        m_isVolatile = iValue;
    }

    /// @brief Set to be writeable or not
    void setIsWriteable(const bool iValue)
    {
        m_isWriteable = iValue;
    }

    /// @brief Set the exportability attribute of the crypto object.
    ///  An exportable object must have an assigned @a COUID (see @c GetObjectId()).
    void setExportable(const bool iValue)
    {
        m_isExportable = iValue;
    }

    /// @brief Set the "session" (or "temporary") attribute of the object.
    /// A non-session object must have an assigned @a COUID (see @c GetObjectId()).
    /// Set true if the object is temporary (i.e. its life time is limited by the current
    /// session only)
    void setSession(const bool iValue)
    {
        m_isSession = iValue;
    }

    /// @brief Set the IOInterface handle ID
    void setIOIHandleId(const IOIHandle iValue)
    {
        m_ioiHandleId = iValue;
    }

    /// @brief Get the IOInterface handle ID
    IOIHandle getIOIHandleId() const
    {
        return m_ioiHandleId;
    }

    /// @brief Set the IOInterface version
    void setIOIVersion(const IOIVersion iValue)
    {
        m_ioiVersion = iValue;
    }

    /// @brief Get the IOInterface version
    IOIVersion getIOIVersion() const
    {
        return m_ioiVersion;
    }

    /// Custom new
    static void* operator new(std::size_t count) noexcept;
    /// Custom delete
    static void operator delete(void* ptr) noexcept;

private:
    /// @brief object identifier
    mutable cryp ::CryptoObject ::COIdentifier m_coid;
    /// @brief the capacity required for this IOInterface
    std ::size_t m_capacity;
    /// @brief type of object
    CryptoObjectType m_typeRestriction;
    /// @brief the allowed usage scope of the target key
    AllowedUsageFlags m_allowedUsage;
    /// @brief vendor specific binary Crypto Primitive ID
    CryptoAlgId m_primitiveId;
    /// @brief ctual size of the object's payload
    std ::size_t m_payloadSize;
    /// @brief the volatility attribute for the target key
    bool m_isVolatile;
    /// @brief the writability attribute for the target key
    bool m_isWriteable;
    /// @brief the exportability attribute for the target key
    bool m_isExportable;
    /// @brief the "session" (or "temporary") attribute for the target key
    bool m_isSession;
    /// @brief the handle ID for this IOInterface
    IOIHandle m_ioiHandleId;
    /// @brief the version for IOInterface
    mutable IOIVersion m_ioiVersion;
    /// @brief handler of IOInterface
    IOInterfaceHandler m_IOIhandler;
};

} // namespace crypto
} // namespace ara

#endif
