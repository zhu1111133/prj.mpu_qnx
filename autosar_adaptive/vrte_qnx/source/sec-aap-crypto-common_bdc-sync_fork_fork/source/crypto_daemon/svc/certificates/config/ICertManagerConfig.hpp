//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2022 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef ICERTMANAGERCONFIG_HPP
#define ICERTMANAGERCONFIG_HPP

#include "IpcCommonTypes.hpp"
#include "ara/core/instance_specifier.h"
#include "ara/core/optional.h"
#include "ara/core/result.h"
#include "ara/core/vector.h"
#include "ara/crypto/common/serializable.h"
#include "certificates/config/CertQuery.hpp"

namespace svc
{
namespace crypto
{
namespace certstore
{
/// @brief Enumeration of all types of certificates
///
enum CertificateType : std::uint32_t
{

    /// Certificate type is currently not defined (empty container)
    kUndefined = 0,
    /// @c kX509Certificate certificate
    kX509Certificate = 1,
    /// @c kCvcCertificate certificate
    kCvcCertificate = 2
};

using CertSlotId = std::uint32_t;

/// @brief Properties of current CertSlot Content, i.e. of a current instance stored to the Cert
/// Slot.
class CertSlotContentProps
{
public:
    CertSlotContentProps():
        certificateSize{0U},
        certificateType{CertificateType::kUndefined},
        isRoot{false} {};

    /// @brief Actual size of a certificate currently stored to the slot.
    ///
    std::size_t certificateSize;

    /// @brief Actual type of an object stored to the slot.
    ///
    CertificateType certificateType;

    /// @brief if the TrustMaster has set this certificate as root
    ///
    bool isRoot;
};

class CertSlotPrototypeProps
{
public:
    CertSlotPrototypeProps(): isPrivate{false}, writeAccess{false} {};

    CertSlotPrototypeProps(bool priv, bool writable): isPrivate{priv}, writeAccess{writable} {};

    /// @brief This attribute controls the possibility to access the content of the
    /// CryptoCertificateSlot by Find() interfaces of the X509 Provider
    bool isPrivate;

    /// @brief This attribute defines whether the application has write-access to the
    /// CryptoCertificate (True) or only read-access (False).
    bool writeAccess;
};

class ICertManagerConfig
{
public:
    ICertManagerConfig() = default;
    virtual ~ICertManagerConfig() = default;
    ICertManagerConfig(ICertManagerConfig const&) = delete;
    ICertManagerConfig(ICertManagerConfig&&) = delete;
    ICertManagerConfig& operator=(ICertManagerConfig const&) = delete;
    ICertManagerConfig& operator=(ICertManagerConfig&&) = delete;

    /**
     * @brief Retrieves and incorporates slot configurations from a local map into 
     *        the provided configuration map.
     *
     * This function retrieves cert slot configurations from a local map by utilizing
     * an instance of the FlatCfgParser class. The retrieved configurations are then
     * incorporated into the provided configuration map. The FlatCfgParser's
     * GetCertSlotConfiguration method is called to retrieve and insert cert slot configurations.
     *
    */
    virtual ara::core::Result<void> Parse() = 0;

    // Needed for updating certslot(e.g. Import usecase)
    virtual ara::core::Result<void> Update(CertSlotId certSlotId,
                                           CertSlotContentProps contentProps,
                                           ara::crypto::ReadOnlyMemRegion certificate) = 0;

    virtual ara::core::Result<CertSlotId>
    GetCertSlotId(const ara::core::InstanceSpecifier& instanceSpec) const = 0;

    virtual ara::core::Result<ara::crypto::ipc::crypto_providers::CryptoProviderId>
    GetAssociatedProviderHandle(CertSlotId certSlotId) const = 0;

    virtual ara::core::Result<bool> IsCertSlotEmpty(CertSlotId certSlotId) const = 0;

    virtual ara::core::Result<CertSlotPrototypeProps>
    GetPrototypeProps(CertSlotId certSlotId) const = 0;

    virtual ara::core::Result<ara::crypto::Serializable::FormatId>
    GetCertFormat(CertSlotId certSlotId) const = 0;

    virtual ara::core::Result<CertSlotContentProps>
    GetContentProps(CertSlotId certSlotId) const = 0;

    virtual ara::core::Result<std::vector<std::uint8_t>>
    GetCertMaterial(CertSlotId certSlotId) const = 0;

    virtual ara::core::Result<ara::core::InstanceSpecifier>
    GetInstanceSpecifier(CertSlotId certSlotId) const = 0;

    virtual ara::core::Result<CertSlotId> FindCert(const CertQuery& certQuery) const = 0;

    virtual ara::core::Result<void> SetCertstorePrefixPath(const std::string& certstorePathPrefix) = 0;
};

} // namespace certstore
} // namespace crypto
} // namespace svc

#endif
