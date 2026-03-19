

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

/// @file         src/app/lib/com/upgradehistory.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#ifndef UPGRADEHISTORY_HPP
#define UPGRADEHISTORY_HPP

#include "typesdefine.hpp"
#include "errorcode.hpp"
#include <algorithm>

namespace bosch
{
namespace bsw
{
namespace swupdate
{
namespace com
{
using Percent = std::uint8_t;
enum class InstallPercent : Percent
{
    kIdle = 0,
    kExtracting = 5,
    kExtractDone = 40,
    kInstalling = 45,
    kRollbacking = 85,
    kReverting = 95,
    kInstallDone = 100,  // we set 100% to user after we install the software though we dont' activate it yet. If we need to rollback/revert, stay in original progress
    kActivating = kInstallDone,
    kCloning = kInstallDone,
    kAllDone = kInstallDone,
};

enum class UpgradeStepType : uint8_t
{
    kIdle = 0x00,
    kPreInstall = 0x01,
    kInstall = 0x02,
    kPostInstall = 0x03,
};

// should be the same as defined in ucmm_types.hadl(CM_UpgradeResultType)
enum class UpgradeResultType : uint8_t
{
    kIdle = 0x00,
    kTransferring = 0x01,
    kTransferSucceed = 0x02,
    kTransferFailed = 0x03,
    kPreInstalling = 0x04,  // such as creating folder, extracting package
    kPreInstallSucceed = 0x05,
    kPreInstallFailed = 0x06,
    kInstalling = 0x07,
    kInstallSucceed = 0x08,
    kInstallFailed = 0x09,
    kVerifying = 0x0a,
    kVerifySucceed = 0x0b,
    kVerifyFailed = 0x0c,
    kActivating = 0x0d,
    kActivateSucceed = 0x0e,
    kActivateFailed = 0x0f,
    kCloning = 0x10,
    kCloneSucceed = 0x11,
    kCloneFailed = 0x12,
    kReverting = 0x13,
    kRevertSucceed = 0x14,
    kRevertFailed = 0x15,
    kRollbacking = 0x16,
    kRollbackSucceed = 0x17,
    kRollbackFailed = 0x18,
    kOtherFailures = 0x19,
    kFinalSucceed = 0x1a,
    kInvalid = 0xff,
};

using UpgradeResultVectorType = Vector<UpgradeResultType>;

inline std::ostringstream& operator<<(std::ostringstream& out, const UpgradeResultType& result)
{
    /* PRQA S 2328 EOF # RB_DEVIATION_PJ-W3_qacpp_2328 */
    const Map<UpgradeResultType, String> resultMapStr =
        {
            {UpgradeResultType::kIdle, "kIdle"},
            {UpgradeResultType::kTransferring, "kTransferring"},
            {UpgradeResultType::kTransferSucceed, "kTransferSucceed"},
            {UpgradeResultType::kTransferFailed, "kTransferFailed"},
            {UpgradeResultType::kPreInstalling, "kPreInstalling"},
            {UpgradeResultType::kPreInstallSucceed, "kPreInstallSucceed"},
            {UpgradeResultType::kPreInstallFailed, "kPreInstallFailed"},
            {UpgradeResultType::kInstalling, "kInstalling"},
            {UpgradeResultType::kInstallSucceed, "kInstallSucceed"},
            {UpgradeResultType::kInstallFailed, "kInstallFailed"},
            {UpgradeResultType::kVerifying, "kVerifying"},  // verify the software after installed
            {UpgradeResultType::kVerifySucceed, "kVerifySucceed"},
            {UpgradeResultType::kVerifyFailed, "kVerifyFailed"},
            {UpgradeResultType::kActivating, "kActivating"},
            {UpgradeResultType::kActivateSucceed, "kActivateSucceed"},
            {UpgradeResultType::kActivateFailed, "kActivateFailed"},
            {UpgradeResultType::kCloning, "kCloning"},
            {UpgradeResultType::kCloneSucceed, "kCloneSucceed"},
            {UpgradeResultType::kCloneFailed, "kCloneFailed"},
            {UpgradeResultType::kReverting, "kReverting"},
            {UpgradeResultType::kRevertSucceed, "kRevertSucceed"},
            {UpgradeResultType::kRevertFailed, "kRevertFailed"},
            {UpgradeResultType::kRollbacking, "kRollbacking"},
            {UpgradeResultType::kRollbackSucceed, "kRollbackSucceed"},
            {UpgradeResultType::kRollbackFailed, "kRollbackFailed"},
            {UpgradeResultType::kOtherFailures, "kOtherFailures"},
            {UpgradeResultType::kFinalSucceed, "kFinalSucceed"},
            {UpgradeResultType::kInvalid, "kInvalid"},
        };
    {
        const auto it = resultMapStr.find(result);
        if (it != resultMapStr.end()) {
            out << it->second;
        }
        else {
            out << "UnknownUpgradeResult";
        }
    }
    return out;
}

inline std::ostringstream& operator<<(std::ostringstream& out, const UpgradeResultVectorType& result)
{
    out << "{";
    std::ignore = std::for_each(result.begin(), result.end(), [&out](UpgradeResultVectorType::value_type v) {  // PRQA S 1724 # RB_DEVIATION_PJ-W3_rcma_1724
        out << v << "(" << static_cast<Int32>(v) << ") ";
    });
    out << "}";
    return out;
}

inline UpgradeStepType upgradeResult2Step(UpgradeResultType result)
{
    static const Map<UpgradeResultType, UpgradeStepType> stepMap =
        {
            {UpgradeResultType::kIdle, UpgradeStepType::kIdle},
            {UpgradeResultType::kTransferring, UpgradeStepType::kPreInstall},
            {UpgradeResultType::kTransferSucceed, UpgradeStepType::kPreInstall},
            {UpgradeResultType::kTransferFailed, UpgradeStepType::kPreInstall},
            {UpgradeResultType::kPreInstalling, UpgradeStepType::kPreInstall},
            {UpgradeResultType::kPreInstallSucceed, UpgradeStepType::kPreInstall},
            {UpgradeResultType::kPreInstallFailed, UpgradeStepType::kPreInstall},
            {UpgradeResultType::kInstalling, UpgradeStepType::kInstall},
            {UpgradeResultType::kInstallSucceed, UpgradeStepType::kPostInstall},
            {UpgradeResultType::kInstallFailed, UpgradeStepType::kPostInstall},
            {UpgradeResultType::kVerifying, UpgradeStepType::kPostInstall},
            {UpgradeResultType::kVerifySucceed, UpgradeStepType::kPostInstall},
            {UpgradeResultType::kVerifyFailed, UpgradeStepType::kPostInstall},
            {UpgradeResultType::kActivating, UpgradeStepType::kPostInstall},
            {UpgradeResultType::kActivateSucceed, UpgradeStepType::kPostInstall},
            {UpgradeResultType::kActivateFailed, UpgradeStepType::kPostInstall},
            {UpgradeResultType::kCloning, UpgradeStepType::kPostInstall},
            {UpgradeResultType::kCloneSucceed, UpgradeStepType::kPostInstall},
            {UpgradeResultType::kCloneFailed, UpgradeStepType::kPostInstall},
            {UpgradeResultType::kReverting, UpgradeStepType::kPostInstall},
            {UpgradeResultType::kRevertSucceed, UpgradeStepType::kPostInstall},
            {UpgradeResultType::kRevertFailed, UpgradeStepType::kPostInstall},
            {UpgradeResultType::kRollbacking, UpgradeStepType::kPostInstall},
            {UpgradeResultType::kRollbackSucceed, UpgradeStepType::kPostInstall},
            {UpgradeResultType::kRollbackFailed, UpgradeStepType::kPostInstall},
            {UpgradeResultType::kOtherFailures, UpgradeStepType::kInstall},  // all other failures are map to kInstall
            {UpgradeResultType::kFinalSucceed, UpgradeStepType::kPostInstall},
            {UpgradeResultType::kInvalid, UpgradeStepType::kPreInstall},
        };
    const auto& it = stepMap.find(result);
    if (it != stepMap.end()) {
        return it->second;
    }
    return UpgradeStepType::kPreInstall;
}

inline Bool isIdle(UpgradeResultType result)
{
    return upgradeResult2Step(result) == UpgradeStepType::kIdle;
}

inline Bool isPreInstall(UpgradeResultType result)
{
    return upgradeResult2Step(result) == UpgradeStepType::kPreInstall;
}

inline Bool isInstall(UpgradeResultType result)
{
    return upgradeResult2Step(result) == UpgradeStepType::kInstall;
}

inline Bool isPostInstall(UpgradeResultType result)
{
    return upgradeResult2Step(result) == UpgradeStepType::kPostInstall;
}

// any failure during the whole campaign, including transferring process
inline Bool isUpgradeFailed(UpgradeResultType result)
{
    static const std::set<UpgradeResultType> failedSet = {
        UpgradeResultType::kTransferFailed,
        UpgradeResultType::kPreInstallFailed,
        UpgradeResultType::kInstallFailed,
        UpgradeResultType::kVerifyFailed,
        UpgradeResultType::kActivateFailed,
        UpgradeResultType::kCloneFailed,
        UpgradeResultType::kRevertFailed,
        UpgradeResultType::kRollbackFailed,
        UpgradeResultType::kOtherFailures,
        UpgradeResultType::kInvalid,
    };
    return failedSet.find(result) != failedSet.end();
}

// any failure before starting installing
inline Bool isUpgradePreInstallFailed(UpgradeResultType result)
{
    // const static std::set<UpgradeResultType> failedSet = {
    //     UpgradeResultType::kTransferFailed,
    //     UpgradeResultType::kPreInstallFailed,
    //     UpgradeResultType::kInvalid,
    // };
    // return failedSet.find(result) != failedSet.end();

    return isUpgradeFailed(result) && isPreInstall(result);
}

// no failure, and before finishing install, not including reverting/rollback process
// in other word, any status during transferring ~ before install succeed
inline Bool isUpgradeInProgress(UpgradeResultType result)
{
    // const static std::set<UpgradeResultType> inProgressSet = {
    //     UpgradeResultType::kTransferring,
    //     UpgradeResultType::kTransferSucceed,
    //     UpgradeResultType::kPreInstalling,
    //     UpgradeResultType::kPreInstallSucceed,
    //     UpgradeResultType::kInstalling,
    // };
    // return inProgressSet.find(result) != inProgressSet.end();
    return !isUpgradeFailed(result) && !isPostInstall(result) && !isIdle(result);
}

// no failure, any status after the software has been written to hard disk
inline Bool isUpgradeInstalled(UpgradeResultType result)
{
    // const static std::set<UpgradeResultType> installedSet = {
    //     UpgradeResultType::kInstallSucceed,
    //     UpgradeResultType::kVerifying,
    //     UpgradeResultType::kVerifySucceed,
    //     UpgradeResultType::kActivating,
    //     UpgradeResultType::kActivateSucceed,
    //     UpgradeResultType::kCloning,
    //     UpgradeResultType::kReverting,
    //     UpgradeResultType::kRevertSucceed,
    //     UpgradeResultType::kRollbacking,
    //     UpgradeResultType::kRollbackSucceed,
    // };
    // return installedSet.find(result) != installedSet.end();

    return !isUpgradeFailed(result) && isPostInstall(result);
}

// return true if one failed
inline Bool isUpgradeFailed(const UpgradeResultVectorType& result)
{
    for (auto& it : result) {
        if (isUpgradeFailed(it)) {
            return true;
        }
    }
    return false;
}

// return true if all results are the errors before installing or idle
inline Bool isAllUpgradePreInstallFailedOrIdle(const UpgradeResultVectorType& result)
{
    for (auto& it : result) {
        if (!(isIdle(it) || isUpgradePreInstallFailed(it))) {
            return false;
        }
    }
    return true;
}

// return true if all idle
inline Bool isAllUpgradeIdle(const UpgradeResultVectorType& result)
{
    for (auto& it : result) {
        if (!isIdle(it)) {
            return false;
        }
    }
    return true;
}

// return true if one in progress
inline Bool isUpgradeInProgress(const UpgradeResultVectorType& result)
{
    for (auto& it : result) {
        if (isUpgradeInProgress(it)) {
            return true;
        }
    }
    return false;
}

// return true if all installed
inline Bool isAllUpgradeInstalled(const UpgradeResultVectorType& result)
{
    for (auto& it : result) {
        if (!isUpgradeInstalled(it)) {
            return false;
        }
    }
    return true;
}

// return true if no one in progress, no idle
inline Bool isAllUpgradeFinished(const UpgradeResultVectorType& result)
{
    return !isUpgradeInProgress(result) && !isAllUpgradeIdle(result);
}

inline UpgradeResultType calculateUpgradeResult(const UpgradeResultVectorType& result)
{
    // ucmm only returns the result for the ucm which is in the vehicle package, if ucmm has not finished analyzing the vehicle package, it returns empty list, we think it is idle.
    if (result.empty()) {
        return bosch::bsw::swupdate::com::UpgradeResultType::kIdle;
    }

    if (isAllUpgradeFinished(result)) {
        // after upgrade finished, if there is one failed, the result is failed
        if (isUpgradeFailed(result)) {
            if (isAllUpgradePreInstallFailedOrIdle(result)) {
                return UpgradeResultType::kPreInstallFailed;
            }
            else {
                return UpgradeResultType::kOtherFailures;
            }
        }
        else if (isAllUpgradeInstalled(result)) {
            return UpgradeResultType::kInstallSucceed;
        }
        else {
            return UpgradeResultType::kInvalid;
        }
    }
    else if (isUpgradeInProgress(result)) {
        // if there is one in progress, the result is in progress
        return UpgradeResultType::kInstalling;
    }
    else {
        return UpgradeResultType::kIdle;
    }
}

using OTAActionType = enum class OTAActionType : uint8_t {
    kUpdate = 0x00U,
    kInstall = 0x01U,
    kRemove = 0x02U
};

using OTAResultType = enum class OTAResultType : uint8_t {
    kSuccessfull = 0x00U,
    kFailed = 0x01U
};

// should be the same as defined in ucmm_types.hadl(GetHistoryType)
using OTAGetHistoryType = struct OTAGetHistoryType
{
    UInt64 Time;
    String Name;
    String Version;
    OTAActionType Action;
    OTAResultType Resolution;
    UInt16 FailureError{0};
};

using OTAGetHistoryVectorType = Vector<OTAGetHistoryType>;

// \brief Campaign failure
enum class OTACampaignFailureType : UInt8
{
    kUCMError = 0x01,                                  /// UCM error
    kInvalidVehiclePackageManifest = 0x02,             /// Vehicle Package manifest is invalid
    kSubordinateNotAvailableOnTheNetwork = 0x03,       /// UCM subordinate not reachable
    kVehicleStateManagerCommunicationError = 0x04,     /// Communication error with Vehicle State Manager
    kVehicleDriverInterfaceCommunicationError = 0x05,  /// Communication error with Vehicle Driver Interface
    kCampaignCancelled = 0x06                          /// Campaign was cancelled
};

/// \brief UCM Software Package step at which error occured
enum class OTASoftwarePackageStepType : UInt8
{
    kTransfer = 0x00,     /// Software Package transfer
    kProcess = 0x01,      /// Software Package processing
    kPreActivate = 0x02,  /// Software Cluster pre activation
    kVerify = 0x03        /// Software Cluster verification
};
/// \brief UCM Error
struct OTAUCMStepErrorType
{
    /// UCM Module Instantiation Identifier
    String Id{};

