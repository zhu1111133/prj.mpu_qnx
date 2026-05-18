

/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================

/// @file         src/lib/com/messageid.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#ifndef MESSAGEID_HPP
#define MESSAGEID_HPP
#include "eventinfo.hpp"
#include "typesdefine.hpp"
/* coverity[include_recursion] Circular include guarded by header guards; messageinfo.hpp and messageid.hpp are co-dependent. */
#include "messageinfo.hpp"

namespace bosch
{
namespace bsw
{
namespace swupdate
{
namespace com
{
/// Enumeration with all message IDs
enum class MsgId : UInt16
{
    // k + (who send) + (action)
    kError = 0x0000,
    kIdTest1 = 0x0001,
    kIdTest2 = 0x0002,

    // DaProvider message id
    kDaGetReady = 0x0003,
    kDaGetResultInd = 0x0004,
    kDaGetInfo = 0x0005,
    kDaUpgradeStart = 0x0006,
    kDaNotifyFininsh = 0x0007,
    kDaGetResult = 0x0008,
    kDaGetActiveBootChain = 0x0009,
    kDaChangeBootChain = 0x000a,
    kDaFinishAndReboot = 0x000b,
    kDaGetProgress = 0x000c,
    kDaNotifyResult = 0x000d,

    // FunctionManager message id
    kFuncGetVariantInfo = 0x0010,
    kFuncGetMCUInfo = 0x0011,
    kFuncCheckStatus = 0x0012,
    kFuncGetVehicleStatus = 0x0013,
    kFuncChangeSystemMode = 0x0014,
    kFuncTransferVehiclePackage = 0x0015,
    kFuncStartVehiclePackage = 0x0016,

    kFuncTransferVehiclePackageData = 0x0017,
    kFuncTransferSoftwarePackageData = 0x0018,
    kFuncStartUpdating = 0x0019,
    kFuncStartActivating = 0x001a,
    kFuncActivate = 0x001b,
    kFuncStartFinishing = 0x001c,
    kFuncFinish = 0x001d,
    kFuncGetParameterVersionNumber = 0x001e,

    kFuncClearDTC = 0x0020,
    kFuncResetInd = 0x0021,
    kFuncGetCampaignState = 0x0022,
    kFuncCheckMode = 0x0023,
    kFuncUpdateResult = 0x0024,
    kFuncSwProcessProgressInd = 0x0025,
    kFuncCancelAsRevert = 0x0026,
    kFuncCancelAsRollback = 0x0027,
    kFuncSystemReboot = 0x0028,
    kFuncEthEfuseStsReadReq = 0x0029,
    kFuncEthEfuseStsReadRes = 0x002a,
    kFuncGetCampaignHistory = 0x002b,
    kFuncGetActiveBootChain = 0x002c,
    kFuncChangeBootChain = 0x002d,
    kFuncStopQueryVehicleStatus = 0x002e,
    kFuncStartQueryVehicleStatus = 0x002f,
    kFuncStartReverting = 0x0030,
    kFuncStartRollbacking = 0x0031,
    kFuncRestoreBootChain = 0x0032,

    // UCMM Requester Message id
    kUcmmVehiclePackageTransfer = 0x0040,
    kUcmmSoftwarePackageTransfer = 0x0041,
    kUcmmStartUpdating = 0x0042,
    kUcmmCancellingUpdate = 0x0043,
    kUcmmUpdateFinish = 0x0044,
    kUcmmReset = 0x0045,
    kUcmmCancelAsRevert = 0x0046,
    kUcmmCancelAsRollback = 0x0047,
    // UCMMRequester -> StmRequester: request MCU enter update mode (synchronous)
    kUcmmRequestUpdateMode = 0x0048,

    // Stm Requester Message id
    kStmEnterUpdateMode = 0x0050,
    kStmExitUpdateMode = 0x0051,
    kStmRequestUpdateSession = 0x0052,
    kStmStopUpdateSession = 0x0053,
    kStmParamCheckFinish = 0x0054,
    // STMRequester -> VehicleDataRequester: request MCU change system mode (update/normal)
    kStmChangeSystemModeToMcu = 0x0055,
    // STMRequester -> VehicleDataRequester: request MCU reboot
    kStmRebootToMcu = 0x0056,

