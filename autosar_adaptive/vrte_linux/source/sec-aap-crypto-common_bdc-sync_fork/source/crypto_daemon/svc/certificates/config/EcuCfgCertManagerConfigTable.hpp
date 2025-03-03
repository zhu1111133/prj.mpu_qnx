#ifndef ECUCFGCERTMANAGERCONFIGTABLE_HPP
#define ECUCFGCERTMANAGERCONFIGTABLE_HPP

#include "IEcuCfgCertManagerConfigTable.hpp"

namespace svc
{
namespace crypto
{
namespace certstore
{
class EcuCfgCertManagerConfigTable : public IEcuCfgCertManagerConfigTable
{
public:
    EcuCfgCertManagerConfigTable() = default;
    ~EcuCfgCertManagerConfigTable() override{};

    EcuCfgCertManagerConfigTable(EcuCfgCertManagerConfigTable&&) = delete;
    EcuCfgCertManagerConfigTable& operator=(EcuCfgCertManagerConfigTable&&) = delete;

    EcuCfgCertManagerConfigTable(const EcuCfgCertManagerConfigTable&) = delete;
    EcuCfgCertManagerConfigTable& operator=(const EcuCfgCertManagerConfigTable&) = delete;


    const ara::core::Map<CertSlotId, CertSlotConfiguration>& GetCertSlotConfiguration() override;
};
} // namespace certstore
} // namespace crypto
} // namespace svc

#endif // ECUCFGCERTMANAGERCONFIGTABLE_HPP
