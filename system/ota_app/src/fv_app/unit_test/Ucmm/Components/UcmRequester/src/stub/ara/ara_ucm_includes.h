#ifndef UCMM_UCMREQUESTER_ARA_UCM_INCLUDES_STUB_H
#define UCMM_UCMREQUESTER_ARA_UCM_INCLUDES_STUB_H

#include "typesdefine.hpp"

namespace ara
{
namespace core
{
template <typename T>
using Vector = std::vector<T>;

template <typename K, typename V>
using Map = std::map<K, V>;

using ErrorCode = ::bosch::bsw::ara::core::ErrorCode;
using future_status = ::bosch::bsw::ara::core::future_status;
using StringView = ::bosch::bsw::ara::core::StringView;

template <typename T, typename E = ErrorCode>
using Result = ::bosch::bsw::ara::core::Result<T, E>;

template <typename T, typename E = ErrorCode>
using Future = ::bosch::bsw::ara::core::Future<T, E>;
}  // namespace core

namespace com
{
class InstanceIdentifier
{
public:
    InstanceIdentifier() = default;
    explicit InstanceIdentifier(const std::string&)
    {
    }
};

enum class SubscriptionState : std::uint8_t
{
    kNotSubscribed = 0U,
    kSubscribed,
};

template <typename T>
using SamplePtr = std::shared_ptr<T>;

template <typename T>
using ServiceHandleContainer = std::vector<T>;

class FindServiceHandle
{
};

}  // namespace com

namespace ucm
{
namespace pkgmgr
{
using namespace ::bosch::bsw::ucmm;

struct OutputTransferStart
{
    TransferIdType transfer_id{};
};

struct OutputTransferData
{
    ApplicationErrorsType error_code{ApplicationErrorsType::Ok};
};

struct OutputTransferExit
{
    ApplicationErrorsType error_code{ApplicationErrorsType::Ok};
};

struct OutputProcessSwPackage
{
    ApplicationErrorsType error_code{ApplicationErrorsType::Ok};
};

struct OutputRevertProcessedSwPackages
{
    ApplicationErrorsType error_code{ApplicationErrorsType::Ok};
};

struct OutputRollback
{
    ApplicationErrorsType error_code{ApplicationErrorsType::Ok};
};

struct OutputActivate
{
    ApplicationErrorsType error_code{ApplicationErrorsType::Ok};
};

struct OutputFinish
{
    ApplicationErrorsType error_code{ApplicationErrorsType::Ok};
};

struct OutputGetId
{
    UCMIdentifierType get_id{"ucm1"};
};

struct OutputGetSwClusterInfo
{
    SwClusterInfoVectorType swcluster_info{};
};

struct OutputGetSwClusterChangeInfo
{
    SwClusterInfoVectorType swcluster_info{};
};

struct OutputGetSwPackages
{
    SwPackageInfoVectorType swpackage_info{};
};

struct OutputDeleteTransfer
{
    ApplicationErrorsType error_code{ApplicationErrorsType::Ok};
};

struct OutputGetSwProcessProgress
{
    std::uint8_t progress{0U};
};

struct OutputCancel
{
    ApplicationErrorsType error_code{ApplicationErrorsType::Ok};
};

struct OutputGetHistory
{
    GetHistoryVectorType history{};
};

namespace proxy
{
class PackageManagementProxy
{
public:
    struct HandleType
    {
        struct Instance
        {
            std::uint32_t getInstanceId() const { return 1U; }
        };

        Instance GetInstanceId() const { return Instance{}; }
    };

    explicit PackageManagementProxy(const HandleType& = HandleType{})
    {
    }

    class CurrentStatusField
    {
    public:
        ara::com::SubscriptionState GetSubscriptionState() const
        {
            return ara::com::SubscriptionState::kNotSubscribed;
        }

        template <typename F>
        int SetReceiveHandler(F&&)
        {
            return 0;
        }

        int Subscribe(std::size_t)
        {
            return 0;
        }

        template <typename F>
        int GetNewSamples(F&& f, std::size_t)
        {
            auto sample = std::make_shared<PackageManagerStatusType const>(PackageManagerStatusType::kIdle);
            f(sample);
            return 0;
        }

        ara::core::Future<PackageManagerStatusType> Get()
        {
            return ara::core::Future<PackageManagerStatusType>(ara::core::Result<PackageManagerStatusType>{PackageManagerStatusType::kIdle});
        }
    };

    CurrentStatusField CurrentStatus{};

    static ara::core::Result<ara::com::ServiceHandleContainer<HandleType>, ara::core::ErrorCode> FindService(const ara::com::InstanceIdentifier&)
    {
        return ara::core::Result<ara::com::ServiceHandleContainer<HandleType>, ara::core::ErrorCode>(ara::com::ServiceHandleContainer<HandleType>{HandleType{}});
    }

    static void StopFindService(ara::com::FindServiceHandle)
    {
    }

    ara::core::Future<OutputTransferStart> TransferStart(std::uint64_t)
    {
        return ara::core::Future<OutputTransferStart>(ara::core::Result<OutputTransferStart>{OutputTransferStart{}});
    }

    ara::core::Future<OutputTransferData> TransferData(const TransferIdType&, const ByteVectorType&, std::uint64_t)
    {
        return ara::core::Future<OutputTransferData>(ara::core::Result<OutputTransferData>{OutputTransferData{}});
    }