    // DiagProvider message id
    kDiagGetResultInd = 0x0060,
    kDiagUpgradeStart = 0x0061,
    kDiagVerifyCheck = 0x0062,
    kDiagRequestFile = 0x0063,
    // XBE3SZH add for UDS service 38 resume mode
    kDiagRequestFileResume = 0x0064,
    // XBE3SZH add for UDS service 34
    kDiagRequestDownload = 0x0065,
    kDiagTransferData = 0x0066,
    kDiagTransferExit = 0x0067,

    kDiagSlaveFileTransferUpload = 0x0068,
    kDiagSlaveFileTransferDelete = 0x0069,
    kDiagSlaveFileTransferData = 0x006a,
    kDiagSlaveFileTransferExit = 0x006b,

    kDiagGetActiveBootChain = 0x006c,
    kDiagVehicleStatusCheck = 0x006d,
    

    kDiagMd5Check = 0x006e,
    kDiagSecurityVerify = 0x006f,

    kDiagChangeBootChain = 0x0553,
    
    // EsmRequester message id
    kEthFWStartUpdate = 0x0070,
    kEthFWResultRead = 0x0071,

    // ParameterUpdateProvider message id
    kParameterProviderStartUpdating = 0x0080,
    kParameterProviderStartFinishing = 0x0081,
    kParameterProviderCancelAsRevert = 0x0082,
    kParameterProviderCancelAsRollback = 0x0083,

    /// VehiclePackageManagement 0x1---
    ///  Method                  0x10--
    kVpmAllowCampaign = 0x1001,
    kVpmCancelCampaign = 0x1002,
    kVpmSwPackageInventory = 0x1003,
    kVpmGetSwClusterInfo = 0x1004,
    kVpmTransferStart = 0x1005,
    kVpmTransferVehiclePackage = 0x1006,
    kVpmTransferData = 0x1007,
    kVpmTransferExit = 0x100a,
    kVpmDeleteTransfer = 0x100b,
    kVpmCancel = 0x100c,
    kVpmGetCampaignHistory = 0x100d,
    /// messages from and to VPM
    kVpmGetSwPackages = 0x100e,
    ///  Field                   0x11--
    kVpmTransferState = 0x1101,
    kVpmRequestedPackage = 0x1102,
    kVpmSafetyConditions = 0x1103,
    kVpmSafetyState = 0x1104,
    kVpmGetUpgradeResult = 0x1105,
    kVpmActivate = 0x1106,
    kVpmFinish = 0x1107,
    kVpmRevert = 0x1108,
    kVpmRollback = 0x1109,
    /// PackageManagement        0x2---
    ///  Method                  0x20--
    kPmGetSwClusterInfo = 0x2001,
    kPmGetSwClusterChangeInfo = 0x2002,
    kPmGetSwPackages = 0x2003,
    kPmTransferStart = 0x2004,
    kPmTransferData = 0x2005,
    kPmTransferExit = 0x2006,
    kPmDeleteTransfer = 0x2007,
    kPmProcessSwPackage = 0x2008,
    kPmRevertProcessedSwPackages = 0x2009,
    kPmGetSwProcessProgress = 0x200a,
    kPmCancel = 0x200b,
    kPmRollback = 0x200c,
    kPmActivate = 0x200d,
    kPmFinish = 0x200e,
    kPmSetLogLevel = 0x200f,
    kPmGetLog = 0x2010,
    kPmGetHistory = 0x2011,
    kPmGetId = 0x2012,
    kPmGetSwClusterDescription = 0x2013,
    kPmGetUpgradeResult = 0x2014,
    /// Field                    0x21--
    kPmCurrentStatus = 0x2101,
    /// VehicleDriverApplication0x3---
    /// Method                   0x30--
    kVdaCancelCampaign = 0x3001,
    kVdaAllowCampaign = 0x3002,
    kVdaDriverApproval = 0x3003,
    kVdaGetCampaignHistory = 0x3004,
    kVdaGetSwClusterDescription = 0x3005,
    kVdaGetSwPackageDescription = 0x3006,
    kVdaGetSwTransferProgress = 0x3007,
    kVdaGetSwProcessProgress = 0x3008,
    kVdaVehicleChecking = 0x3009,
    /// Field                    0x31--
    kVdaApprovalRequired = 0x3101,
    kVdaCampaignState = 0x3102,
    kVdaSafetyConditions = 0x3103,
    kVdaSafetyState = 0x3104,
    /// VehicleStateManager      0x4---
    /// Method                   0x40--
    kVsmSafetyState = 0x4001,
    kVsmVehicleCheck = 0x4002,
    /// Field                    0x41--
    kVsmSafetyConditions = 0x4101,
    kVsmSafeToUpdate = 0x4102,

