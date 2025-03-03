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

#ifndef CERTCONFIGURATIONTYPE_HPP
#define CERTCONFIGURATIONTYPE_HPP

#include "certificates/config/ICertManagerConfig.hpp"
#include "ara/core/map.h"


namespace svc
{
namespace crypto
{
namespace config
{

class CertConfigurationType
{
public:
    using CryptoProviderHandle = ara::crypto::ipc::crypto_providers::CryptoProviderId;

    class CertDeployment;
    class CertSlotConfiguration;

    using CertSlotMap = ara::core::Map<certstore::CertSlotId, CertSlotConfiguration>;

    CertConfigurationType() = default;

    virtual ~CertConfigurationType() = default;

private:
};

class CertConfigurationType::CertDeployment
{
public:
    std::string mDeploymentType{};
    std::string mDeploymentDetails{};
};

class CertConfigurationType::CertSlotConfiguration
{
public:
    ara::core::InstanceSpecifier mCertSlotInstanceSpecifier =
        ara::core::InstanceSpecifier::Create("").Value();
    certstore::CertSlotPrototypeProps mPrototypeProps{};
    CertDeployment mDeployment{};
    CryptoProviderHandle mAssociatedCryptoProvider{};
};

} // namespace certstore
} // namespace crypto
} // namespace svc

#endif // CERTCONFIGURATIONTYPE_HPP
