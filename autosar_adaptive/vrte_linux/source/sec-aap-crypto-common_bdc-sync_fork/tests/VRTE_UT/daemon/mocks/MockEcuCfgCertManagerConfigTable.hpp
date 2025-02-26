#ifndef MOCKECUCFGCERTMANAGERCONFIGTABLE_HPP
#define MOCKECUCFGCERTMANAGERCONFIGTABLE_HPP

#include "certificates/config/IEcuCfgCertManagerConfigTable.hpp"

namespace svc
{
namespace crypto
{
namespace certstore
{
namespace test
{
using namespace ::testing;
using ::testing::ReturnRef;

class MockEcuCfgCertManagerConfigTable : public IEcuCfgCertManagerConfigTable
{
public:
    static ara::core::Map<CertSlotId, IEcuCfgCertManagerConfigTable::CertSlotConfiguration>
        mCertSlotConfiguration;

    MockEcuCfgCertManagerConfigTable()
    {
        // set default return values
        ON_CALL(*this, GetCertSlotConfiguration).WillByDefault(ReturnRef(mCertSlotConfiguration));
    }

    ~MockEcuCfgCertManagerConfigTable(){};

    MOCK_METHOD((const ara::core::Map<CertSlotId, CertSlotConfiguration>&),
                GetCertSlotConfiguration,
                (),
                (override));
};

ara::core::Map<CertSlotId, IEcuCfgCertManagerConfigTable::CertSlotConfiguration>
    MockEcuCfgCertManagerConfigTable::mCertSlotConfiguration = {};

} // namespace test
} // namespace certstore
} // namespace crypto
} // namespace svc

#endif // MOCKECUCFGCERTMANAGERCONFIGTABLE_HPP
