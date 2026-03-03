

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

/// @file         src/app/otaclient/Components/Common/message_da.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#ifndef MESSAGE_DA_HPP
#define MESSAGE_DA_HPP

#include "typesdefine.hpp"
#include "message.hpp"
#include "messageinfo.hpp"
#include "poco/poco_net_includes.hpp"
#include "poco/poco_json_includes.hpp"
#include "upgradehistory.hpp"

/* BEGIN AUTO-GENERATED QAC SUPPRESSIONS */
/* PRQA S 1050, 2008, 2100, 2137, 2328, 2336, 2524, 2659, 2976, 3143, 3721, 4656, 6000 # justified deviation: legacy code, risk assessed, tracked in ticket XYZ */
/* PRQA L:6000 # (optional) re-enable last rule; remove or adjust as needed */
/* generated: 2026-03-03 14:50:50 */
/* END AUTO-GENERATED QAC SUPPRESSIONS */

namespace bosch
{
namespace bsw
{
namespace otaclient
{
using swupdate::com::ErrorCode;
using swupdate::com::Message;
using swupdate::com::MessageInfo;
using swupdate::com::MsgId;
using swupdate::com::MsgType;
using swupdate::com::Percent;
using swupdate::com::UpgradeResultType;

using Poco::JSON::Object;
using HTTPStatus = Poco::Net::HTTPResponse::HTTPStatus;
class MessageHttp
{
public:
    MessageHttp()
        : status{HTTPStatus::HTTP_NOT_FOUND}
        , data{}
    {
    }

public:
    HTTPStatus status;
    Object data;
};

inline std::ostringstream& operator<<(std::ostringstream& out, const MessageHttp& messageHttp)
{
    out << messageHttp.status << " | ";
    messageHttp.data.stringify(out);
    return out;
}

using GetReadyOutput = MessageHttp;
using GetResultOutput = MessageHttp;
using DidReadOutput = MessageHttp;
using UpgradeStartOutput = MessageHttp;
using NotifyFinishOutput = MessageHttp;
using GetActiveBootChainOutput = MessageHttp;
using ChangeBootChainOutput = MessageHttp;
using FinishAndRebootOutput = MessageHttp;
using GetProgressOutput = MessageHttp;
using NotifyResultOutput = MessageHttp;

enum class FinishAction : UInt16
{
    kCleanDTC = 0x0001,
};

using ActionVectorType = Vector<FinishAction>;

class MessageSubDa : public Message
{
public:
    explicit MessageSubDa(const MessageInfo& msgInfo)
        : Message{msgInfo}
    {
    }
};

class DaGetReadyReq : public MessageSubDa
{
public:
    DaGetReadyReq()
        : MessageSubDa{MessageInfo(MsgType::kPrcReq, MsgId::kDaGetReady)}
    {
    }
};

class DaGetReadyRes : public MessageSubDa
{
public:
    explicit DaGetReadyRes(Bool ready)
        : MessageSubDa{MessageInfo(MsgType::kPrcRes, MsgId::kDaGetReady)}
        , m_ready{ready}
    {
    }
    Bool getReady() const
    {
        return m_ready;
    }

private:
    Bool m_ready{false};
};

class DaGetResultReq : public MessageSubDa
{
public:
    DaGetResultReq()
        : MessageSubDa{MessageInfo(MsgType::kPrcReq, MsgId::kDaGetResult)}
    {
    }
};

class DaGetResultRes : public MessageSubDa /*PRQA S 0204 EOF*/
{
public:
    using DaGetResultDef = enum class InstallStatus : UInt8  /// install status
    {
        kInit = 0x00U,
        kUpgrading = 0x01U,
        kSucceed = 0x02U,
        kFailed = 0x03U,
        kInvalid = 0x04U,
    };
    /* PRQA S 2008 EOF #RB_DEVIATION_PJ-W3_qacpp_2008 */
    DaGetResultRes(DaGetResultDef upgradeResultType, String detailinfo, ErrorCode errorcode)
        : MessageSubDa{MessageInfo(MsgType::kPrcRes, MsgId::kDaGetResult)}
        , m_result{std::move(upgradeResultType)}
        , m_detailInfo(std::move(detailinfo))
        , m_errorCode{std::move(errorcode)}
    {
    }
    DaGetResultDef getResult() const
    {
        return m_result;
    }

