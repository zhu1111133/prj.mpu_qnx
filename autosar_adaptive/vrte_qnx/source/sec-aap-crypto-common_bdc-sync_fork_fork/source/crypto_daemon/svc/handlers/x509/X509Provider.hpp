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

#ifndef SOURCE_CRYPTO_DAEMON_COMMON_SVC_HANDLERS_X509PROVIDER
#define SOURCE_CRYPTO_DAEMON_COMMON_SVC_HANDLERS_X509PROVIDER

#include "Handler.hpp"
#include "IpcCommonTypes.hpp"
#include "certificates/ICertificateContainer.hpp"
#include "certificates/certstore/IMemoryManager.hpp"
#include "certificates/certstore/MemoryManagerHeap.hpp"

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
    ara::crypto::ipc::IPCReturnCode handleX509ParseCustomCertExtensions();
};

} // namespace handlers
} // namespace crypto
} // namespace svc
#endif /* SOURCE_CRYPTO_DAEMON_COMMON_SVC_HANDLERS_X509PROVIDER */
