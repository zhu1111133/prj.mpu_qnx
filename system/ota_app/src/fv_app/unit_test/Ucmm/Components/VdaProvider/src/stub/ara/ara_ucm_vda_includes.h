#ifndef UCMM_VDA_PROVIDER_ARA_UCM_VDA_INCLUDES_H
#define UCMM_VDA_PROVIDER_ARA_UCM_VDA_INCLUDES_H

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
using String = ::bosch::bsw::ara::core::String;
using StringView = ::bosch::bsw::ara::core::StringView;

template <typename T, typename E = ErrorCode>
using Future = ::bosch::bsw::ara::core::Future<T, E>;

template <typename T, typename E = ErrorCode>
using Promise = ::bosch::bsw::ara::core::Promise<T, E>;

template <typename... Ts>
using Variant = ::bosch::bsw::ara::core::Variant<Ts...>;

using ::bosch::bsw::ara::core::get;
}  // namespace core

namespace com
{
using InstanceIdentifier = ::bosch::bsw::ara::com::InstanceIdentifier;
using MethodCallProcessingMode = ::bosch::bsw::ara::com::MethodCallProcessingMode;
}  // namespace com

namespace ucm
{
namespace pkgmgr
{
namespace vdi
{
using SafetyConditionsVectorType = ::bosch::bsw::ucmm::SafetyConditionsVectorType;
using SafetyStatesType = ::bosch::bsw::ucmm::SafetyStatesType;
using SafetyStatesVectorType = ::bosch::bsw::ucmm::SafetyStatesVectorType;
using CampaignStateType = ::bosch::bsw::ucmm::CampaignStateType;
using SwDescVectorType = ::bosch::bsw::ucmm::SwDescVectorType;
using CampaignHistoryType = ::bosch::bsw::ucmm::CampaignHistoryType;
using ApplicationErrorType = ::bosch::bsw::ucmm::ApplicationErrorType;

struct OutputCancelCampaign
{
    ApplicationErrorType error_code{ApplicationErrorType::Ok};
};
struct OutputAllowCampaign
{
    ApplicationErrorType error_code{ApplicationErrorType::Ok};
};
struct OutputDriverApproval
{
    ApplicationErrorType error_code{ApplicationErrorType::Ok};
};
struct OutputGetCampaignHistory
{
    CampaignHistoryType history{};
};
struct OutputGetSwClusterDescription
{
    SwDescVectorType SoftwareClusterDescriptions{};
};
struct OutputGetSwPackageDescription
{
    SwDescVectorType Packages{};
};
struct OutputGetSwProcessProgress
{
    std::uint8_t progress{0U};
};
struct OutputGetSwTransferProgress
{
    std::uint8_t progress{0U};
};

class VehicleDriverApplication
{
};

namespace skeleton
{
class VehicleDriverApplicationSkeleton
{
public:
    template <typename T>
    struct Field
    {
        bool Update(const T&)
        {
            return true;
        }
    };

    VehicleDriverApplicationSkeleton(const ::ara::com::InstanceIdentifier&, ::ara::com::MethodCallProcessingMode)
    {
    }

    virtual ~VehicleDriverApplicationSkeleton() = default;

    virtual ::ara::core::Future<OutputCancelCampaign> CancelCampaign(const bool) = 0;
    virtual ::ara::core::Future<OutputAllowCampaign> AllowCampaign(void) = 0;
    virtual ::ara::core::Future<OutputDriverApproval> DriverApproval(const bool, const SafetyStatesVectorType) = 0;
    virtual ::ara::core::Future<OutputGetCampaignHistory> GetCampaignHistory(const std::uint64_t, const std::uint64_t) = 0;
    virtual ::ara::core::Future<OutputGetSwClusterDescription> GetSwClusterDescription(void) = 0;
    virtual ::ara::core::Future<OutputGetSwPackageDescription> GetSwPackageDescription(void) = 0;
    virtual ::ara::core::Future<OutputGetSwProcessProgress> GetSwProcessProgress(void) = 0;
    virtual ::ara::core::Future<OutputGetSwTransferProgress> GetSwTransferProgress(void) = 0;

    bool OfferService()
    {
        return true;
    }

    void StopOfferService()
    {
    }

    Field<SafetyConditionsVectorType> SafetyConditions{};
    Field<bool> ApprovalRequired{};
    Field<CampaignStateType> CampaignState{};
    Field<SafetyStatesVectorType> SafetyState{};
};
}  // namespace skeleton

}  // namespace vdi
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
namespace vdi
{
using SafetyConditionsVectorType = ::ara::ucm::pkgmgr::vdi::SafetyConditionsVectorType;
using SafetyStatesType = ::ara::ucm::pkgmgr::vdi::SafetyStatesType;
using SafetyStatesVectorType = ::ara::ucm::pkgmgr::vdi::SafetyStatesVectorType;
using CampaignStateType = ::ara::ucm::pkgmgr::vdi::CampaignStateType;
using SwDescVectorType = ::ara::ucm::pkgmgr::vdi::SwDescVectorType;
using CampaignHistoryType = ::ara::ucm::pkgmgr::vdi::CampaignHistoryType;
using ApplicationErrorType = ::ara::ucm::pkgmgr::vdi::ApplicationErrorType;

using OutputCancelCampaign = ::ara::ucm::pkgmgr::vdi::OutputCancelCampaign;
using OutputAllowCampaign = ::ara::ucm::pkgmgr::vdi::OutputAllowCampaign;
using OutputDriverApproval = ::ara::ucm::pkgmgr::vdi::OutputDriverApproval;
using OutputGetCampaignHistory = ::ara::ucm::pkgmgr::vdi::OutputGetCampaignHistory;
using OutputGetSwClusterDescription = ::ara::ucm::pkgmgr::vdi::OutputGetSwClusterDescription;
using OutputGetSwPackageDescription = ::ara::ucm::pkgmgr::vdi::OutputGetSwPackageDescription;
using OutputGetSwProcessProgress = ::ara::ucm::pkgmgr::vdi::OutputGetSwProcessProgress;
using OutputGetSwTransferProgress = ::ara::ucm::pkgmgr::vdi::OutputGetSwTransferProgress;

using VehicleDriverApplication = ::ara::ucm::pkgmgr::vdi::VehicleDriverApplication;

namespace skeleton
{
using VehicleDriverApplicationSkeleton = ::ara::ucm::pkgmgr::vdi::skeleton::VehicleDriverApplicationSkeleton;
}  // namespace skeleton

}  // namespace vdi
}  // namespace pkgmgr
}  // namespace ucm
}  // namespace ara
}  // namespace bsw
}  // namespace bosch

#endif
