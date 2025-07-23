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
class IOInterfaceImpl : public IOInterface
{
public:
    IOInterfaceImpl(ipc::Connection::Uptr&& conn,
                    IOIHandle ioiHandle = 0U,
                    IOIVersion ioiVersion = 0UL);

    ~IOInterfaceImpl() noexcept override;

    IOInterfaceImpl(const IOInterfaceImpl&) = delete;
    IOInterfaceImpl& operator=(const IOInterfaceImpl&) = delete;
    IOInterfaceImpl(IOInterfaceImpl&&) = delete;
    IOInterfaceImpl& operator=(IOInterfaceImpl&&) = delete;

    CryptoObjectUid GetObjectId() const noexcept override;
    CryptoObjectType GetCryptoObjectType() const noexcept override;
    std::size_t GetCapacity() const noexcept override;
    bool IsVolatile() const noexcept override;
    bool IsObjectSession() const noexcept override;
    bool IsObjectExportable() const noexcept override;
    std::size_t GetPayloadSize() const noexcept override;
    CryptoObjectType GetTypeRestriction() const noexcept override;
    AllowedUsageFlags GetAllowedUsage() const noexcept override;
    bool IsWritable() const noexcept override;
    CryptoAlgId GetPrimitiveId() const noexcept override;
    bool IsValid() const noexcept override;

    void UpdateVersion(IOIVersion version) const noexcept;
    void UpdateCOIdentifier(const cryp::CryptoObject::COIdentifier& coid) const noexcept;

    void setCOIdentifier(const cryp ::CryptoObject ::COIdentifier& iValue)
    {
        m_coid = iValue;
    }
    const cryp ::CryptoObject ::COIdentifier& getCOIdentifier() const
    {
        return m_coid;
    }

    void setCapacity(const std ::size_t iValue)
    {
        m_capacity = iValue;
    }

    void setTypeRestriction(const CryptoObjectType iValue)
    {
        m_typeRestriction = iValue;
    }

    void setAllowedUsage(const AllowedUsageFlags iValue)
    {
        m_allowedUsage = iValue;
    }

    void setPrimitiveId(const CryptoAlgId iValue)
    {
        m_primitiveId = iValue;
    }

    void setPayloadSize(const std ::size_t iValue)
    {
        m_payloadSize = iValue;
    }

    void setIsVolatile(const bool iValue)
    {
        m_isVolatile = iValue;
    }

    void setIsWriteable(const bool iValue)
    {
        m_isWriteable = iValue;
    }

    void setExportable(const bool iValue)
    {
        m_isExportable = iValue;
    }

    void setSession(const bool iValue)
    {
        m_isSession = iValue;
    }

    void setIOIHandleId(const IOIHandle iValue)
    {
        m_ioiHandleId = iValue;
    }
    IOIHandle getIOIHandleId() const
    {
        return m_ioiHandleId;
    }

    void setIOIVersion(const IOIVersion iValue)
    {
        m_ioiVersion = iValue;
    }
    IOIVersion getIOIVersion() const
    {
        return m_ioiVersion;
    }

private:
    mutable cryp ::CryptoObject ::COIdentifier m_coid;
    std ::size_t m_capacity;
    CryptoObjectType m_typeRestriction;
    AllowedUsageFlags m_allowedUsage;
    CryptoAlgId m_primitiveId;
    std ::size_t m_payloadSize;
    bool m_isVolatile;
    bool m_isWriteable;
    bool m_isExportable;
    bool m_isSession;
    IOIHandle m_ioiHandleId;
    mutable IOIVersion m_ioiVersion;
    IOInterfaceHandler m_IOIhandler;
};

} // namespace crypto
} // namespace ara

#endif