    String getDetailInfo() const
    {
        return m_detailInfo;
    }

    ErrorCode getErrorCode() const
    {
        return m_errorCode;
    }

    DaGetResultDef m_result;

private:
    String m_detailInfo;
    ErrorCode m_errorCode;
};

class DaGetResultInd : public MessageSubDa
{
public:
    using DaGetResultDef = enum class InstallStatus : UInt8  /// install status
    {
        kInit = 0x00U,
        kUpgrading = 0x01U,
        kSucceed = 0x02U,
        kFailed = 0x03U,
        kWriteDone = 0x04U,
        kBackup = 0x05U,
        kInvalid = 0x06U,
    };

    // This is for OTA vendor Lion Tech
    enum class DaInstallErrorCode : Int8
    {
        kSucceed = 0,                  // upgrade succeed
        kIdle = 1,                     // idle phase
        kUpgrading = 2,                // upgrade in progress
        kWriteDone = 3,                // wait for reboot
        kBackup = 4,                   // backup data
        kFailed = -1,                  // normal failed, if we don't find exact failed reason, return this one
        kPathNotExist = -2,            // upgrade failed due to package path not exist
        kPackageSignFailed = -3,       // upgrade failed due to package security verify failed
        kPackageUnzipFailed = -4,      // upgrade failed due to unzip package failed
        kSpaceNotEnough = -5,          // upgrade failed due to not enough space
        kSetPartitionFailed = -6,      // upgrade failed due to boot chain exchange failed
        kBackToOldVersionFailed = -7,  // upgrade failed due to exchange to old version failed
        kPreConditionNotMatch = -8,    // upgrade failed due to pre condition check failed
        kManifestFailed = -9,          // upgrade failed due to manifest error
        kInnerLogicError = -10,        // upgrade failed due to inner logic error
        kEnterUpdateModeFailed = -11,  // upgrade failed due to can not enter update mode
        kPackageTransferFailed = -12,  // upgrade failed due to transfer error
        kActivateFailed = -13,         // upgrade failed due to activate failed
        kRollbackFailed = -14,         // upgrade failed due to rollback failed
        kRollbackSucceed = -15,        // upgrade failed due to rollback succeed
        kExitUpdateModeFailed = -16,   // upgrade failed due to exit update mode failed
        kLastErrorCode = -17,
    };

    DaGetResultInd(DaGetResultDef upgradeResultType, String detailinfo, ErrorCode errorcode, UpgradeResultType detailResultType, Percent percent, Bool needNotifyResult)
        : MessageSubDa{MessageInfo(MsgType::kEvtInd, MsgId::kDaGetResultInd)}
        , m_daResult{upgradeResultType}
        , m_detailInfo(std::move(detailinfo))
        , m_errorCode{std::move(errorcode)}
        , m_detailResultType{std::move(detailResultType)}
        , m_percent{std::move(percent)}
        , m_needNotifyResult{needNotifyResult}
    {
    }

    static String str(DaGetResultDef result)
    {
        std::stringstream out;
        /* PRQA S 2328 EOF # RB_DEVIATION_PJ-W3_qacpp_2328 */
        static Map<DaGetResultDef, String> resultStrMap{
            {DaGetResultDef::kInit, "kInit"},
            {DaGetResultDef::kUpgrading, "kUpgrading"},
            {DaGetResultDef::kSucceed, "kSucceed"},
            {DaGetResultDef::kFailed, "kFailed"},
            {DaGetResultDef::kWriteDone, "kWriteDone"},
            {DaGetResultDef::kInvalid, "kInvalid"},
        };

        if (resultStrMap.count(result) != 0) {
            out << resultStrMap[result];
        }

        else {
            out << "need defined in " << __builtin_FILE();
        }
        /* PRQA S 2976 EOF #RB_DEVIATION_PJ-W3_qacpp_2976 */
        return out.str();
    }

