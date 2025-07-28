#ifndef CERTIFICATE_HANDLER_HPP_
#define CERTIFICATE_HANDLER_HPP_

#include <cstdint>

#include "Connection.hpp"
#include "IpcCommonTypes.hpp"
#include "ara/core/result.h"

namespace ara
{
namespace crypto
{
namespace x509
{
class CertificateHandler
{
public:
    /// @brief Constructor
    CertificateHandler(ipc::Connection& comClient);
    CertificateHandler(const CertificateHandler&) = delete;
    CertificateHandler(CertificateHandler&&) = delete;
    CertificateHandler& operator=(const CertificateHandler&) = delete;
    CertificateHandler& operator=(CertificateHandler&&) = delete;

    /// @brief Destructor
    virtual ~CertificateHandler()
    {
    }

    /// @brief Sends back-end request for decrementing the key slot reference count
    /// @param handle[in] Back-end handle for the key slot
    const core::Result<void> ReleaseCertInterface(const std::uint32_t handle) const;

protected:
    /// @brief Handles communication with the back-end
    /// @param req IPC request type
    bool send(const ipc::IPCRequest req) const;

private:
    ipc::Connection& mComClient;
};
} // namespace x509
} // namespace crypto
} // namespace ara

#endif // CERTIFICATE_HANDLER_HPP_