    /// UCM Software Package step at which error occured
    OTASoftwarePackageStepType SoftwarePackageStep{};

    /// The error returned
    UInt8 ReturnedError{};
};

/// \brief Campaign Error
struct OTACampaignErrorType
{
    /// The type of the campaign Failure
    OTACampaignFailureType CampaignFailure{};

    /// The error of the UCM
    OTAUCMStepErrorType UCMStepError{};
};

/// \brief History of an UCM
struct OTAHistoryVectorType
{
    /// UCM Module Instantiation Identifier
    String Id{};

    /// Represents a list of UCM actions
    OTAGetHistoryVectorType HistoryVector{};
};

/// \brief Campaign history
struct OTACampaignHistoryType
{
    /// The error of the Campaign
    OTACampaignErrorType CampaignError{};

    /// History of an UCM
    OTAHistoryVectorType HistoryVector{};
};

class LastHistoryType
{
public:
    LastHistoryType(UpgradeResultType upgradeResult, OTAGetHistoryVectorType historyVector) /* PRQA S 2008 EOF #RB_DEVIATION_PJ-W3_qacpp_2008 */
        : m_upgradeResult{upgradeResult}
        , m_historyVector(std::move(historyVector)) {};
    UpgradeResultType getUpgradeResult() const
    {
        return m_upgradeResult;
    }

