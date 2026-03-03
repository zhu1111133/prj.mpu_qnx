//
// Created by xqu7sgh on 7/20/24.
//

#ifndef ARATYPESCONVERT_VPKG_HPP
#define ARATYPESCONVERT_VPKG_HPP
#include "aratypes.hpp"
#include "ara/ara_vpkgmgr_includes.hpp" /*PRQA S 1012 ++*/
#include "typesconvert.hpp"

/* BEGIN AUTO-GENERATED QAC SUPPRESSIONS */
/* PRQA S 1050, 2981 # justified deviation: legacy code, risk assessed, tracked in ticket XYZ */
/* PRQA L:2981 # (optional) re-enable last rule; remove or adjust as needed */
/* generated: 2026-03-03 10:55:55 */
/* END AUTO-GENERATED QAC SUPPRESSIONS */

namespace bosch
{
namespace bsw
{
namespace ucmm
{
// convert from hadl types to ARATypes
inline ARATypes::UCMStepErrorType uCMStepErrorTypeConvert(const UCMStepErrorType& source)
{
    ARATypes::UCMStepErrorType target{};
    target.Id = source.Id;
    target.SoftwarePackageStep = swupdate::utl::enumTypeConvert<SoftwarePackageStepType, ARATypes::SoftwarePackageStepType>(source.SoftwarePackageStep);
    target.ReturnedError = source.ReturnedError;
    return target;
}

inline ARATypes::CampaignErrorType campaignErrorTypeConvert(const CampaignErrorType& source)
{
    ARATypes::CampaignErrorType target{};
    target.CampaignFailure = swupdate::utl::enumTypeConvert<CampaignFailureType, ARATypes::CampaignFailureType>(source.CampaignFailure);
    target.UCMStepError = uCMStepErrorTypeConvert(source.UCMStepError);
    return target;
}

inline ARATypes::GetHistoryType getHistoryTypeConvert(const GetHistoryType& source)
{
    ARATypes::GetHistoryType target{};
    target.Time = source.Time;
    target.Name = source.Name;
    target.Version = source.Version;
    target.Action = swupdate::utl::enumTypeConvert<ActionType, ARATypes::ActionType>(source.Action);
    target.Resolution = swupdate::utl::enumTypeConvert<ResultType, ARATypes::ResultType>(source.Resolution);
    target.FailureError = source.FailureError;
    return target;
}

inline ARATypes::HistoryVectorType historyVectorTypeConvert(const HistoryVectorType& source)
{
    ARATypes::HistoryVectorType target{};
    target.Id = source.Id;
    target.HistoryVector = swupdate::utl::vectorTypeConvert<GetHistoryVectorType, ARATypes::GetHistoryVectorType>(source.HistoryVector, &getHistoryTypeConvert);
    return target;
}

inline ARATypes::CampaignHistoryType campaignHistoryTypeConvert(const CampaignHistoryType& source)
{
    ARATypes::CampaignHistoryType target{};
    target.CampaignError = campaignErrorTypeConvert(source.CampaignError);
    target.HistoryVector = historyVectorTypeConvert(source.HistoryVector);
    return target;
}

inline ARATypes::SwPackageInfoType swPackageInfoTypeConvert(const SwPackageInfoType& source)
{
    ARATypes::SwPackageInfoType target{};
    target.Name = source.Name;
    target.Version = source.Version;
    target.TransferID = swupdate::utl::arrayTypeConvert<TransferIdType, ARATypes::TransferIdType>(source.TransferID);
    target.ConsecutiveBlocksReceived = source.ConsecutiveBlocksReceived;
    target.ConsecutiveBytesReceived = source.ConsecutiveBytesReceived;
    target.State = swupdate::utl::enumTypeConvert<SwPackageStateType, ARATypes::SwPackageStateType>(source.State);
    return target;
}

inline ARATypes::SwNameVersionType swNameVersionTypeConvert(const SwNameVersionType& source)
{
    ARATypes::SwNameVersionType target{};
    target.Name = source.Name;
    target.Version = source.Version;
    return target;
}

inline ARATypes::SwClusterInfoType swClusterInfoTypeConvert(const SwClusterInfoType& source)
{
    ARATypes::SwClusterInfoType target{};
    target.Name = source.Name;
    target.Version = source.Version;
    target.State = swupdate::utl::enumTypeConvert<SwClusterStateType, ARATypes::SwClusterStateType>(source.State);
    return target;
}

// end convert from hadl types to ARATypes

// convert from ARATypes to hadl tyeps
inline UCMStepErrorType uCMStepErrorTypeConvert2Aracom(const ARATypes::UCMStepErrorType& source)
{
    UCMStepErrorType target{};
    target.Id = source.Id;
    target.SoftwarePackageStep = swupdate::utl::enumTypeConvert<ARATypes::SoftwarePackageStepType, SoftwarePackageStepType>(source.SoftwarePackageStep);
    target.ReturnedError = source.ReturnedError;
    return target;
}

inline CampaignErrorType campaignErrorTypeConvert2Aracom(const ARATypes::CampaignErrorType& source)
{
    CampaignErrorType target{};
    target.CampaignFailure = swupdate::utl::enumTypeConvert<ARATypes::CampaignFailureType, CampaignFailureType>(source.CampaignFailure);
    target.UCMStepError = uCMStepErrorTypeConvert2Aracom(source.UCMStepError);
    return target;
}

inline GetHistoryType getHistoryTypeConvert2AraCom(const ARATypes::GetHistoryType& source)
{
    GetHistoryType target{};
    target.Time = source.Time;
    target.Name = source.Name;
    target.Version = source.Version;
    target.Action = swupdate::utl::enumTypeConvert<ARATypes::ActionType, ActionType>(source.Action);
    target.Resolution = swupdate::utl::enumTypeConvert<ARATypes::ResultType, ResultType>(source.Resolution);
    target.FailureError = source.FailureError;
    return target;
}

inline HistoryVectorType historyVectorTypeConvert2Aracom(const ARATypes::HistoryVectorType& source)
{
    HistoryVectorType target{};
    target.Id = source.Id;
    target.HistoryVector = swupdate::utl::vectorTypeConvert<ARATypes::GetHistoryVectorType, GetHistoryVectorType>(source.HistoryVector, &getHistoryTypeConvert2AraCom);
    return target;
}

inline CampaignHistoryType campaignHistoryTypeConvert2Aracom(const ARATypes::CampaignHistoryType& source)
{
    CampaignHistoryType target{};
    target.CampaignError = campaignErrorTypeConvert2Aracom(source.CampaignError);
    target.HistoryVector = historyVectorTypeConvert2Aracom(source.HistoryVector);
    return target;
}

inline SwPackageInfoType swPackageInfoTypeConvert2AraCom(const ARATypes::SwPackageInfoType& source)
{
    SwPackageInfoType target{};
    target.Name = source.Name;
    target.Version = source.Version;
    target.TransferID = swupdate::utl::arrayTypeConvert<ARATypes::TransferIdType, TransferIdType>(source.TransferID);
    target.ConsecutiveBlocksReceived = source.ConsecutiveBlocksReceived;
    target.ConsecutiveBytesReceived = source.ConsecutiveBytesReceived;
    target.State = swupdate::utl::enumTypeConvert<ARATypes::SwPackageStateType, SwPackageStateType>(source.State);
    return target;
}

inline SwNameVersionType swNameVersionTypeConvert2AraCom(const ARATypes::SwNameVersionType& source)
{
    SwNameVersionType target{};
    target.Name = source.Name;
    target.Version = source.Version;
    return target;
}

inline SwClusterInfoType swClusterInfoTypeConvert2AraCom(const ARATypes::SwClusterInfoType& source)
{
    SwClusterInfoType target{};
    target.Name = source.Name;
    target.Version = source.Version;
    target.State = swupdate::utl::enumTypeConvert<ARATypes::SwClusterStateType, SwClusterStateType>(source.State);
    return target;
}
}  // namespace ucmm
}  // namespace bsw
}  // namespace bosch
// end convert from ARATypes types to hadl
#endif  //ARATYPESCONVERT_VPKG_HPP
