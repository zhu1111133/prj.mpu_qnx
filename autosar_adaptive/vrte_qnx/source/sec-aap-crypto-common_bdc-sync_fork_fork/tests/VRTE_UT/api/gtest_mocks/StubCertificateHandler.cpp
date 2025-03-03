#include "x509/CertificateHandler.hpp"

#include <cstdint>

#include "CryptoLog.hpp"
#include "ara/crypto/common/crypto_error_domain.h"

namespace ara
{
namespace crypto
{
namespace x509
{
CertificateHandler::CertificateHandler(ipc::Connection& comClient): mComClient(comClient)
{
}

const core::Result<void> CertificateHandler::ReleaseCertInterface(const uint32_t handle) const
{
    return {};
}

bool CertificateHandler::send(const ipc::IPCRequest req) const
{
    return {true};
}

} // namespace x509
} // namespace crypto
} // namespace ara