//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2022 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================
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
constexpr CertificateIOIHandleId kVolatileCertContainer {0x80'00'00'00};

class ICertificateIOIHandleIdUtils
{
public:
    ICertificateIOIHandleIdUtils() = default;

    virtual ~ICertificateIOIHandleIdUtils() = default;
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
