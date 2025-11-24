#pragma once
#ifndef ARA_UCM_VPKGMGR_VEHICLEPACKAGEMANAGEMENT_COMMON_H_INCLUDED
#define ARA_UCM_VPKGMGR_VEHICLEPACKAGEMANAGEMENT_COMMON_H_INCLUDED

#include <cstdint>
#include <vector>
#include <array>
#include <memory>

namespace ara {
namespace ucm {
namespace vpkgmgr {

using ApplicationErrorType      = std::uint32_t;
using TransferIdType            = std::array<std::uint8_t,16>;
using ByteVectorType            = std::vector<std::uint8_t>;
using SwNameType                = std::string;
using StrongRevisionLabelString = std::string;

struct SwNameVersionType { SwNameType Name{}; StrongRevisionLabelString Version{}; };
using SwNameVersionVectorType  = std::vector<SwNameVersionType>;
struct SwClusterInfoType { std::string ClusterName{}; };
using SwClusterInfoVectorType  = std::vector<SwClusterInfoType>;
struct SwPackageInfoType { SwNameType Name{}; StrongRevisionLabelString Version{}; TransferIdType TransferID{}; };
using SwPackageInfoVectorType  = std::vector<SwPackageInfoType>;
using UpgradeResultVectorType  = std::vector<std::uint8_t>;
struct CampaignHistoryType { std::vector<std::uint8_t> History{}; };

struct OutputSwPackageInventory { SwNameVersionVectorType RequiredSoftwarePackages{}; };
struct OutputAllowCampaign      { ApplicationErrorType error_code{}; };
struct OutputCancelCampaign     { ApplicationErrorType error_code{}; };
struct OutputGetSwClusterInfo   { SwClusterInfoVectorType swcluster_info{}; };
struct OutputGetSwPackages      { SwPackageInfoVectorType swpackage_info{}; };
struct OutputTransferStart      { TransferIdType transfer_id{}; std::uint32_t BlockSize{}; };
struct OutputTransferVehiclePackage { TransferIdType transfer_id{}; std::uint32_t block_size{}; };
struct OutputTransferData       { ApplicationErrorType error_code{}; };
struct OutputTransferExit       { ApplicationErrorType error_code{}; };
struct OutputDeleteTransfer     { ApplicationErrorType error_code{}; };
struct OutputCancel             { ApplicationErrorType error_code{}; };
struct OutputGetCampaignHistory { CampaignHistoryType CampaignHistory{}; };
struct OutputGetUpgradeResult   { UpgradeResultVectorType result{}; };
struct OutputActivate           { ApplicationErrorType error_code{}; };
struct OutputFinish             { ApplicationErrorType error_code{}; };
struct OutputRevert             { ApplicationErrorType error_code{}; };
struct OutputRollback           { ApplicationErrorType error_code{}; };

class VehiclePackageManagement {
public:
    static std::uint64_t GetServiceIdentifier() {
        return 0xAABBCCDDEEFF0011ULL;
    }
};

} // namespace vpkgmgr
} // namespace ucm
} // namespace ara

#endif