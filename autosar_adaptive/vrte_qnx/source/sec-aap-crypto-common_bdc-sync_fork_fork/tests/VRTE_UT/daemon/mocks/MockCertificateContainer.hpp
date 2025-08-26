#ifndef TESTS_VRTE_UT_DAEMON_MOCKS_MOCKCERTIFICATECONTAINER
#define TESTS_VRTE_UT_DAEMON_MOCKS_MOCKCERTIFICATECONTAINER

#include "certificates/ICertificateContainer.hpp"
#include <gmock/gmock.h>

namespace svc
{
namespace crypto
{
namespace certstore
{
class MockCertificateContainer : public ICertificateContainer
{
public:
    MockCertificateContainer()
    {
        // set default return values
        ON_CALL(*this, ParseCertificate)
            .WillByDefault(testing::Return(ara::core::Result<void>::FromValue()));
        ON_CALL(*this, ImportPersistent)
            .WillByDefault(testing::Return(ara::core::Result<void>::FromValue()));
        ON_CALL(*this, ImportVolatile)
            .WillByDefault(testing::Return(ara::core::Result<void>::FromValue()));
        ON_CALL(*this, LoadCertificate)
            .WillByDefault(testing::Return(ara::core::Result<void>::FromValue()));
        ON_CALL(*this, FindCertBySn)
            .WillByDefault(testing::Return(ara::core::Result<void>::FromValue()));
        ON_CALL(*this, CleanupVolatileStorage)
            .WillByDefault(testing::Return(ara::core::Result<void>::FromValue()));
        ON_CALL(*this, Remove)
            .WillByDefault(testing::Return(ara::core::Result<bool>::FromValue(true)));
        ON_CALL(*this, ReleaseCertSlot)
            .WillByDefault(testing::Return(ara::core::Result<void>::FromValue()));
        ON_CALL(*this, ReleaseCertVolatile)
            .WillByDefault(testing::Return(ara::core::Result<void>::FromValue()));
        ON_CALL(*this, VerifyCert)
            .WillByDefault(testing::Return(
                ara::core::Result<ara::crypto::x509::Certificate::Status>::FromValue(
                    ara::crypto::x509::Certificate::Status::kValid)));
        ON_CALL(*this, ParseCustomCertExtensions)
             .WillByDefault(testing::Return(ara::core::Result<void>::FromValue()));
        ON_CALL(*this, ExportPublicly)
            .WillByDefault(testing::Return(ara::core::Result<size_t>::FromValue()));
    };
    ~MockCertificateContainer(){};

    MOCK_METHOD(ara::core::Result<void>,
                ParseCertificate,
                (ara::crypto::ReadOnlyMemRegion certificate,
                 ara::crypto::ipc::certificateAttributes& certAttr,
                 CertificateIOIHandleId& certInterfaceId),
                (override));

    MOCK_METHOD(ara::core::Result<void>,
                ImportPersistent,
                (const ara::core::InstanceSpecifier& instanceSpecifier,
                 const CertificateIOIHandleId certInterfaceId),
                (override));

    MOCK_METHOD(ara::core::Result<void>,
                ImportVolatile,
                (const CertificateIOIHandleId certInterfaceId),
                (override));

    MOCK_METHOD(ara::core::Result<void>,
                LoadCertificate,
                (const ara::core::InstanceSpecifier& instanceSpecifier,
                 ara::crypto::ipc::certificateAttributes& certAttr,
                 CertificateIOIHandleId& certInterfaceId),
                (override));

    MOCK_METHOD(ara::core::Result<void>,
                FindCertBySn,
                (ara::crypto::ipc::certificateAttributes & certAttr,
                 CertificateIOIHandleId& certInterfaceId),
                (override));

    MOCK_METHOD(ara::core::Result<void>, CleanupVolatileStorage, (), (override));

    MOCK_METHOD(ara::core::Result<bool>,
                Remove,
                (CertificateIOIHandleId certInterfaceHandle, bool& certificateFound),
                (override));

    MOCK_METHOD(ara::core::Result<void>,
                ReleaseCertSlot,
                (const CertSlotId certSlotHandle),
                (override));

    MOCK_METHOD(ara::core::Result<void>,
                ReleaseCertVolatile,
                (const RamCertId ramCertId),
                (override));

    MOCK_METHOD(ara::core::Result<ara::crypto::x509::Certificate::Status>,
                VerifyCert,
                (certstore::CertificateIOIHandleId certId,
                 certstore::CertificateIOIHandleId rootCertId,
                 bool skipFlag,
                 time_t rootCertCustomTime,
                 time_t userCertCustomTime),
                (override));
    
    MOCK_METHOD(ara::core::Result<void>,
                ParseCustomCertExtensions,
                (certstore::CertificateIOIHandleId certId,
                 ara::crypto::ipc::BuffInOut_t& buffExtensionOid),
                (override));

    MOCK_METHOD(ara::core::Result<std::size_t> ,
                ExportPublicly,
                (certstore::CertificateIOIHandleId certId,
                 ara::crypto::Serializable::FormatId formatId,
                 const ara::core::Vector<ara::core::Byte>& serialNumber,
                 const ara::core::String& issuerDn,
                 ara::crypto::ReadWriteMemRegion out),
                (override));
};
} // namespace certstore
} // namespace crypto
} // namespace svc

#endif /* TESTS_VRTE_UT_DAEMON_MOCKS_MOCKCERTIFICATECONTAINER */
