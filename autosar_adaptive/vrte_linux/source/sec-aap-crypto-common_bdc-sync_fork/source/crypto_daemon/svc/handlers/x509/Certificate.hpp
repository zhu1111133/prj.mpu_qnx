#ifndef CRYPTO_SERVICE_SVC_HANDLERS_CERTIFICATE_HPP_
#define CRYPTO_SERVICE_SVC_HANDLERS_CERTIFICATE_HPP_

#include "Handler.hpp"
#include "IpcCommonTypes.hpp"
#include "certificates/ICertificateContainer.hpp"
#include "certificates/certstore/CertificateIOIHandleIdUtils.hpp"

namespace svc
{
namespace crypto
{
namespace handlers
{
class Certificate : public Handler
{
public:
    Certificate(certstore::ICertificateContainer& container,
                ara::crypto::ipc::CryptoDataType* shmObj,
                const certstore::ICertificateIOIHandleIdUtils& ioiUtils);

    /* RULECHECKER_comment(3, 1, check_cheap_to_copy_in_parameter, \ 
    "IPCRequest is a struct which might change in future development", true) */
    ara::crypto::ipc::IPCReturnCode
    handleClientRequest(const ara::crypto::ipc::IPCRequest req) override;

private:
    ara::crypto::ipc::IPCReturnCode closeCertInterface();
    certstore::ICertificateContainer& mCertContainerRef;
    const certstore::ICertificateIOIHandleIdUtils& mIOIUtils;
};

} // namespace handlers
} // namespace crypto
} // namespace svc
#endif
