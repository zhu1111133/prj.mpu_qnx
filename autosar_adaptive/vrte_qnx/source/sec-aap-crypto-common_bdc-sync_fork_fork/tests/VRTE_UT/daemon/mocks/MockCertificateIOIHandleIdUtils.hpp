#ifndef TESTS_VRTE_UT_DAEMON_MOCKS_MOCKCERTIFICATEIOIHANDLEIDUTILS
#define TESTS_VRTE_UT_DAEMON_MOCKS_MOCKCERTIFICATEIOIHANDLEIDUTILS

#include "certificates/certstore/ICertificateIOIHandleIdUtils.hpp"
#include <gmock/gmock.h>

namespace svc
{
namespace crypto
{
namespace certstore
{
class MockCertificateIOIHandleIdUtils : public ICertificateIOIHandleIdUtils
{
public:
    MockCertificateIOIHandleIdUtils(): ICertificateIOIHandleIdUtils()
    {
        ON_CALL(*this, CertificateHandleIsVolatile).WillByDefault(testing::Return(true));
        ON_CALL(*this, CertificateHandleResetMSB)
            .WillByDefault(testing::Return(~kVolatileCertContainer));
        ON_CALL(*this, CertificateHandleSetMSB)
            .WillByDefault(testing::Return(kVolatileCertContainer));
    }

    // dtr
    MOCK_METHOD(bool, CertificateHandleIsVolatile, (CertificateIOIHandleId), (const override));
    MOCK_METHOD(CertificateIOIHandleId,
                CertificateHandleResetMSB,
                (CertificateIOIHandleId),
                (const override));
    MOCK_METHOD(CertificateIOIHandleId,
                CertificateHandleSetMSB,
                (CertificateIOIHandleId),
                (const override));
};

} // namespace certstore
} // namespace crypto
} // namespace svc

#endif /* TESTS_VRTE_UT_DAEMON_MOCKS_MOCKCERTIFICATEIOIHANDLEIDUTILS */