    // VmState requester message id
    kVmStateInit = 0x5001,
    kVmStateDeinit = 0x5002,

    // Security requester message id
    kSecurityCheck = 0x0550,
    kSecurityLifeCycle = 0x0551,
    kSecurityHashCal = 0x0552,

    kSetDefaultBootChain = 0x0600,
    kSetNextBootChain = 0x0601,
    kGetDefaultBootChain = 0x0602,
    kGetNextBootChain = 0x0603,

    kRecoveryResetPower = 0x0610,

    // Parameter Manager message id
    kParameterVersionRead = 0x0700,
    kParameterInstall = 0x0701,
    kParameterRollback = 0x0702,
    kParameterFinish = 0x0703,

    kParameterFuncInstall = 0x0711,
    kParameterFuncRollback = 0x0712,
    kParameterFuncFinish = 0x0713,
    kParameterFuncStartupCheck = 0x0714,
    kParameterFuncDecompress = 0x0715,
    kParameterFuncListFileCheck = 0x0716,
    kParameterFuncInstallPkgCheck = 0x0717,
    kParameterFuncBackupPkgCheck = 0x0718,
    kParameterFuncRecoveryPkg = 0x0719,
    kParameterFuncInstallPreCheck = 0x071A,
    kParameterFuncIntegrityCheck = 0x071B,
    kParameterFuncCheckFinish = 0x071C,