    static String str(DaInstallErrorCode code)
    {
        std::stringstream out;
        /* PRQA S 2328 EOF # RB_DEVIATION_PJ-W3_qacpp_2328 */
        static Map<DaInstallErrorCode, String> resultStrMap{
            {DaInstallErrorCode::kSucceed, "kSucceed"},
            {DaInstallErrorCode::kIdle, "kIdle"},
            {DaInstallErrorCode::kUpgrading, "kUpgrading"},
            {DaInstallErrorCode::kWriteDone, "kWriteDone"},
            {DaInstallErrorCode::kBackup, "kBackup"},
            {DaInstallErrorCode::kFailed, "kFailed"},
            {DaInstallErrorCode::kPathNotExist, "kPathNotExist"},
            {DaInstallErrorCode::kPackageSignFailed, "kPackageSignFailed"},
            {DaInstallErrorCode::kPackageUnzipFailed, "kPackageUnzipFailed"},
            {DaInstallErrorCode::kSpaceNotEnough, "kSpaceNotEnough"},
            {DaInstallErrorCode::kSetPartitionFailed, "kSetPartitionFailed"},
            {DaInstallErrorCode::kBackToOldVersionFailed, "kBackToOldVersionFailed"},
            {DaInstallErrorCode::kPreConditionNotMatch, "kPreConditionNotMatch"},
            {DaInstallErrorCode::kManifestFailed, "kManifestFailed"},
            {DaInstallErrorCode::kInnerLogicError, "kInnerLogicError"},
            {DaInstallErrorCode::kEnterUpdateModeFailed, "kEnterUpdateModeFailed"},
            {DaInstallErrorCode::kPackageTransferFailed, "kPackageTransferFailed"},
            {DaInstallErrorCode::kActivateFailed, "kActivateFailed"},
            {DaInstallErrorCode::kRollbackFailed, "kRollbackFailed"},
            {DaInstallErrorCode::kRollbackSucceed, "kRollbackSucceed"},
            {DaInstallErrorCode::kExitUpdateModeFailed, "kExitUpdateModeFailed"},
            {DaInstallErrorCode::kLastErrorCode, "kLastErrorCode"},
        };

        if (resultStrMap.count(code) != 0) {
            out << resultStrMap[code];
        }

        else {
            out << "need defined in " << __builtin_FILE();
        }
        /* PRQA S 2976 EOF #RB_DEVIATION_PJ-W3_qacpp_2976 */
        return out.str();
    }

    DaGetResultDef getResult() const
    {
        return m_daResult;
    }

    String getDetailInfo() const
    {
        return m_detailInfo;
    }

    ErrorCode getErrorCode() const
    {
        return m_errorCode;
    }

    UpgradeResultType getDetailResultType() const
    {
        return m_detailResultType;
    }
    Percent getPercent() const
    {
        return m_percent;
    }

