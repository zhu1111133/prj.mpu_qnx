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
#include "message_da.hpp"
#include "message_diag.hpp"

namespace bosch
{
namespace bsw
{
namespace otaclient
{
inline DaGetResultInd::DaGetResultDef upgradeResultType2DaResult(swupdate::com::UpgradeResultType upgradeResult)
{
    /* PRQA S 2328 EOF # RB_DEVIATION_PJ-W3_qacpp_2328 */
    static const Map<swupdate::com::UpgradeResultType, DaGetResultInd::DaGetResultDef> daResultMap{
        {swupdate::com::UpgradeResultType::kTransferring, DaGetResultInd::DaGetResultDef::kUpgrading},
        {swupdate::com::UpgradeResultType::kTransferSucceed, DaGetResultInd::DaGetResultDef::kUpgrading},
        {swupdate::com::UpgradeResultType::kTransferFailed, DaGetResultInd::DaGetResultDef::kFailed},
        {swupdate::com::UpgradeResultType::kPreInstalling, DaGetResultInd::DaGetResultDef::kUpgrading},
        {swupdate::com::UpgradeResultType::kPreInstallSucceed, DaGetResultInd::DaGetResultDef::kUpgrading},
        {swupdate::com::UpgradeResultType::kPreInstallFailed, DaGetResultInd::DaGetResultDef::kFailed},
        {swupdate::com::UpgradeResultType::kInstalling, DaGetResultInd::DaGetResultDef::kUpgrading},
        {swupdate::com::UpgradeResultType::kInstallSucceed, DaGetResultInd::DaGetResultDef::kUpgrading},
        {swupdate::com::UpgradeResultType::kInstallFailed, DaGetResultInd::DaGetResultDef::kFailed},
        {swupdate::com::UpgradeResultType::kVerifying, DaGetResultInd::DaGetResultDef::kUpgrading},
        {swupdate::com::UpgradeResultType::kVerifySucceed, DaGetResultInd::DaGetResultDef::kUpgrading},
        {swupdate::com::UpgradeResultType::kVerifyFailed, DaGetResultInd::DaGetResultDef::kFailed},
        {swupdate::com::UpgradeResultType::kActivating, DaGetResultInd::DaGetResultDef::kUpgrading},
        {swupdate::com::UpgradeResultType::kActivateSucceed, DaGetResultInd::DaGetResultDef::kSucceed},  // for OTAClient, kActivateSucceed is the last state
        {swupdate::com::UpgradeResultType::kActivateFailed, DaGetResultInd::DaGetResultDef::kFailed},
        {swupdate::com::UpgradeResultType::kCloning, DaGetResultInd::DaGetResultDef::kUpgrading},     // not use for otaclient now
        {swupdate::com::UpgradeResultType::kCloneSucceed, DaGetResultInd::DaGetResultDef::kSucceed},  // not use for otaclient now
        {swupdate::com::UpgradeResultType::kCloneFailed, DaGetResultInd::DaGetResultDef::kFailed},    // not use for otaclient now
        {swupdate::com::UpgradeResultType::kReverting, DaGetResultInd::DaGetResultDef::kUpgrading},
        {swupdate::com::UpgradeResultType::kRevertSucceed, DaGetResultInd::DaGetResultDef::kSucceed},  // for revert case, return succeed to user, user would compare software version to find out if update succeed
        {swupdate::com::UpgradeResultType::kRevertFailed, DaGetResultInd::DaGetResultDef::kFailed},
        {swupdate::com::UpgradeResultType::kRollbacking, DaGetResultInd::DaGetResultDef::kUpgrading},
        {swupdate::com::UpgradeResultType::kRollbackSucceed, DaGetResultInd::DaGetResultDef::kUpgrading},
        {swupdate::com::UpgradeResultType::kRollbackFailed, DaGetResultInd::DaGetResultDef::kFailed},
        {swupdate::com::UpgradeResultType::kOtherFailures, DaGetResultInd::DaGetResultDef::kFailed},
        {swupdate::com::UpgradeResultType::kInvalid, DaGetResultInd::DaGetResultDef::kInvalid},
        {swupdate::com::UpgradeResultType::kIdle, DaGetResultInd::DaGetResultDef::kInit},
        {swupdate::com::UpgradeResultType::kFinalSucceed, DaGetResultInd::DaGetResultDef::kInit},  // not use for OTA now
    };
    const auto& it = daResultMap.find(upgradeResult);
    if (it != daResultMap.end()) {
        return it->second;
    }
    return DaGetResultInd::DaGetResultDef::kInvalid;
}

inline DiagGetResultInd::DiagGetResultDef upgradeResultType2DiagResult(swupdate::com::UpgradeResultType upgradeResult, bool enableRollback, bool startedActivate)
{
    // diag upgrade result values:
    // 00 - upgrade success
    // 01 - other failures
    // 02 - installing
    // 03 - verifying(activating)
    // 04 - install failed
    // 05 - verify failed(activate failed)
    static Map<swupdate::com::UpgradeResultType, DiagGetResultInd::DiagGetResultDef> diagResultMap{
        {swupdate::com::UpgradeResultType::kTransferring, DiagGetResultInd::DiagGetResultDef::kInstalling},
        {swupdate::com::UpgradeResultType::kTransferSucceed, DiagGetResultInd::DiagGetResultDef::kInstalling},
        {swupdate::com::UpgradeResultType::kTransferFailed, DiagGetResultInd::DiagGetResultDef::kInstallFailed},
        {swupdate::com::UpgradeResultType::kPreInstalling, DiagGetResultInd::DiagGetResultDef::kInstalling},
        {swupdate::com::UpgradeResultType::kPreInstallSucceed, DiagGetResultInd::DiagGetResultDef::kInstalling},
        {swupdate::com::UpgradeResultType::kPreInstallFailed, DiagGetResultInd::DiagGetResultDef::kInstallFailed},
        {swupdate::com::UpgradeResultType::kInstalling, DiagGetResultInd::DiagGetResultDef::kInstalling},
        {swupdate::com::UpgradeResultType::kInstallSucceed, DiagGetResultInd::DiagGetResultDef::kInstallSucceed},
        {swupdate::com::UpgradeResultType::kInstallFailed, DiagGetResultInd::DiagGetResultDef::kInstallFailed},
        // following states are under system restarts
        {swupdate::com::UpgradeResultType::kVerifying, DiagGetResultInd::DiagGetResultDef::kVerifying},
        {swupdate::com::UpgradeResultType::kVerifySucceed, DiagGetResultInd::DiagGetResultDef::kVerifying},
        {swupdate::com::UpgradeResultType::kVerifyFailed, DiagGetResultInd::DiagGetResultDef::kVerifyFailed},
        {swupdate::com::UpgradeResultType::kActivating, DiagGetResultInd::DiagGetResultDef::kVerifying},
        {swupdate::com::UpgradeResultType::kActivateSucceed, DiagGetResultInd::DiagGetResultDef::kVerifying},  // return kVerifying for DoIp
        {swupdate::com::UpgradeResultType::kActivateFailed, DiagGetResultInd::DiagGetResultDef::kVerifyFailed},
        {swupdate::com::UpgradeResultType::kCloning, DiagGetResultInd::DiagGetResultDef::kVerifying},            // not use for otaclient now
        {swupdate::com::UpgradeResultType::kCloneSucceed, DiagGetResultInd::DiagGetResultDef::kInstallSucceed},  // not use for otaclient now
        {swupdate::com::UpgradeResultType::kCloneFailed, DiagGetResultInd::DiagGetResultDef::kOtherFailures},    // not use for otaclient now
        {swupdate::com::UpgradeResultType::kReverting, DiagGetResultInd::DiagGetResultDef::kVerifying},
        {swupdate::com::UpgradeResultType::kRevertSucceed, DiagGetResultInd::DiagGetResultDef::kOtherFailures},
        {swupdate::com::UpgradeResultType::kRevertFailed, DiagGetResultInd::DiagGetResultDef::kOtherFailures},
        {swupdate::com::UpgradeResultType::kRollbacking, DiagGetResultInd::DiagGetResultDef::kVerifying},
        {swupdate::com::UpgradeResultType::kRollbackSucceed, DiagGetResultInd::DiagGetResultDef::kVerifying},
        {swupdate::com::UpgradeResultType::kRollbackFailed, DiagGetResultInd::DiagGetResultDef::kOtherFailures},
        {swupdate::com::UpgradeResultType::kOtherFailures, DiagGetResultInd::DiagGetResultDef::kOtherFailures},
        {swupdate::com::UpgradeResultType::kInvalid, DiagGetResultInd::DiagGetResultDef::kInvalid},
        {swupdate::com::UpgradeResultType::kIdle, DiagGetResultInd::DiagGetResultDef::kInvalid},
        {swupdate::com::UpgradeResultType::kFinalSucceed, DiagGetResultInd::DiagGetResultDef::kInstallSucceed},
    };

    static Map<swupdate::com::UpgradeResultType, DiagGetResultInd::DiagGetResultDef> enableRollbackDiagResultMap{
        {swupdate::com::UpgradeResultType::kTransferring, DiagGetResultInd::DiagGetResultDef::kInstalling},
        {swupdate::com::UpgradeResultType::kTransferSucceed, DiagGetResultInd::DiagGetResultDef::kInstalling},
        {swupdate::com::UpgradeResultType::kTransferFailed, DiagGetResultInd::DiagGetResultDef::kInstallFailed},
        {swupdate::com::UpgradeResultType::kPreInstalling, DiagGetResultInd::DiagGetResultDef::kInstalling},
        {swupdate::com::UpgradeResultType::kPreInstallSucceed, DiagGetResultInd::DiagGetResultDef::kInstalling},
        {swupdate::com::UpgradeResultType::kPreInstallFailed, DiagGetResultInd::DiagGetResultDef::kInstallFailed},
        {swupdate::com::UpgradeResultType::kInstalling, DiagGetResultInd::DiagGetResultDef::kInstalling},
        {swupdate::com::UpgradeResultType::kInstallSucceed, DiagGetResultInd::DiagGetResultDef::kInstallSucceed},
        {swupdate::com::UpgradeResultType::kInstallFailed, DiagGetResultInd::DiagGetResultDef::kInstalling},
        // following states are under system restarts
        {swupdate::com::UpgradeResultType::kVerifying, DiagGetResultInd::DiagGetResultDef::kVerifying},
        {swupdate::com::UpgradeResultType::kVerifySucceed, DiagGetResultInd::DiagGetResultDef::kVerifying},
        {swupdate::com::UpgradeResultType::kVerifyFailed, DiagGetResultInd::DiagGetResultDef::kVerifying},
        {swupdate::com::UpgradeResultType::kActivating, DiagGetResultInd::DiagGetResultDef::kVerifying},
        {swupdate::com::UpgradeResultType::kActivateSucceed, DiagGetResultInd::DiagGetResultDef::kVerifying},  // return kVerifying for DoIp
        {swupdate::com::UpgradeResultType::kActivateFailed, DiagGetResultInd::DiagGetResultDef::kVerifying},
        {swupdate::com::UpgradeResultType::kCloning, DiagGetResultInd::DiagGetResultDef::kVerifying},          // not use for otaclient now
        {swupdate::com::UpgradeResultType::kCloneSucceed, DiagGetResultInd::DiagGetResultDef::kVerifying},     // not use for otaclient now
        {swupdate::com::UpgradeResultType::kCloneFailed, DiagGetResultInd::DiagGetResultDef::kOtherFailures},  // not use for otaclient now
        {swupdate::com::UpgradeResultType::kReverting, DiagGetResultInd::DiagGetResultDef::kVerifying},
        {swupdate::com::UpgradeResultType::kRevertSucceed, DiagGetResultInd::DiagGetResultDef::kOtherFailures},  // for DoIP, return failed to user though revert succeed
        {swupdate::com::UpgradeResultType::kRevertFailed, DiagGetResultInd::DiagGetResultDef::kOtherFailures},
        {swupdate::com::UpgradeResultType::kRollbacking, DiagGetResultInd::DiagGetResultDef::kVerifying},
        {swupdate::com::UpgradeResultType::kRollbackSucceed, DiagGetResultInd::DiagGetResultDef::kVerifying},
        {swupdate::com::UpgradeResultType::kRollbackFailed, DiagGetResultInd::DiagGetResultDef::kOtherFailures},
        {swupdate::com::UpgradeResultType::kOtherFailures, DiagGetResultInd::DiagGetResultDef::kOtherFailures},
        {swupdate::com::UpgradeResultType::kInvalid, DiagGetResultInd::DiagGetResultDef::kInvalid},
        {swupdate::com::UpgradeResultType::kIdle, DiagGetResultInd::DiagGetResultDef::kInvalid},
        {swupdate::com::UpgradeResultType::kFinalSucceed, DiagGetResultInd::DiagGetResultDef::kInstallSucceed},
    };

    // Workaround for reverting convert:
    // return kInstalling if revert happens during installing process
    // return kVerifying if revert happens during activating process
    if (upgradeResult == swupdate::com::UpgradeResultType::kReverting) {
        if (startedActivate) {
            return DiagGetResultInd::DiagGetResultDef::kVerifying;
        }
        else {
            return DiagGetResultInd::DiagGetResultDef::kInstalling;
        }
    }

    auto& resultMap = (enableRollback ? enableRollbackDiagResultMap : diagResultMap);
    const auto& it = resultMap.find(upgradeResult);
    if (it != resultMap.end()) {
        return it->second;
    }
    return DiagGetResultInd::DiagGetResultDef::kInvalid;
}

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch

#endif