    OTAGetHistoryVectorType getHistoryVector() const
    {
        return m_historyVector;
    }

private:
    UpgradeResultType m_upgradeResult{UpgradeResultType::kInvalid};

    OTAGetHistoryVectorType m_historyVector{
        {
            0,
            "default",
            "",
            OTAActionType::kUpdate,
            OTAResultType::kSuccessfull,
        },
    };
};

using bosch::bsw::swupdate::com::ErrorCode;
class UpgradeHistory final
{
public:
    using Ptr = std::shared_ptr<UpgradeHistory>;

    /// constructor
    UpgradeHistory()
        : m_lastUpgradeResult{UpgradeResultType::kInvalid, {}}
        , m_lastErrorCode{ErrorCode::Ok} {};

    /// Copy Semantics
    UpgradeHistory(const UpgradeHistory&) = delete;
    /// Move Semantics
    UpgradeHistory(UpgradeHistory&& that) noexcept = delete;
    /// Copy Semantics
    UpgradeHistory& operator=(const UpgradeHistory& that) = delete;
    /// Move Semantics
    UpgradeHistory& operator=(UpgradeHistory&&) = delete;

    /// Virtual destructor
    ~UpgradeHistory() = default;

    UpgradeResultType getUpgradeResult() const
    {
        return m_lastUpgradeResult.getUpgradeResult();
    };