    /// Internal                 0xF---
    /* RULECHECKER_comment(1,9, check_underlying_narrowing_conversion, "false positive, see PWI #35050", false); */
    kSyncDoCompute = 0xF001,
    kCampaignCmpVp = 0xF002,
    kDeleteVpDo = 0xF003,
    kCheckVPackage = 0xF004,
    kCancelAsRevert = 0xF005,
    kCancelAsRollback = 0xF006,
    kAllStepDone = 0xF007,
    kActivateDone = 0xF008,
    kVehicleCheckDone = 0xF009,
    kRollbackDone = 0xF00A,
    kContinueCampaign = 0xF00B,
    kAllUcmStatusIdle = 0xF00C,
    kPmIndSwProcessProgress = 0xF00D,

};

inline std::ostringstream& operator<<(std::ostringstream& out, const MsgId& msgId)
{
    const std::ios::fmtflags ostFlag(out.flags());
    /* PRQA S 2328 EOF # RB_DEVIATION_PJ-W3_qacpp_2328 */
    const Map<MsgId, String> msgidStr =
        {
            {MsgId::kError, "kError"},
            {MsgId::kIdTest1, "kIdTest1"},
            {MsgId::kIdTest2, "kIdTest2"},
            {MsgId::kDaGetReady, "kDaGetReady"},
            {MsgId::kDaGetResultInd, "kDaGetResultInd"},
            {MsgId::kDaGetResult, "kDaGetResult"},
            {MsgId::kDaGetInfo, "kDaGetInfo"},
            {MsgId::kDaUpgradeStart, "kDaUpgradeStart"},
            {MsgId::kDaNotifyFininsh, "kDaNotifyFininsh"},
            {MsgId::kDaGetActiveBootChain, "kDaGetActiveBootChain"},
            {MsgId::kDaChangeBootChain, "kDaChangeBootChain"},
            {MsgId::kDaFinishAndReboot, "kDaFinishAndReboot"},
            {MsgId::kDaGetProgress, "kDaGetProgress"},
            {MsgId::kDaNotifyResult, "kDaNotifyResult"},
            {MsgId::kFuncGetVariantInfo, "kFuncGetVariantInfo"},
            {MsgId::kFuncGetMCUInfo, "kFuncGetMCUInfo"},
            {MsgId::kFuncCheckStatus, "kFuncCheckStatus"},
            {MsgId::kFuncGetVehicleStatus, "kFuncGetVehicleStatus"},
            {MsgId::kFuncChangeSystemMode, "kFuncChangeSystemMode"},
            {MsgId::kFuncTransferVehiclePackage, "kFuncTransferVehiclePackage"},
            {MsgId::kFuncStartVehiclePackage, "kFuncStartVehiclePackage"},
            {MsgId::kFuncTransferVehiclePackageData, "kFuncTransferVehiclePackageData"},
            {MsgId::kFuncTransferSoftwarePackageData, "kFuncTransferSoftwarePackageData"},
            {MsgId::kFuncStartUpdating, "kFuncStartUpdating"},
            {MsgId::kFuncStartActivating, "kFuncStartActivating"},
            {MsgId::kFuncActivate, "kFuncActivate"},
            {MsgId::kFuncStartFinishing, "kFuncStartFinishing"},
            {MsgId::kFuncFinish, "kFuncFinish"},
            {MsgId::kFuncGetParameterVersionNumber, "kFuncGetParameterVersionNumber"},
            {MsgId::kFuncClearDTC, "kFuncClearDTC"},
            {MsgId::kFuncResetInd, "kFuncResetInd"},
            {MsgId::kFuncGetCampaignState, "kFuncGetCampaignState"},
            {MsgId::kFuncCheckMode, "kFuncCheckMode"},
            {MsgId::kFuncUpdateResult, "kFuncUpdateResult"},
            {MsgId::kFuncSwProcessProgressInd, "kFuncSwProcessProgressInd"},
            {MsgId::kFuncCancelAsRevert, "kFuncCancelAsRevert"},
            {MsgId::kFuncCancelAsRollback, "kFuncCancelAsRollback"},
            {MsgId::kFuncSystemReboot, "kFuncSystemReboot"},
            {MsgId::kFuncEthEfuseStsReadReq, "kFuncEthEfuseStsReadReq"},
            {MsgId::kFuncEthEfuseStsReadRes, "kFuncEthEfuseStsReadRes"},
            {MsgId::kFuncGetCampaignHistory, "kFuncGetCampaignHistory"},
            {MsgId::kFuncGetActiveBootChain, "kFuncGetActiveBootChain"},
            {MsgId::kFuncChangeBootChain, "kFuncChangeBootChain"},
            {MsgId::kFuncStopQueryVehicleStatus, "kFuncStopQueryVehicleStatus"},
            {MsgId::kFuncStartQueryVehicleStatus, "kFuncStartQueryVehicleStatus"},
            {MsgId::kFuncStartReverting, "kFuncStartReverting"},
            {MsgId::kFuncStartRollbacking, "kFuncStartRollbacking"},
            {MsgId::kFuncRestoreBootChain, "kFuncRestoreBootChain"},
            {MsgId::kUcmmVehiclePackageTransfer, "kUcmmVehiclePackageTransfer"},
            {MsgId::kUcmmSoftwarePackageTransfer, "kUcmmSoftwarePackageTransfer"},
            {MsgId::kUcmmStartUpdating, "kUcmmStartUpdating"},
            {MsgId::kUcmmCancellingUpdate, "kUcmmCancellingUpdate"},
            {MsgId::kUcmmUpdateFinish, "kUcmmUpdateFinish"},
            {MsgId::kUcmmReset, "kUcmmReset"},
            {MsgId::kUcmmCancelAsRevert, "kUcmmCancelAsRevert"},
            {MsgId::kUcmmCancelAsRollback, "kUcmmCancelAsRollback"},
            {MsgId::kStmEnterUpdateMode, "kStmEnterUpdateMode"},
            {MsgId::kStmExitUpdateMode, "kStmExitUpdateMode"},
            {MsgId::kStmRequestUpdateSession, "kStmRequestUpdateSession"},
            {MsgId::kStmStopUpdateSession, "kStmStopUpdateSession"},
            {MsgId::kStmParamCheckFinish, "kStmParamCheckFinish"},
            {MsgId::kStmChangeSystemModeToMcu, "kStmChangeSystemModeToMcu"},
            {MsgId::kStmRebootToMcu, "kStmRebootToMcu"},
            {MsgId::kVpmAllowCampaign, "kVpmAllowCampaign"},
            {MsgId::kVpmCancelCampaign, "kVpmCancelCampaign"},
            {MsgId::kVpmSwPackageInventory, "kVpmSwPackageInventory"},
            {MsgId::kVpmGetSwClusterInfo, "kVpmGetSwClusterInfo"},
            {MsgId::kVpmTransferStart, "kVpmTransferStart"},
            {MsgId::kVpmTransferVehiclePackage, "kVpmTransferVehiclePackage"},
            {MsgId::kVpmTransferData, "kVpmTransferData"},
            {MsgId::kVpmTransferExit, "kVpmTransferExit"},
            {MsgId::kVpmDeleteTransfer, "kVpmDeleteTransfer"},
            {MsgId::kVpmCancel, "kVpmCancel"},
            {MsgId::kVpmGetCampaignHistory, "kVpmGetCampaignHistory"},
            {MsgId::kVpmGetSwPackages, "kVpmGetSwPackages"},
            {MsgId::kVpmTransferState, "kVpmTransferState"},
            {MsgId::kVpmRequestedPackage, "kVpmRequestedPackage"},
            {MsgId::kVpmSafetyConditions, "kVpmSafetyConditions"},
            {MsgId::kVpmSafetyState, "kVpmSafetyState"},
            {MsgId::kVpmGetUpgradeResult, "kVpmGetUpgradeResult"},
            {MsgId::kVpmActivate, "kVpmActivate"},
            {MsgId::kVpmFinish, "kVpmFinish"},
            {MsgId::kVpmRevert, "kVpmRevert"},
            {MsgId::kVpmRollback, "kVpmRollback"},
            {MsgId::kPmGetSwClusterInfo, "kPmGetSwClusterInfo"},
            {MsgId::kPmGetSwClusterChangeInfo, "kPmGetSwClusterChangeInfo"},
            {MsgId::kPmGetSwPackages, "kPmGetSwPackages"},
            {MsgId::kPmTransferStart, "kPmTransferStart"},
            {MsgId::kPmTransferData, "kPmTransferData"},
            {MsgId::kPmTransferExit, "kPmTransferExit"},
            {MsgId::kPmDeleteTransfer, "kPmDeleteTransfer"},
            {MsgId::kPmProcessSwPackage, "kPmProcessSwPackage"},
            {MsgId::kPmRevertProcessedSwPackages, "kPmRevertProcessedSwPackages"},
            {MsgId::kPmGetSwProcessProgress, "kPmGetSwProcessProgress"},
            {MsgId::kPmCancel, "kPmCancel"},
            {MsgId::kPmRollback, "kPmRollback"},
            {MsgId::kPmActivate, "kPmActivate"},
            {MsgId::kPmFinish, "kPmFinish"},
            {MsgId::kPmSetLogLevel, "kPmSetLogLevel"},
            {MsgId::kPmGetLog, "kPmGetLog"},
            {MsgId::kPmGetHistory, "kPmGetHistory"},
            {MsgId::kPmGetId, "kPmGetId"},
            {MsgId::kPmGetSwClusterDescription, "kPmGetSwClusterDescription"},
            {MsgId::kPmGetUpgradeResult, "kPmGetUpgradeResult"},
            {MsgId::kPmCurrentStatus, "kPmCurrentStatus"},
            {MsgId::kVdaCancelCampaign, "kVdaCancelCampaign"},
            {MsgId::kVdaAllowCampaign, "kVdaAllowCampaign"},
            {MsgId::kVdaDriverApproval, "kVdaDriverApproval"},
            {MsgId::kVdaGetCampaignHistory, "kVdaGetCampaignHistory"},
            {MsgId::kVdaGetSwClusterDescription, "kVdaGetSwClusterDescription"},
            {MsgId::kVdaGetSwPackageDescription, "kVdaGetSwPackageDescription"},
            {MsgId::kVdaGetSwTransferProgress, "kVdaGetSwTransferProgress"},
            {MsgId::kVdaGetSwProcessProgress, "kVdaGetSwProcessProgress"},
            {MsgId::kVdaVehicleChecking, "kVdaVehicleChecking"},
            {MsgId::kVdaApprovalRequired, "kVdaApprovalRequired"},
            {MsgId::kVdaCampaignState, "kVdaCampaignState"},
            {MsgId::kVdaSafetyConditions, "kVdaSafetyConditions"},
            {MsgId::kVdaSafetyState, "kVdaSafetyState"},
            {MsgId::kVsmSafetyState, "kVsmSafetyState"},
            {MsgId::kVsmVehicleCheck, "kVsmVehicleCheck"},
            {MsgId::kVsmSafetyConditions, "kVsmSafetyConditions"},
            {MsgId::kVsmSafeToUpdate, "kVsmSafeToUpdate"},
            {MsgId::kVmStateInit, "kVmStateInit"},
            {MsgId::kVmStateDeinit, "kVmStateDeinit"},
            {MsgId::kSyncDoCompute, "kSyncDoCompute"},
            {MsgId::kCampaignCmpVp, "kCampaignCmpVp"},
            {MsgId::kDeleteVpDo, "kDeleteVpDo"},
            {MsgId::kCheckVPackage, "kCheckVPackage"},
            {MsgId::kCancelAsRevert, "kCancelAsRevert"},
            {MsgId::kCancelAsRollback, "kCancelAsRollback"},
            {MsgId::kAllStepDone, "kAllStepDone"},
            {MsgId::kActivateDone, "kActivateDone"},
            {MsgId::kVehicleCheckDone, "kVehicleCheckDone"},
            {MsgId::kDiagUpgradeStart, "kDiagUpgradeStart"},
            {MsgId::kDiagSecurityVerify, "kDiagSecurityVerify"},
            {MsgId::kDiagRequestDownload, "kDiagRequestDownload"},
            {MsgId::kDiagRequestFile, "kDiagRequestFile"},
            {MsgId::kDiagRequestFileResume, "kDiagRequestFileResume"},
            {MsgId::kDiagTransferData, "kDiagTransferData"},
            {MsgId::kDiagTransferExit, "kDiagTransferExit"},
            {MsgId::kDiagGetResultInd, "kDiagGetResultInd"},
            {MsgId::kDiagGetActiveBootChain, "kDiagGetActiveBootChain"},
            {MsgId::kDiagVehicleStatusCheck, "kDiagVehicleStatusCheck"},
            {MsgId::kDiagChangeBootChain, "kDiagChangeBootChain"},
            {MsgId::kSecurityCheck, "kSecurityCheck"},
            {MsgId::kSecurityLifeCycle, "kSecurityLifeCycle"},
            {MsgId::kPmIndSwProcessProgress, "kPmIndSwProcessProgress"},
            {MsgId::kEthFWStartUpdate, "kEthFWStartUpdate"},
            {MsgId::kEthFWResultRead, "kEthFWResultRead"},
            {MsgId::kParameterProviderStartUpdating, "kParameterProviderStartUpdating"},
            {MsgId::kParameterProviderStartFinishing, "kParameterProviderStartFinishing"},
            {MsgId::kParameterProviderCancelAsRevert, "kParameterProviderCancelAsRevert"},
            {MsgId::kSetDefaultBootChain, "kSetDefaultBootChain"},
            {MsgId::kSetNextBootChain, "kSetNextBootChain"},
            {MsgId::kGetDefaultBootChain, "kGetDefaultBootChain"},
            {MsgId::kGetNextBootChain, "kGetNextBootChain"},
            {MsgId::kRecoveryResetPower, "kRecoveryResetPower"},
            {MsgId::kSecurityHashCal, "kSecurityHashCal"},
            {MsgId::kParameterVersionRead, "kParameterVersionRead"},
            {MsgId::kParameterInstall, "kParameterInstall"},
            {MsgId::kParameterRollback, "kParameterRollback"},
            {MsgId::kParameterFuncStartupCheck, "kParameterStartupCheck"},
            {MsgId::kParameterFuncInstallPreCheck, "kParameterInstallPreCheck"},
            {MsgId::kParameterFuncIntegrityCheck, "kParameterIntegrityCheck"},
            {MsgId::kParameterFuncInstallPkgCheck, "kParameterInstallPkgCheck"},
            {MsgId::kParameterFuncBackupPkgCheck, "kParameterBackupPkgCheck"},
            {MsgId::kParameterFuncRecoveryPkg, "kParameterRecoveryPkg"},
            {MsgId::kParameterFinish, "kParameterFinish"},
            {MsgId::kParameterFuncDecompress, "kParameterDecompress"},
            {MsgId::kParameterFuncListFileCheck, "kParameterListFileCheck"},
            {MsgId::kParameterFuncCheckFinish, "kParameterCheckFinish"},
            {MsgId::kParameterFuncInstall, "kParameterFuncInstall"},
            {MsgId::kParameterFuncRollback, "kParameterFuncRollback"},
            {MsgId::kParameterFuncFinish, "kParameterFuncFinish"},
        };

    {
        const auto it = msgidStr.find(msgId);
        if (it != msgidStr.end()) {
            out << it->second;
        }
        else {
            out << std::hex << UInt32(msgId) << " :need defined in " << __builtin_FILE(); /* PRQA S 3082 EOF #RB_DEVIATION_PJ-W3_qacpp_3082 */
        }
    }

    std::ignore = out.flags(ostFlag);
    return out;
}

}  // namespace com
}  // namespace swupdate
}  // namespace bsw
}  // namespace bosch

#endif  //MESSAGEID_HPP