    ara::core::Future<OutputTransferExit> TransferExit(const TransferIdType&)
    {
        return ara::core::Future<OutputTransferExit>(ara::core::Result<OutputTransferExit>{OutputTransferExit{}});
    }

    ara::core::Future<OutputProcessSwPackage> ProcessSwPackage(const TransferIdType&)
    {
        return ara::core::Future<OutputProcessSwPackage>(ara::core::Result<OutputProcessSwPackage>{OutputProcessSwPackage{}});
    }

    ara::core::Future<OutputRevertProcessedSwPackages> RevertProcessedSwPackages()
    {
        return ara::core::Future<OutputRevertProcessedSwPackages>(ara::core::Result<OutputRevertProcessedSwPackages>{OutputRevertProcessedSwPackages{}});
    }

    ara::core::Future<OutputRollback> Rollback()
    {
        return ara::core::Future<OutputRollback>(ara::core::Result<OutputRollback>{OutputRollback{}});
    }

    ara::core::Future<OutputActivate> Activate()
    {
        return ara::core::Future<OutputActivate>(ara::core::Result<OutputActivate>{OutputActivate{}});
    }

    ara::core::Future<OutputFinish> Finish()
    {
        return ara::core::Future<OutputFinish>(ara::core::Result<OutputFinish>{OutputFinish{}});
    }

    ara::core::Future<OutputGetId> GetId()
    {
        return ara::core::Future<OutputGetId>(ara::core::Result<OutputGetId>{OutputGetId{}});
    }

    ara::core::Future<OutputGetSwClusterInfo> GetSwClusterInfo()
    {
        return ara::core::Future<OutputGetSwClusterInfo>(ara::core::Result<OutputGetSwClusterInfo>{OutputGetSwClusterInfo{}});
    }

    ara::core::Future<OutputGetSwClusterChangeInfo> GetSwClusterChangeInfo()
    {
        return ara::core::Future<OutputGetSwClusterChangeInfo>(ara::core::Result<OutputGetSwClusterChangeInfo>{OutputGetSwClusterChangeInfo{}});
    }

    ara::core::Future<OutputGetSwPackages> GetSwPackages()
    {
        return ara::core::Future<OutputGetSwPackages>(ara::core::Result<OutputGetSwPackages>{OutputGetSwPackages{}});
    }

    ara::core::Future<OutputDeleteTransfer> DeleteTransfer(const TransferIdType&)
    {
        return ara::core::Future<OutputDeleteTransfer>(ara::core::Result<OutputDeleteTransfer>{OutputDeleteTransfer{}});
    }

    ara::core::Future<OutputGetSwProcessProgress> GetSwProcessProgress(const TransferIdType&)
    {
        return ara::core::Future<OutputGetSwProcessProgress>(ara::core::Result<OutputGetSwProcessProgress>{OutputGetSwProcessProgress{}});
    }

    ara::core::Future<OutputCancel> Cancel(const TransferIdType&)
    {
        return ara::core::Future<OutputCancel>(ara::core::Result<OutputCancel>{OutputCancel{}});
    }

    ara::core::Future<OutputGetHistory> GetHistory(std::uint64_t, std::uint64_t)
    {
        return ara::core::Future<OutputGetHistory>(ara::core::Result<OutputGetHistory>{OutputGetHistory{}});
    }
};

}  // namespace proxy
}  // namespace pkgmgr
}  // namespace ucm
}  // namespace ara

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
using OutputTransferStart = ::ara::ucm::pkgmgr::OutputTransferStart;
using OutputTransferData = ::ara::ucm::pkgmgr::OutputTransferData;
using OutputTransferExit = ::ara::ucm::pkgmgr::OutputTransferExit;
using OutputProcessSwPackage = ::ara::ucm::pkgmgr::OutputProcessSwPackage;
using OutputRevertProcessedSwPackages = ::ara::ucm::pkgmgr::OutputRevertProcessedSwPackages;
using OutputRollback = ::ara::ucm::pkgmgr::OutputRollback;
using OutputActivate = ::ara::ucm::pkgmgr::OutputActivate;
using OutputFinish = ::ara::ucm::pkgmgr::OutputFinish;
using OutputGetId = ::ara::ucm::pkgmgr::OutputGetId;
using OutputGetSwClusterInfo = ::ara::ucm::pkgmgr::OutputGetSwClusterInfo;
using OutputGetSwClusterChangeInfo = ::ara::ucm::pkgmgr::OutputGetSwClusterChangeInfo;
using OutputGetSwPackages = ::ara::ucm::pkgmgr::OutputGetSwPackages;
using OutputDeleteTransfer = ::ara::ucm::pkgmgr::OutputDeleteTransfer;
using OutputGetSwProcessProgress = ::ara::ucm::pkgmgr::OutputGetSwProcessProgress;
using OutputCancel = ::ara::ucm::pkgmgr::OutputCancel;
using OutputGetHistory = ::ara::ucm::pkgmgr::OutputGetHistory;

namespace proxy
{
using PackageManagementProxy = ::ara::ucm::pkgmgr::proxy::PackageManagementProxy;
}

}  // namespace pkgmgr
}  // namespace ucm

namespace com
{
using FindServiceHandle = ::ara::com::FindServiceHandle;
using SubscriptionState = ::ara::com::SubscriptionState;

template <typename T>
using SamplePtr = ::ara::com::SamplePtr<T>;

template <typename T>
using ServiceHandleContainer = ::ara::com::ServiceHandleContainer<T>;
}  // namespace com

}  // namespace ara
}  // namespace bsw
}  // namespace bosch

#endif
