#ifndef IECUCFGCERTMANAGERCONFIGTABLE_HPP
#define IECUCFGCERTMANAGERCONFIGTABLE_HPP

#include "ICertManagerConfig.hpp"
#include "ara/core/map.h"
#include "ara/crypto/common/base_id_types.h"
#include "ara/crypto/common/serializable.h"
#include "certificates/certlib/ICertLib.hpp"
#include "certificates/certstore/IRamCertContainer.hpp"
namespace svc
{
namespace crypto
{
namespace certstore
{

class IEcuCfgCertManagerConfigTable
{
public:
    using CryptoProviderHandle = ara::crypto::ipc::crypto_providers::CryptoProviderId;

    class CertDeployment;
    class CertSlotConfiguration;

    using CertSlotMap = ara::core::Map<CertSlotId, CertSlotConfiguration>;

    IEcuCfgCertManagerConfigTable() = default;

    virtual ~IEcuCfgCertManagerConfigTable(){};

    virtual const ara::core::Map<CertSlotId, CertSlotConfiguration>& GetCertSlotConfiguration() = 0;

private:
};

class IEcuCfgCertManagerConfigTable::CertDeployment
{
public:
    std::string mDeploymentType{};
    std::string mDeploymentDetails{};
};

class IEcuCfgCertManagerConfigTable::CertSlotConfiguration
{
public:
    ara::core::InstanceSpecifier mCertSlotInstanceSpecifier =
        ara::core::InstanceSpecifier::Create("").Value();
    CertSlotPrototypeProps mPrototypeProps{};
    CertDeployment mDeployment{};
    CryptoProviderHandle mAssociatedCryptoProvider{};
};

} // namespace certstore
} // namespace crypto
} // namespace svc

#endif // IECUCFGCERTMANAGERCONFIGTABLE_HPP
