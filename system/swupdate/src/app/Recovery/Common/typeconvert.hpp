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

/// @file         src/app/otaclient/Common/typeconvert.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       IGE1SZH
/// @version
/// @remarks

#ifndef TYPECONVERT_HPP
#define TYPECONVERT_HPP

#include "upgradehistory.hpp"
#include "message_web.hpp"

namespace bosch
{
namespace bsw
{
namespace recovery
{
inline WebGetResultInd::WebGetResultDef upgradeResultType2WebResult(swupdate::com::UpgradeResultType upgradeResult)
{
    const static Map<swupdate::com::UpgradeResultType, WebGetResultInd::WebGetResultDef> daResultMap{
        {swupdate::com::UpgradeResultType::kTransferring, WebGetResultInd::WebGetResultDef::kUpgrading},
        {swupdate::com::UpgradeResultType::kTransferSucceed, WebGetResultInd::WebGetResultDef::kUpgrading},
        {swupdate::com::UpgradeResultType::kTransferFailed, WebGetResultInd::WebGetResultDef::kFailed},
        {swupdate::com::UpgradeResultType::kPreInstalling, WebGetResultInd::WebGetResultDef::kVerify},
        {swupdate::com::UpgradeResultType::kPreInstallSucceed, WebGetResultInd::WebGetResultDef::kVerify},
        {swupdate::com::UpgradeResultType::kPreInstallFailed, WebGetResultInd::WebGetResultDef::kFailed},
        {swupdate::com::UpgradeResultType::kInstalling, WebGetResultInd::WebGetResultDef::kUpgrading},
        {swupdate::com::UpgradeResultType::kInstallSucceed, WebGetResultInd::WebGetResultDef::kUpgrading},
        {swupdate::com::UpgradeResultType::kInstallFailed, WebGetResultInd::WebGetResultDef::kFailed},
        {swupdate::com::UpgradeResultType::kVerifying, WebGetResultInd::WebGetResultDef::kUpgrading},
        {swupdate::com::UpgradeResultType::kVerifySucceed, WebGetResultInd::WebGetResultDef::kSucceed},
        {swupdate::com::UpgradeResultType::kVerifyFailed, WebGetResultInd::WebGetResultDef::kFailed},
        {swupdate::com::UpgradeResultType::kActivating, WebGetResultInd::WebGetResultDef::kUpgrading},
        {swupdate::com::UpgradeResultType::kActivateSucceed, WebGetResultInd::WebGetResultDef::kSucceed},  // for OTAClient, kActivateSucceed is the last state
        {swupdate::com::UpgradeResultType::kActivateFailed, WebGetResultInd::WebGetResultDef::kFailed},
        {swupdate::com::UpgradeResultType::kCloning, WebGetResultInd::WebGetResultDef::kUpgrading},
        {swupdate::com::UpgradeResultType::kCloneSucceed, WebGetResultInd::WebGetResultDef::kSucceed},
        {swupdate::com::UpgradeResultType::kCloneFailed, WebGetResultInd::WebGetResultDef::kFailed},
        {swupdate::com::UpgradeResultType::kReverting, WebGetResultInd::WebGetResultDef::kUpgrading},
        {swupdate::com::UpgradeResultType::kRevertSucceed, WebGetResultInd::WebGetResultDef::kSucceed},  // for revert case, return succeed to user, user would compare software version to find out if update succeed
        {swupdate::com::UpgradeResultType::kRevertFailed, WebGetResultInd::WebGetResultDef::kFailed},
        {swupdate::com::UpgradeResultType::kRollbacking, WebGetResultInd::WebGetResultDef::kUpgrading},
        {swupdate::com::UpgradeResultType::kRollbackSucceed, WebGetResultInd::WebGetResultDef::kUpgrading},
        {swupdate::com::UpgradeResultType::kRollbackFailed, WebGetResultInd::WebGetResultDef::kFailed},
        {swupdate::com::UpgradeResultType::kOtherFailures, WebGetResultInd::WebGetResultDef::kFailed},
        {swupdate::com::UpgradeResultType::kInvalid, WebGetResultInd::WebGetResultDef::kInvalid},
        {swupdate::com::UpgradeResultType::kIdle, WebGetResultInd::WebGetResultDef::kConnecting},
    };
    const auto& it = daResultMap.find(upgradeResult);
    if (it != daResultMap.end()) {
        return it->second;
    }
    return WebGetResultInd::WebGetResultDef::kFailed;
}

}  // namespace recovery
}  // namespace bsw
}  // namespace bosch

#endif