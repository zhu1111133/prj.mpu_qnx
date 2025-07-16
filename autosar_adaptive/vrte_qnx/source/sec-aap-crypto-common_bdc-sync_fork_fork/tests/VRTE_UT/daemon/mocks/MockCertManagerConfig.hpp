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

#ifndef TESTS_VRTE_UT_DAEMON_MOCKS_MOCKCERTMANAGERCONFIG
#define TESTS_VRTE_UT_DAEMON_MOCKS_MOCKCERTMANAGERCONFIG

#include "certificates/certlib/ICertLib.hpp"
#include "certificates/config/ICertManagerConfig.hpp"
#include <gmock/gmock.h>
namespace svc
{
namespace crypto
{
namespace certstore
{

class MockCertManagerConfig : public ICertManagerConfig
{
public:
    MockCertManagerConfig()
    {
        // set default return values
        ON_CALL(*this, Parse).WillByDefault(testing::Return(ara::core::Result<void>::FromValue()));
        ON_CALL(*this, Update).WillByDefault(testing::Return(ara::core::Result<void>::FromValue()));
        ON_CALL(*this, GetCertSlotId)
            .WillByDefault(testing::Return(ara::core::Result<CertSlotId>::FromValue()));
        ON_CALL(*this, GetAssociatedProviderHandle)
            .WillByDefault(testing::Return(
                ara::core::Result<ara::crypto::ipc::crypto_providers::CryptoProviderId>::FromValue()));

        ON_CALL(*this, IsCertSlotEmpty)
            .WillByDefault(testing::Return(ara::core::Result<bool>::FromValue()));
        ON_CALL(*this, GetPrototypeProps)
            .WillByDefault(testing::Return(ara::core::Result<CertSlotPrototypeProps>::FromValue()));

        CertSlotContentProps contentProps;
        contentProps.certificateType = CertificateType::kX509Certificate;
        contentProps.isRoot = false;
        contentProps.certificateSize = 10;
        ON_CALL(*this, GetContentProps)
            .WillByDefault(
                testing::Return(ara::core::Result<CertSlotContentProps>::FromValue(contentProps)));

        ON_CALL(*this, GetCertMaterial)
            .WillByDefault(
                testing::Return(ara::core::Result<std::vector<std::uint8_t>>::FromValue()));
        ara::core::InstanceSpecifier instanceSpecifier("test/test");

        ON_CALL(*this, GetInstanceSpecifier)
            .WillByDefault(testing::Return(
                ara::core::Result<ara::core::InstanceSpecifier>::FromValue(instanceSpecifier)));
        ON_CALL(*this, FindCert)
            .WillByDefault(testing::Return(ara::core::Result<CertSlotId>::FromValue()));

        ON_CALL(*this, GetCertFormat)
            .WillByDefault(
                testing::Return((ara::core::Result<ara::crypto::Serializable::FormatId>::FromValue(
                    ara::crypto::Serializable::kFormatDerEncoded))));

        ON_CALL(*this, SetCertstorePrefixPath)
            .WillByDefault(testing::Return(ara::core::Result<void>::FromValue()));
    };

    MockCertManagerConfig(ICertLib::Sptr lib){};

    MOCK_METHOD(ara::core::Result<void>, Parse, (), (override));

    MOCK_METHOD(ara::core::Result<void>,
                Update,
                (CertSlotId, CertSlotContentProps, ara::crypto::ReadOnlyMemRegion),
                (override));
    MOCK_METHOD(ara::core::Result<CertSlotId>,
                GetCertSlotId,
                (const ara::core::InstanceSpecifier&),
                (const, override));
    MOCK_METHOD(ara::core::Result<ara::crypto::ipc::crypto_providers::CryptoProviderId>,
                GetAssociatedProviderHandle,
                (CertSlotId),
                (const, override));
    MOCK_METHOD(ara::core::Result<bool>, IsCertSlotEmpty, (CertSlotId), (const, override));
    MOCK_METHOD(ara::core::Result<CertSlotPrototypeProps>,
                GetPrototypeProps,
                (CertSlotId),
                (const, override));
    MOCK_METHOD(ara::core::Result<CertSlotContentProps>,
                GetContentProps,
                (CertSlotId),
                (const, override));
    MOCK_METHOD(ara::core::Result<std::vector<std::uint8_t>>,
                GetCertMaterial,
                (CertSlotId),
                (const, override));
    MOCK_METHOD(ara::core::Result<ara::core::InstanceSpecifier>,
                GetInstanceSpecifier,
                (CertSlotId),
                (const, override));
    MOCK_METHOD(ara::core::Result<CertSlotId>, FindCert, (const CertQuery&), (const, override));

    MOCK_METHOD(ara::core::Result<ara::crypto::Serializable::FormatId>,
                GetCertFormat,
                (CertSlotId certslotId),
                (const, override));

    MOCK_METHOD(ara::core::Result<void>,
                SetCertstorePrefixPath,
                (const std::string& certstorepathprefix),
                (override));

    // MOCK_METHOD0(MockCertSlotManagerDtr, void());
    virtual ~MockCertManagerConfig()
    {
        // MockCertSlotManagerDtr();
    }
};

} // namespace certstore
} // namespace crypto
} // namespace svc

namespace svc
{
namespace crypto
{
namespace certstore
{

MockCertManagerConfig& GetInstance()
{
    static MockCertManagerConfig iCert;
    return iCert;
}

void resetInstance()
{
    // Helper API to Delete and Re-Create static IKeyManagerConfig instance
    // Manual call to the Dtor + usage of placement new to target the instance returned by
    // GetInstance
    auto& instance = GetInstance();
    static_cast<MockCertManagerConfig&>(instance).~MockCertManagerConfig();
    new (&instance) MockCertManagerConfig();
}

} // namespace certstore
} // namespace crypto
} // namespace svc

#endif /* TESTS_VRTE_UT_DAEMON_MOCKS_MOCKCERTMANAGERCONFIG */
