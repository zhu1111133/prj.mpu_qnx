#ifndef TESTS_VRTE_UT_DAEMON_MOCKS_MOCKRAMCERTCONTAINER
#define TESTS_VRTE_UT_DAEMON_MOCKS_MOCKRAMCERTCONTAINER

#include "certificates/certstore/IRamCertContainer.hpp"
#include <gmock/gmock.h>

using RamCertId = std::uint32_t;

namespace svc
{
namespace crypto
{

namespace certstore
{

class MockIRamCertContainer : public IRamCertContainer
{
public:
    // todo : define constructor
    MockIRamCertContainer()
    {
        ON_CALL(*this, Insert)
            .WillByDefault(testing::Return(ara::core::Result<RamCertId>::FromValue(RamCertId(0))));

        static std::vector<std::uint8_t> certMaterial = {0xAA, 0x55, 0x88, 0x22};
        ON_CALL(*this, GetCertMaterial)
            .WillByDefault(
                testing::Return(ara::core::Result<ara::crypto::ReadOnlyMemRegion>::FromValue(
                    ara::crypto::ReadOnlyMemRegion(certMaterial))));

        ON_CALL(*this, FindCert)
            .WillByDefault(testing::Return(ara::core::Result<RamCertId>::FromValue(RamCertId(0))));
        ON_CALL(*this, AllocateElement)
            .WillByDefault(testing::Return(ara::core::Result<RamCertId>::FromValue(RamCertId(0))));
        ON_CALL(*this, SetValue)
            .WillByDefault(testing::Return(ara::core::Result<void>::FromValue()));
        ON_CALL(*this, PopulateFromCertSlot)
            .WillByDefault(testing::Return(ara::core::Result<void>::FromValue()));
        ON_CALL(*this, SetContentProps)
            .WillByDefault(testing::Return(ara::core::Result<void>::FromValue()));
        ON_CALL(*this, MarkElementReadOnly)
            .WillByDefault(testing::Return(ara::core::Result<void>::FromValue()));
        ON_CALL(*this, IsElementReadOnly)
            .WillByDefault(testing::Return(ara::core::Result<bool>::FromValue(false)));
        ON_CALL(*this, DecrementRefCountAll)
            .WillByDefault(testing::Return(ara::core::Result<void>::FromValue()));
        ON_CALL(*this, IncrementRefCount)
            .WillByDefault(testing::Return(ara::core::Result<void>::FromValue()));
        ON_CALL(*this, DecrementRefCount)
            .WillByDefault(testing::Return(ara::core::Result<void>::FromValue()));
        ON_CALL(*this, IsElementEmpty)
            .WillByDefault(testing::Return(ara::core::Result<bool>::FromValue()));

        ON_CALL(*this, GetContentProps)
            .WillByDefault(testing::Return(ara::core::Result<CertMaterialProperties>::FromValue()));
        ON_CALL(*this, GetCertFormat)
            .WillByDefault(testing::Return(
                ara::core::Result<ara::crypto::Serializable::FormatId>::FromValue()));
    }

    // dtr
    virtual ~MockIRamCertContainer(){};
    MOCK_METHOD(ara::core::Result<RamCertId>,
                Insert,
                (ara::crypto::ReadOnlyMemRegion, const CertificateTableRow&),
                (override));
    MOCK_METHOD(ara::core::Result<ara::crypto::ReadOnlyMemRegion>,
                GetCertMaterial,
                (RamCertId),
                (const, override));
    MOCK_METHOD(ara::core::Result<RamCertId>, FindCert, (const CertQuery&), (const, override));
    MOCK_METHOD(ara::core::Result<RamCertId>, AllocateElement, (size_t), (override));
    MOCK_METHOD(ara::core::Result<void>,
                SetValue,
                (RamCertId, ara::crypto::ReadOnlyMemRegion, ara::crypto::Serializable::FormatId),
                (override));
    MOCK_METHOD(ara::core::Result<void>,
                PopulateFromCertSlot,
                (RamCertId, CertSlotId, CertMaterialProperties&));
    MOCK_METHOD(ara::core::Result<void>,
                SetContentProps,
                (RamCertId, const CertMaterialProperties),
                (override));
    MOCK_METHOD(ara::core::Result<void>, MarkElementReadOnly, (RamCertId), (override));
    MOCK_METHOD(ara::core::Result<bool>, IsElementReadOnly, (RamCertId), (const, override));
    MOCK_METHOD(ara::core::Result<void>, DecrementRefCountAll, (), (override));
    MOCK_METHOD(ara::core::Result<void>, IncrementRefCount, (RamCertId), (override));
    MOCK_METHOD(ara::core::Result<void>, DecrementRefCount, (RamCertId), (override));
    MOCK_METHOD(ara::core::Result<bool>, IsElementEmpty, (RamCertId), (const, override));
    MOCK_METHOD(ara::core::Result<CertMaterialProperties>,
                GetContentProps,
                (RamCertId),
                (const, override));

    MOCK_METHOD(ara::core::Result<ara::crypto::Serializable::FormatId>,
                GetCertFormat,
                (RamCertId),
                (const, override));
};

} // namespace certstore
} // namespace crypto
} // namespace svc

#endif /* TESTS_VRTE_UT_DAEMON_MOCKS_MOCKRAMCERTCONTAINER */
