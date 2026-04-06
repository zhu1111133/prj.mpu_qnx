#ifndef UCMM_PROVIDER_ARA_UCM_UCMM_INCLUDES_STUB_H
#define UCMM_PROVIDER_ARA_UCM_UCMM_INCLUDES_STUB_H

#include "typesdefine.hpp"

namespace bosch
{
namespace bsw
{
namespace ara
{
namespace ucm
{
namespace vpkgmgr
{

using SwNameType = String;

struct SwNameVersionType
{
    String Name{};
    String Version{};
};

using SwNameVersionVectorType = Vector<SwNameVersionType>;
using TransferIdType = Vector<UInt8>;
using ByteVectorType = Vector<UInt8>;
using SafetyStatesVectorType = Vector<String>;
using SafetyConditionsVectorType = Vector<String>;
using UpgradeResultVectorType = Vector<UInt32>;

enum class TransferStateType : UInt8
{
    kIdle = 0U,
    kSyncing,
    kTransferring,
    kUpdating,
    kCancelling,
};

struct OutputSwPackageInventory
{
    SwNameVersionVectorType RequiredSoftwarePackages{};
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
    UInt32 BlockSize{0U};
};

struct OutputTransferVehiclePackage
{
    TransferIdType transfer_id{};
    UInt32 block_size{0U};
};

struct OutputTransferData
{
    ::bosch::bsw::ucmm::ApplicationErrorType error_code{::bosch::bsw::ucmm::ApplicationErrorType::Ok};
};

struct OutputTransferExit
{
    ::bosch::bsw::ucmm::ApplicationErrorType error_code{::bosch::bsw::ucmm::ApplicationErrorType::Ok};
};

struct OutputDeleteTransfer
{
    ::bosch::bsw::ucmm::ApplicationErrorType error_code{::bosch::bsw::ucmm::ApplicationErrorType::Ok};
};

struct OutputCancel
{
    ::bosch::bsw::ucmm::ApplicationErrorType error_code{::bosch::bsw::ucmm::ApplicationErrorType::Ok};
};

struct CampaignHistoryType
{
    struct Item
    {
        UInt16 FailureError{0U};
    };

    struct HistoryVectorContainer
    {
        Vector<Item> HistoryVector{};
    };

    HistoryVectorContainer HistoryVector{};
};

struct OutputGetCampaignHistory
{
    CampaignHistoryType CampaignHistory{};
};

struct OutputAllowCampaign
{
    ::bosch::bsw::ucmm::ApplicationErrorType error_code{::bosch::bsw::ucmm::ApplicationErrorType::Ok};
};

struct OutputCancelCampaign
{
    ::bosch::bsw::ucmm::ApplicationErrorType error_code{::bosch::bsw::ucmm::ApplicationErrorType::Ok};
};

struct OutputGetUpgradeResult
{
    UpgradeResultVectorType result{};
};

struct OutputActivate
{
    ::bosch::bsw::ucmm::ApplicationErrorType error_code{::bosch::bsw::ucmm::ApplicationErrorType::Ok};
};

struct OutputFinish
{
    ::bosch::bsw::ucmm::ApplicationErrorType error_code{::bosch::bsw::ucmm::ApplicationErrorType::Ok};
};

struct OutputRevert
{
    ::bosch::bsw::ucmm::ApplicationErrorType error_code{::bosch::bsw::ucmm::ApplicationErrorType::Ok};
};

struct OutputRollback
{
    ::bosch::bsw::ucmm::ApplicationErrorType error_code{::bosch::bsw::ucmm::ApplicationErrorType::Ok};
};

namespace skeleton
{
class VehiclePackageManagementSkeleton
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

    VehiclePackageManagementSkeleton(const com::InstanceIdentifier&, com::MethodCallProcessingMode)
    {
    }

    virtual ~VehiclePackageManagementSkeleton() = default;

    virtual core::Future<OutputSwPackageInventory> SwPackageInventory(const SwNameVersionVectorType) = 0;
    virtual core::Future<OutputGetSwClusterInfo> GetSwClusterInfo(void) = 0;
    virtual core::Future<OutputGetSwPackages> GetSwPackages(void) = 0;
    virtual core::Future<OutputTransferStart> TransferStart(const SwNameType) = 0;
    virtual core::Future<OutputTransferVehiclePackage> TransferVehiclePackage(const uint64_t) = 0;
    virtual core::Future<OutputTransferData> TransferData(const TransferIdType, const ByteVectorType, const uint64_t) = 0;
    virtual core::Future<OutputTransferExit> TransferExit(const TransferIdType) = 0;
    virtual core::Future<OutputDeleteTransfer> DeleteTransfer(const TransferIdType) = 0;
    virtual core::Future<OutputCancel> Cancel(const TransferIdType) = 0;
    virtual core::Future<OutputGetCampaignHistory> GetCampaignHistory(const uint64_t, const uint64_t) = 0;
    virtual core::Future<OutputAllowCampaign> AllowCampaign(void) = 0;
    virtual core::Future<OutputCancelCampaign> CancelCampaign(const bool) = 0;
    virtual core::Future<OutputGetUpgradeResult> GetUpgradeResult() = 0;
    virtual core::Future<OutputActivate> Activate() = 0;
    virtual core::Future<OutputFinish> Finish() = 0;
    virtual core::Future<OutputRevert> Revert() = 0;
    virtual core::Future<OutputRollback> Rollback() = 0;

    bool OfferService()
    {
        return true;
    }

    void StopOfferService()
    {
    }

    Field<TransferStateType> TransferState{};
    Field<SwNameVersionType> RequestedPackage{};
    Field<SafetyStatesVectorType> SafetyState{};
    Field<SafetyConditionsVectorType> SafetyConditions{};
};
}  // namespace skeleton

}  // namespace vpkgmgr
}  // namespace ucm
}  // namespace ara

namespace ucmm
{
using SwNameType = ara::ucm::vpkgmgr::SwNameType;
using SwNameVersionType = ara::ucm::vpkgmgr::SwNameVersionType;
using SwNameVersionVectorType = ara::ucm::vpkgmgr::SwNameVersionVectorType;
using TransferIdType = ara::ucm::vpkgmgr::TransferIdType;
using ByteVectorType = ara::ucm::vpkgmgr::ByteVectorType;
using SafetyStatesVectorType = ara::ucm::vpkgmgr::SafetyStatesVectorType;
using SafetyConditionsVectorType = ara::ucm::vpkgmgr::SafetyConditionsVectorType;
using UpgradeResultVectorType = ara::ucm::vpkgmgr::UpgradeResultVectorType;
using TransferStateType = ara::ucm::vpkgmgr::TransferStateType;
}  // namespace ucmm

}  // namespace bsw
}  // namespace bosch

#endif
