#ifndef ICERTIFICATEIOIHANDLEIDUTILS_HPP_
#define ICERTIFICATEIOIHANDLEIDUTILS_HPP_
#include "ara/core/result.h"

namespace svc
{
namespace crypto
{
namespace certstore
{
using CertificateIOIHandleId = uint32_t;
// CertificateContainer 0000 - FFFF
// MSB = 0 : persistent, MSB = 1 : volatile
constexpr CertificateIOIHandleId kVolatileCertContainer = 0x80'00'00'00;

class ICertificateIOIHandleIdUtils
{
public:
    ICertificateIOIHandleIdUtils() = default;

    virtual ~ICertificateIOIHandleIdUtils(){};
    ICertificateIOIHandleIdUtils(ICertificateIOIHandleIdUtils const&) = delete;
    ICertificateIOIHandleIdUtils(ICertificateIOIHandleIdUtils&&) = delete;
    ICertificateIOIHandleIdUtils& operator=(ICertificateIOIHandleIdUtils const&) = delete;
    ICertificateIOIHandleIdUtils& operator=(ICertificateIOIHandleIdUtils&&) = delete;

    virtual bool CertificateHandleIsVolatile(CertificateIOIHandleId certIOIHandleId) const = 0;

    virtual CertificateIOIHandleId
    CertificateHandleResetMSB(CertificateIOIHandleId certIOIHandleId) const = 0;

    virtual CertificateIOIHandleId
    CertificateHandleSetMSB(CertificateIOIHandleId certIOIHandleId) const = 0;
};
} // namespace certstore
} // namespace crypto
} // namespace svc

#endif