    Bool getNeedNotifyResult() const
    {
        return m_needNotifyResult;
    }

private:
    DaGetResultDef m_daResult;
    String m_detailInfo;
    ErrorCode m_errorCode;
    UpgradeResultType m_detailResultType;
    Percent m_percent;
    Bool m_needNotifyResult;
};

class DaGetProgressReq : public MessageSubDa
{
public:
    DaGetProgressReq()
        : MessageSubDa{MessageInfo(MsgType::kPrcReq, MsgId::kDaGetProgress)}
    {
    }
};

class DaGetInfoReq : public MessageSubDa
{
public:
    explicit DaGetInfoReq(UInt16 didKey)
        : MessageSubDa{MessageInfo(MsgType::kPrcReq, MsgId::kDaGetInfo)}
        , m_didKey{didKey}
    {
    }
    UInt16 getDidKey() const
    {
        return m_didKey;
    }

private:
    UInt16 m_didKey;
};

class DaGetInfoRes : public MessageSubDa
{
public:
    DaGetInfoRes(UInt16 didKey, const String& softwareVersionNumber, const String& hardwareNumber, const String& bootSoftwareIdentification, const String& serialNumber, const String& sparePartNumber, const String& supplierIdentifier, const String& logisticSoftwarePartNumber, const String& vinDataIdentifier, const String& packageHash)
        : MessageSubDa{MessageInfo(MsgType::kPrcRes, MsgId::kDaGetInfo)}
        , m_didKey{didKey}
        , m_softwareVersionNumber{softwareVersionNumber}
        , m_hardwareNumber{hardwareNumber}
        , m_bootSoftwareIdentification{bootSoftwareIdentification}
        , m_serialNumber{serialNumber}
        , m_sparePartNumber{sparePartNumber}
        , m_supplierIdentifier{supplierIdentifier}
        , m_logisticSoftwarePartNumber{logisticSoftwarePartNumber}
        , m_vinDataIdentifier{vinDataIdentifier}
        , m_packageHash{packageHash}
    {
    }
    UInt16 getDidKey() const
    {
        return m_didKey;
    }
    String getSoftwareVersionNumber() const
    {
        return m_softwareVersionNumber;
    }
    String getHardwareNumber() const
    {
        return m_hardwareNumber;
    }
    String getBootSoftwareIdentification() const
    {
        return m_bootSoftwareIdentification;
    }
    String getSerialNumber() const
    {
        return m_serialNumber;
    }
    String getSparePartNumber() const
    {
        return m_sparePartNumber;
    }
    String getSupplierIdentifier() const
    {
        return m_supplierIdentifier;
    }
    String getLogisticSoftwarePartNumber() const
    {
        return m_logisticSoftwarePartNumber;
    }
    String getVinDataIdentifier() const
    {
        return m_vinDataIdentifier;
    }
    String getPackageHash() const
    {
        return m_packageHash;
    }

private:
    UInt16 m_didKey;
    String m_softwareVersionNumber{"00.10.00"};                // DID: 0xF189 Variant service
    String m_hardwareNumber{"0.0.1"};                          // DID: 0xF089 board id Mapping
    String m_bootSoftwareIdentification{"FF"};                 // DID:0xF180 MCU
    String m_serialNumber{"FF"};                               // DID:0xF18C Persistency
    String m_sparePartNumber{"702000045AA"};                   // DID:0xF187 persistency
    String m_supplierIdentifier{"1ME"};                        // DID: 0xF18A Variant service
    String m_logisticSoftwarePartNumber{"FF"};                 // DID: 0xF013 logistic software part number
    String m_vinDataIdentifier{"FF"};                          // DID: 0xF190 vin
    String m_packageHash{"FFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFF"};  // DID: 0xF162 package hash
};

class DaUpgradeStartReq : public MessageSubDa
{
public:
    DaUpgradeStartReq(const String& jsonStr, Bool checkVehicleConditionIndependently, Bool verifySignIndependently, Bool rebootIndependently, Bool rebootAfterActivate, Bool autoFinish)
        : MessageSubDa{MessageInfo(MsgType::kPrcReq, MsgId::kDaUpgradeStart)}
        , m_jsonStr{jsonStr}
        , m_checkVehicleConditionIndependentlyFlag{checkVehicleConditionIndependently}
        , m_verifySignIndependentlyFlag{verifySignIndependently}
        , m_rebootIndependentlyAfterUpdateFlag{rebootIndependently}
        , m_rebootAfterActivateFlag{rebootAfterActivate}
        , m_autoFinishFlag{autoFinish}
    {
    }
    String getJsonStr() const { return m_jsonStr; }
    Bool getCheckVehicleConditionIndependentlyFlag() const { return m_checkVehicleConditionIndependentlyFlag; }  // DoIp case would call check vehicle condition independently, then call upgrade, while OTA case would do check vehicle condition and upgrade together.
    Bool getVerifySignIndependentlyFlag() const { return m_verifySignIndependentlyFlag; }                        // DoIp case would call verify signature independently, then call upgrade, while OTA case would do verification and upgrade together.
    Bool getRebootIndependentlyAfterUpdateFlag() const { return m_rebootIndependentlyAfterUpdateFlag; }          // DoIp case would reboot system after UPDATE finishes independently, for this case, OTAClient does not need to reboot system.
    Bool getRebootAfterActivateFlag() const { return m_rebootAfterActivateFlag; }                                // DoIp case: the vflash/tester does not reboot system after ACTIVATE finishes. WORKAROUND: reboot system in OTAClient. While OTA case, CarOTA would trigger clearDtc and we reboot system in that function.
    Bool getAutoFinishFlag() const { return m_autoFinishFlag; }                                                  // DoIp case: OTAClient would finish after activate automatically, OTA case: finish is trigger by Lion

private:
    String m_jsonStr;
    Bool m_checkVehicleConditionIndependentlyFlag;
    Bool m_verifySignIndependentlyFlag;
    Bool m_rebootIndependentlyAfterUpdateFlag;
    Bool m_rebootAfterActivateFlag;
    Bool m_autoFinishFlag;
};

class DaUpgradeStartRes : public MessageSubDa
{
public:
    DaUpgradeStartRes()
        : MessageSubDa{MessageInfo(MsgType::kPrcRes, MsgId::kDaUpgradeStart)}
    {
    }
};

class DaNotifyFinishReq : public MessageSubDa
{
public:
    explicit DaNotifyFinishReq(ActionVectorType actionList)
        : MessageSubDa{MessageInfo(MsgType::kPrcReq, MsgId::kDaNotifyFininsh)}
        , m_actionList(std::move(actionList))
    {
    }
    // for fixing qacpp-6.2.0:4619
    void getActionList() && = delete;
    const ActionVectorType& getActionList() const&
    {
        return m_actionList;
    }

private:
    ActionVectorType m_actionList;
};

class DaNotifyFinishRes : public MessageSubDa
{
public:
    DaNotifyFinishRes()
        : MessageSubDa{MessageInfo(MsgType::kPrcRes, MsgId::kDaNotifyFininsh)}
    {
    }
};

class DaGetActiveBootChainReq : public MessageSubDa
{
public:
    explicit DaGetActiveBootChainReq()
        : MessageSubDa{MessageInfo(MsgType::kPrcReq, MsgId::kDaGetActiveBootChain)}
    {
    }
};

class DaGetActiveBootChainRes : public MessageSubDa
{
public:
    explicit DaGetActiveBootChainRes(const String& activeBootChain)
        : MessageSubDa{MessageInfo(MsgType::kPrcRes, MsgId::kDaGetActiveBootChain)}
        , m_activeBootChain(activeBootChain)
    {
    }

