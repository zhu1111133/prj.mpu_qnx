#ifndef SOURCE_CRYPTO_DAEMON_COMMON_SVC_HANDLERS_X509PROVIDER
#define SOURCE_CRYPTO_DAEMON_COMMON_SVC_HANDLERS_X509PROVIDER

#include "Handler.hpp"
#include "IpcCommonTypes.hpp"
#include "certificates/ICertificateContainer.hpp"
#include "ksp/IMemoryManager.hpp"
#include "ksp/MemoryManagerHeap.hpp"

namespace svc
{
namespace crypto
{
namespace handlers
{
class X509Provider : public Handler
{
public:
    X509Provider(certstore::ICertificateContainer& container,
                 ara::crypto::ipc::CryptoDataType* shmObj);

    /* RULECHECKER_comment(3, 1, check_cheap_to_copy_in_parameter, \
    "IPCRequest is a struct which might change in future development", true) */
    ara::crypto::ipc::IPCReturnCode
    handleClientRequest(const ara::crypto::ipc::IPCRequest req) override;

private:
    certstore::ICertificateContainer& mCertContainerRef;
    ara::crypto::ipc::IPCReturnCode handleX509ParseCertificate();
    ara::crypto::ipc::IPCReturnCode handleX509ProviderImport();
    ara::crypto::ipc::IPCReturnCode handleX509ProviderImportVolatile();
    ara::crypto::ipc::IPCReturnCode handleX509ProviderLoadCertificate();
    ara::crypto::ipc::IPCReturnCode handleX509ProviderCleanupVolatileStorage();
    ara::crypto::ipc::IPCReturnCode handleX509ProviderRemove();
    ara::crypto::ipc::IPCReturnCode handleX509FindCertBySN();
    ara::crypto::ipc::IPCReturnCode handleX509VerifyCert();
};

} // namespace handlers
} // namespace crypto
} // namespace svc
#endif /* SOURCE_CRYPTO_DAEMON_COMMON_SVC_HANDLERS_X509PROVIDER */
