#ifndef ICERTLIB_HPP
#define ICERTLIB_HPP

#include "IpcCommonTypes.hpp"
#include "ara/core/optional.h"
#include "ara/core/result.h"
#include "ara/core/string.h"
#include "ara/core/vector.h"
#include "ara/crypto/x509/certificate.h"
#include "certificates/config/CertQuery.hpp"

namespace svc
{
namespace crypto
{
namespace certstore
{
class ICertLib
{
public:
    using Sptr = std::shared_ptr<ICertLib>;

    ICertLib() = default;
    virtual ~ICertLib(){};
    ICertLib(ICertLib const&) = delete;
    ICertLib(ICertLib&&) = delete;
    ICertLib& operator=(ICertLib const&) = delete;
    ICertLib& operator=(ICertLib&&) = delete;

    virtual ara::crypto::x509::Certificate::Status
    VerifyCert(ara::crypto::ReadOnlyMemRegion cert,
               ara::crypto::ReadOnlyMemRegion rootCert,
               ara::crypto::Serializable::FormatId formatId =
                   ara::crypto::Serializable::kFormatDerEncoded) const = 0;
    virtual ara::core::Result<void>
    DecodeCertificate(ara::crypto::ReadOnlyMemRegion rawCert,
                      ara::crypto::ipc::certificateAttributes& decodedCert) const = 0;

    virtual ara::core::Result<std::vector<uint8_t>>
    CertificatePemToDer(ara::crypto::ReadOnlyMemRegion rawPemCert) const = 0;

    virtual ara::core::Result<bool>
    MatchCertificateAttributes(ara::crypto::ReadOnlyMemRegion rawCert,
                               const CertQuery& certQuery) const = 0;
};

} // namespace certstore
} // namespace crypto
} // namespace svc

#endif