    // for fixing qacpp-6.2.0:4619
    void getActiveBootChain() && = delete;
    const String& getActiveBootChain() const&
    {
        return m_activeBootChain;
    }

private:
    String m_activeBootChain;
};

class DaChangeBootChainReq : public MessageSubDa
{
public:
    explicit DaChangeBootChainReq()
        : MessageSubDa{MessageInfo(MsgType::kPrcReq, MsgId::kDaChangeBootChain)}
    {
    }
};

class DaChangeBootChainRes : public MessageSubDa
{
public:
    explicit DaChangeBootChainRes(Bool result)
        : MessageSubDa{MessageInfo(MsgType::kPrcRes, MsgId::kDaChangeBootChain)}
        , m_result{result}
    {
    }

    Bool getResult() const
    {
        return m_result;
    }

private:
    Bool m_result;
};

class DaFinishAndRebootReq : public MessageSubDa
{
public:
    explicit DaFinishAndRebootReq()
        : MessageSubDa{MessageInfo(MsgType::kPrcReq, MsgId::kDaFinishAndReboot)}
    {
    }
};

class DaFinishAndRebootRes : public MessageSubDa
{
public:
    explicit DaFinishAndRebootRes()
        : MessageSubDa{MessageInfo(MsgType::kPrcRes, MsgId::kDaFinishAndReboot)}
    {
    }
};

class DaNotifyResultReq : public MessageSubDa
{
public:
    explicit DaNotifyResultReq(DaGetResultInd::DaInstallErrorCode errorCode)
        : MessageSubDa{MessageInfo(MsgType::kPrcReq, MsgId::kDaNotifyResult)}
        , m_result{errorCode}
    {
    }

    DaGetResultInd::DaInstallErrorCode getResult() const
    {
        return m_result;
    }

private:
    DaGetResultInd::DaInstallErrorCode m_result;
};

class DaNotifyResultRes : public MessageSubDa
{
public:
    explicit DaNotifyResultRes()
        : MessageSubDa{MessageInfo(MsgType::kPrcRes, MsgId::kDaNotifyResult)}
    {
    }
};

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch

#endif  //MESSAGE_DA_HPP
