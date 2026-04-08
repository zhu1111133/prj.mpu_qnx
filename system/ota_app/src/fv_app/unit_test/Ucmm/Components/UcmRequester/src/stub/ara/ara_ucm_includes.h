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
    static inline bool s_returnError{false};
    static inline ApplicationErrorsType s_outputErrorCode{ApplicationErrorsType::Ok};
    static inline std::string s_getIdValue{"ucm1"};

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
        static inline bool s_alreadySubscribed{false};
        static inline bool s_getReturnError{false};

        ara::com::SubscriptionState GetSubscriptionState() const
        {
            return s_alreadySubscribed ? ara::com::SubscriptionState::kSubscribed
                                       : ara::com::SubscriptionState::kNotSubscribed;
        }

        template <typename F>
        int SetReceiveHandler(F&& handler)
        {
            handler();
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
            if (s_getReturnError) {
                return ara::core::Future<PackageManagerStatusType>(
                    ara::core::Result<PackageManagerStatusType, ara::core::ErrorCode>::FromError(ara::core::ErrorCode(1)));
            }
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

    template <typename T>
    ara::core::Future<T> makeErrorFuture()
    {
        return ara::core::Future<T>(ara::core::Result<T, ara::core::ErrorCode>::FromError(ara::core::ErrorCode(1)));
    }

    template <typename T>
    ara::core::Future<T> makeOutputFuture(T out)
    {
        return ara::core::Future<T>(ara::core::Result<T>{std::move(out)});
    }

    ara::core::Future<OutputTransferStart> TransferStart(std::uint64_t)
    {
        if (s_returnError) { return makeErrorFuture<OutputTransferStart>(); }
        return makeOutputFuture(OutputTransferStart{});
    }

    ara::core::Future<OutputTransferData> TransferData(const TransferIdType&, const ByteVectorType&, std::uint64_t)
    {
        if (s_returnError) { return makeErrorFuture<OutputTransferData>(); }
        OutputTransferData out{}; out.error_code = s_outputErrorCode;
        return makeOutputFuture(std::move(out));
    }

    ara::core::Future<OutputTransferExit> TransferExit(const TransferIdType&)
    {
        if (s_returnError) { return makeErrorFuture<OutputTransferExit>(); }
        OutputTransferExit out{}; out.error_code = s_outputErrorCode;
        return makeOutputFuture(std::move(out));
    }

    ara::core::Future<OutputProcessSwPackage> ProcessSwPackage(const TransferIdType&)
    {
        if (s_returnError) { return makeErrorFuture<OutputProcessSwPackage>(); }
        OutputProcessSwPackage out{}; out.error_code = s_outputErrorCode;
        return makeOutputFuture(std::move(out));
    }

    ara::core::Future<OutputRevertProcessedSwPackages> RevertProcessedSwPackages()
    {
        if (s_returnError) { return makeErrorFuture<OutputRevertProcessedSwPackages>(); }
        OutputRevertProcessedSwPackages out{}; out.error_code = s_outputErrorCode;
        return makeOutputFuture(std::move(out));
    }

    ara::core::Future<OutputRollback> Rollback()
    {
        if (s_returnError) { return makeErrorFuture<OutputRollback>(); }
        OutputRollback out{}; out.error_code = s_outputErrorCode;
        return makeOutputFuture(std::move(out));
    }

    ara::core::Future<OutputActivate> Activate()
    {
        if (s_returnError) { return makeErrorFuture<OutputActivate>(); }
        OutputActivate out{}; out.error_code = s_outputErrorCode;
        return makeOutputFuture(std::move(out));
    }

    ara::core::Future<OutputFinish> Finish()
    {
        if (s_returnError) { return makeErrorFuture<OutputFinish>(); }
        OutputFinish out{}; out.error_code = s_outputErrorCode;
        return makeOutputFuture(std::move(out));
    }

    ara::core::Future<OutputGetId> GetId()
    {
        if (s_returnError) { return makeErrorFuture<OutputGetId>(); }
        OutputGetId out{}; out.get_id = s_getIdValue;
        return makeOutputFuture(std::move(out));
    }

    ara::core::Future<OutputGetSwClusterInfo> GetSwClusterInfo()
    {
        if (s_returnError) { return makeErrorFuture<OutputGetSwClusterInfo>(); }
        return makeOutputFuture(OutputGetSwClusterInfo{});
    }

    ara::core::Future<OutputGetSwClusterChangeInfo> GetSwClusterChangeInfo()
    {
        if (s_returnError) { return makeErrorFuture<OutputGetSwClusterChangeInfo>(); }
        return makeOutputFuture(OutputGetSwClusterChangeInfo{});
    }

    ara::core::Future<OutputGetSwPackages> GetSwPackages()
    {
        if (s_returnError) { return makeErrorFuture<OutputGetSwPackages>(); }
        return makeOutputFuture(OutputGetSwPackages{});
    }

    ara::core::Future<OutputDeleteTransfer> DeleteTransfer(const TransferIdType&)
    {
        if (s_returnError) { return makeErrorFuture<OutputDeleteTransfer>(); }
        OutputDeleteTransfer out{}; out.error_code = s_outputErrorCode;
        return makeOutputFuture(std::move(out));
    }

    ara::core::Future<OutputGetSwProcessProgress> GetSwProcessProgress(const TransferIdType&)
    {
        if (s_returnError) { return makeErrorFuture<OutputGetSwProcessProgress>(); }
        return makeOutputFuture(OutputGetSwProcessProgress{});
    }

    ara::core::Future<OutputCancel> Cancel(const TransferIdType&)
    {
        if (s_returnError) { return makeErrorFuture<OutputCancel>(); }
        OutputCancel out{}; out.error_code = s_outputErrorCode;
        return makeOutputFuture(std::move(out));
    }

    ara::core::Future<OutputGetHistory> GetHistory(std::uint64_t, std::uint64_t)
    {
        if (s_returnError) { return makeErrorFuture<OutputGetHistory>(); }
        return makeOutputFuture(OutputGetHistory{});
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
