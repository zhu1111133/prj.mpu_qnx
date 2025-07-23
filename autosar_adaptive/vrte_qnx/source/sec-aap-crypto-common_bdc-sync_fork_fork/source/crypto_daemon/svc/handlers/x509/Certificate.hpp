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

    ara::crypto::ipc::IPCReturnCode
    handleClientRequest(const ara::crypto::ipc::IPCRequest req) override;

private:
    ara::crypto::ipc::IPCReturnCode closeCertInterface();
    ara::crypto::ipc::IPCReturnCode exportPublicly();
    certstore::ICertificateContainer& mCertContainerRef;
    const certstore::ICertificateIOIHandleIdUtils& mIOIUtils;
    ara::core::String getStringFromBytes(ara::crypto::ReadOnlyMemRegion bytes);
};

} // namespace handlers
} // namespace crypto
} // namespace svc
#endif
