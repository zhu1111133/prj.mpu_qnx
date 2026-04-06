#ifndef UCMM_PROVIDER_ARATYPESCONVERT_VPKG_STUB_HPP
#define UCMM_PROVIDER_ARATYPESCONVERT_VPKG_STUB_HPP

#include "ara/ara_ucm_ucmm_includes.h"

namespace bosch
{
namespace bsw
{
namespace ucmm
{
namespace ARATypes
{
using SwNameVersionVectorType = ara::ucm::vpkgmgr::SwNameVersionVectorType;
using TransferStateType = ara::ucm::vpkgmgr::TransferStateType;
using SafetyStatesVectorType = ara::ucm::vpkgmgr::SafetyStatesVectorType;
using SafetyConditionsVectorType = ara::ucm::vpkgmgr::SafetyConditionsVectorType;
using UpgradeResultVectorType = ara::ucm::vpkgmgr::UpgradeResultVectorType;
using CampaignHistoryType = ara::ucm::vpkgmgr::CampaignHistoryType;
}  // namespace ARATypes

inline SwNameVersionType swNameVersionTypeConvert(const SwNameVersionType& in)
{
    return in;
}

inline SwNameVersionType swNameVersionTypeConvert2AraCom(const SwNameVersionType& in)
{
    return in;
}

inline ara::ucm::vpkgmgr::CampaignHistoryType campaignHistoryTypeConvert2Aracom(const ara::ucm::vpkgmgr::CampaignHistoryType& in)
{
    return in;
}

}  // namespace ucmm
}  // namespace bsw
}  // namespace bosch

#endif
