/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================

/// @file         src/app/Ucmm/Common/aratypesconvert.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       IGE1SZH
/// @version
/// @remarks

#ifndef ARATYPESCONVERT_VDI_HPP
#define ARATYPESCONVERT_VDI_HPP

#include "aratypes.hpp"
#include "ara/ara_vdi_includes.hpp" /*PRQA S 1012 ++*/
#include "typesconvert.hpp"

/* BEGIN AUTO-GENERATED QAC SUPPRESSIONS */
/* PRQA S 1050, 2981 # justified deviation: legacy code, risk assessed, tracked in ticket XYZ */
/* PRQA L:2981 # (optional) re-enable last rule; remove or adjust as needed */
/* generated: 2026-03-03 14:50:50 */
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



inline SwDescType swDescTypeConvert2AraCom(const ARATypes::SwDescType& source)
{
    SwDescType target{};
    target.Name = source.Name;
    target.Version = source.Version;
    target.TypeApproval = source.TypeApproval;
    target.License = source.License;
    target.ReleaseNotes = source.ReleaseNotes;
    target.Size = source.Size;
    return target;
}

// end convert from ARATypes types to hadl

}  // namespace ucmm
}  // namespace bsw
}  // namespace bosch

#endif
