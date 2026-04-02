#ifndef UCM_PROVIDER_ARA_UCM_UCMM_INCLUDES_STUB_H
#define UCM_PROVIDER_ARA_UCM_UCMM_INCLUDES_STUB_H

#include "test_types.hpp"

enum class ApplicationErrorsType : int;

namespace bosch
{
namespace bsw
{
namespace ara
{
namespace ucm
{
namespace pkgmgr
{

enum PackageManagerStatusType
{
    kIdle = 0U,
};

enum CM_UpgradeResultType
{
    kUndefined = 0U,
};

using TransferIdType = Vector<UInt8>;
using ByteVectorType = Vector<UInt8>;

struct GetHistoryType
{
    UInt16 FailureError{0U};
};

struct OutputGetId
{
    String id{};
};

struct OutputCancel
{
};

struct OutputDeleteTransfer
{
};

struct OutputGetSwClusterChangeInfo
{
};

struct OutputGetSwClusterDescription
{
};

struct OutputGetSwClusterInfo
{
};

struct OutputGetSwPackages
{
};

struct OutputTransferStart
{
    TransferIdType transfer_id{};
};

struct OutputTransferData
{
    ApplicationErrorsType error_code;
};

struct OutputTransferExit
{
    ApplicationErrorsType error_code;
};

struct OutputProcessSwPackage
{
    ApplicationErrorsType error_code;
};

struct OutputGetSwProcessProgress
{
    UInt8 progress{0U};
};

struct OutputActivate
{
    ApplicationErrorsType error_code;
};

struct OutputFinish
{
    ApplicationErrorsType error_code;
};

struct OutputRevertProcessedSwPackages
{
    ApplicationErrorsType error_code;
};

struct OutputRollback
{
    ApplicationErrorsType error_code;
};

struct OutputGetHistory
{
    Vector<GetHistoryType> history{};
};

namespace skeleton
{
class PackageManagementSkeleton
{
public:
    struct CurrentStatusField
    {
        bool Update(PackageManagerStatusType)
        {
            return true;
        }
    };

    PackageManagementSkeleton(const com::InstanceIdentifier&, com::MethodCallProcessingMode)
    {
    }

    virtual ~PackageManagementSkeleton() = default;

    virtual void start() {}
    virtual void stop() {}

    virtual core::Future<OutputGetId> GetId(void) = 0;
    virtual core::Future<OutputFinish> Finish(void) = 0;
    virtual core::Future<OutputCancel> Cancel(const TransferIdType) = 0;
    virtual core::Future<OutputRollback> Rollback(void) = 0;
    virtual core::Future<OutputActivate> Activate(void) = 0;
    virtual core::Future<OutputTransferStart> TransferStart(const uint64_t) = 0;
    virtual core::Future<OutputTransferData> TransferData(const TransferIdType, const ByteVectorType, const uint64_t) = 0;
    virtual core::Future<OutputTransferExit> TransferExit(const TransferIdType) = 0;
    virtual core::Future<OutputProcessSwPackage> ProcessSwPackage(const TransferIdType) = 0;
    virtual core::Future<OutputGetSwProcessProgress> GetSwProcessProgress(const TransferIdType) = 0;
    virtual core::Future<OutputGetSwClusterChangeInfo> GetSwClusterChangeInfo(void) = 0;
    virtual core::Future<OutputDeleteTransfer> DeleteTransfer(const TransferIdType) = 0;
    virtual core::Future<OutputGetSwClusterInfo> GetSwClusterInfo(void) = 0;
    virtual core::Future<OutputGetSwPackages> GetSwPackages(void) = 0;
    virtual core::Future<OutputRevertProcessedSwPackages> RevertProcessedSwPackages(void) = 0;
    virtual core::Future<OutputGetSwClusterDescription> GetSwClusterDescription(void) = 0;
    virtual core::Future<OutputGetHistory> GetHistory(const uint64_t, const uint64_t) = 0;

    bool OfferService()
    {
        return true;
    }

    void StopOfferService()
    {
    }

    CurrentStatusField CurrentStatus{};
};
}  // namespace skeleton

}  // namespace pkgmgr
}  // namespace ucm
}  // namespace ara

namespace ucm
{
using TransferIdType = ara::ucm::pkgmgr::TransferIdType;
using ByteVectorType = ara::ucm::pkgmgr::ByteVectorType;
using GetHistoryType = ara::ucm::pkgmgr::GetHistoryType;

template <typename T>
using Future = ara::core::Future<T, ara::core::ErrorCode>;

template <typename T>
using Promise = ara::core::Promise<T, ara::core::ErrorCode>;

}  // namespace ucm
}  // namespace bsw
}  // namespace bosch

#endif
