#include "certificates/certstore/CertificateIOIHandleIdUtils.hpp"
namespace svc
{
namespace crypto
{
namespace certstore
{
bool CertificateIOIHandleIdUtils::CertificateHandleIsVolatile(
    CertificateIOIHandleId certIOIHandleId) const
{
    return false;
}

CertificateIOIHandleId
CertificateIOIHandleIdUtils::CertificateHandleResetMSB(CertificateIOIHandleId certIOIHandleId) const
{
    return CertificateIOIHandleId{};
}

CertificateIOIHandleId
CertificateIOIHandleIdUtils::CertificateHandleSetMSB(CertificateIOIHandleId certIOIHandleId) const
{
    return CertificateIOIHandleId{};
}

} // namespace certstore
} // namespace crypto
} // namespace svc
