#include "CertificateIOIHandleIdUtils.hpp"
namespace svc
{
namespace crypto
{
namespace certstore
{
bool CertificateIOIHandleIdUtils::CertificateHandleIsVolatile(
    CertificateIOIHandleId certIOIHandleId) const
{
    return ((certIOIHandleId & kVolatileCertContainer) == kVolatileCertContainer);
}

CertificateIOIHandleId
CertificateIOIHandleIdUtils::CertificateHandleResetMSB(CertificateIOIHandleId certIOIHandleId) const
{
    return (certIOIHandleId & ~kVolatileCertContainer);
}

CertificateIOIHandleId
CertificateIOIHandleIdUtils::CertificateHandleSetMSB(CertificateIOIHandleId certIOIHandleId) const
{
    return (certIOIHandleId | kVolatileCertContainer);
}

} // namespace certstore
} // namespace crypto
} // namespace svc
