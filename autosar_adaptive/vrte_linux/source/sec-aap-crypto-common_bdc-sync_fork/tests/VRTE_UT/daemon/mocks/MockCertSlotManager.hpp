#ifndef TESTS_VRTE_UT_DAEMON_MOCKS_MOCKCERTSLOTMANAGER
#define TESTS_VRTE_UT_DAEMON_MOCKS_MOCKCERTSLOTMANAGER
#include "certificates/certstore/ICertSlotManager.hpp"
#include <gmock/gmock.h>
using ::testing::An;
using ::testing::Matcher;
namespace svc
{
namespace crypto
{
namespace certstore
{
class MockCertSlotManager : public ICertSlotManager
{
public:
    MockCertSlotManager()
    {
        // set default return values
        ON_CALL(*this, loadCertSlot(An<uint>()))
            .WillByDefault(
                testing::Return(ara::core::Result<CertSlotId>::FromValue(CertSlotId{0})));
        ON_CALL(*this, loadCertSlot(An<const ara::core::InstanceSpecifier&>()))
            .WillByDefault(
                testing::Return(ara::core::Result<CertSlotId>::FromValue(CertSlotId{0})));
        ON_CALL(*this, openCertSlot)
            .WillByDefault(testing::Return(ara::core::Result<void>::FromValue()));

        ON_CALL(*this, closeCertSlot).WillByDefault(testing::Return());

        ON_CALL(*this, incrementRefCount).WillByDefault(testing::Return(ara::core::Result<void>::FromValue()));
        ON_CALL(*this, decrementRefCount).WillByDefault(testing::Return(ara::core::Result<void>::FromValue()));

        ON_CALL(*this, getRuntimeVersionOfCertSlot)
            .WillByDefault(
                testing::Return(ara::core::Result<CertSlotVersion>::FromValue(CertSlotVersion(0))));

        ON_CALL(*this, getCertId)
            .WillByDefault(testing::Return(ara::core::Result<RamCertId>::FromValue(RamCertId(0))));
        ON_CALL(*this, importToCertSlot)
            .WillByDefault(testing::Return(ara::core::Result<void>::FromValue()));
    };

    virtual ~MockCertSlotManager(){};

    MOCK_METHOD(ara::core::Result<CertSlotId>, loadCertSlot, (CertSlotId), (override));
    MOCK_METHOD(ara::core::Result<CertSlotId>,
                loadCertSlot,
                (const ara::core::InstanceSpecifier&),
                (override));
    MOCK_METHOD(ara::core::Result<void>, openCertSlot, (CertSlotId, bool), (override));
    MOCK_METHOD(void, closeCertSlot, (CertSlotId, bool), (override));
    MOCK_METHOD(ara::core::Result<void>, incrementRefCount, (CertSlotId), (override));
    MOCK_METHOD(ara::core::Result<void>, decrementRefCount, (CertSlotId), (override));
    MOCK_METHOD(ara::core::Result<CertSlotVersion>,
                getRuntimeVersionOfCertSlot,
                (CertSlotId),
                (const));
    MOCK_METHOD(ara::core::Result<RamCertId>, getCertId, (CertSlotId), (const, override));
    MOCK_METHOD(ara::core::Result<void>, importToCertSlot, (CertSlotId, RamCertId), (override));
};
} // namespace certstore
} // namespace crypto
} // namespace svc
#endif /* TESTS_VRTE_UT_DAEMON_MOCKS_MOCKCERTSLOTMANAGER */
