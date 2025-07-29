#ifndef CERTIFICATEIOIHANDLEIDUTILS_HPP_
#define CERTIFICATEIOIHANDLEIDUTILS_HPP_
#include "ICertificateIOIHandleIdUtils.hpp"

namespace svc
{
namespace crypto
{
namespace certstore
{
class CertificateIOIHandleIdUtils : public ICertificateIOIHandleIdUtils
{
public:
    CertificateIOIHandleIdUtils(): ICertificateIOIHandleIdUtils(){};

    bool CertificateHandleIsVolatile(CertificateIOIHandleId certIOIHandleId) const override;

    CertificateIOIHandleId
    CertificateHandleResetMSB(CertificateIOIHandleId certIOIHandleId) const override;

    CertificateIOIHandleId
    CertificateHandleSetMSB(CertificateIOIHandleId certIOIHandleId) const override;
};
} // namespace certstore
} // namespace crypto
} // namespace svc

#endif