    String getLastDetailInfo() const
    {
        std::ostringstream out;

        for (auto& sw : m_lastUpgradeResult.getHistoryVector()) {
            out << sw.Time;
            out << toString(sw.Action);
            out << sw.Version;
            out << toString(sw.Resolution);
            out << sw.Name;
        }
        /* PRQA S 2976 EOF #RB_DEVIATION_PJ-W3_qacpp_2976 */
        return out.str();
    };

    ErrorCode getLastErrorCode() const
    {
        return m_lastErrorCode;
    };

private:
    /* PRQA S 4212 EOF # RB_DEVIATION_PJ-W3_qacpp_4212 */
    String toString(OTAActionType actionType) const
    {
        const Map<OTAActionType, String> actionMapStr{
            {OTAActionType::kInstall, "kInstall"},
            {OTAActionType::kUpdate, "kUpdate"},
            {OTAActionType::kRemove, "kRemove"},

        };
        {
            const auto it = actionMapStr.find(actionType);
            if (it != actionMapStr.end()) {
                return it->second;
            }
            return String("UnknownAction");
        }
    }

    String toString(OTAResultType resultType) const
    {
        const Map<OTAResultType, String> resultMapStr{
            {OTAResultType::kSuccessfull, "kSuccessfull"},
            {OTAResultType::kFailed, "kFailed"},
        };
        {
            const auto it = resultMapStr.find(resultType);
            if (it != resultMapStr.end()) {
                return it->second;
            }
            return String("UnknownResult");
        }
    }

    LastHistoryType m_lastUpgradeResult;
    ErrorCode m_lastErrorCode{};
};

}  // namespace com
}  // namespace swupdate
}  // namespace bsw
}  // namespace bosch

#endif  //UPGRADEHISTORY_HPP
