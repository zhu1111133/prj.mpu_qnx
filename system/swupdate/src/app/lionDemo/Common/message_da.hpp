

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
using GetInfoOutput = MessageHttp;
using UpgradeStartOutput = MessageHttp;
using NotifyFinishOutput = MessageHttp;

enum class FinishAction : UInt16
{
    kCleanDTC = 0x0001,
};

using ActionVectorType = Vector<FinishAction>;

class MessageSubDa : public Message
{
public:
    explicit MessageSubDa(const MessageInfo& msgInfo)
        : Message(msgInfo)
    {
    }
};

class DaGetReadyReq : public MessageSubDa
{
public:
    DaGetReadyReq()
        : MessageSubDa(MessageInfo(MsgType::kPrcReq, MsgId::kDaGetReady))
    {
    }
};

class DaGetReadyRes : public MessageSubDa
{
public:
    explicit DaGetReadyRes(Bool ready)
        : MessageSubDa(MessageInfo(MsgType::kPrcRes, MsgId::kDaGetReady))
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
        : MessageSubDa(MessageInfo(MsgType::kPrcReq, MsgId::kDaGetResult))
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
        : MessageSubDa(MessageInfo(MsgType::kPrcRes, MsgId::kDaGetResult))
        , m_result(std::move(upgradeResultType))
        , m_detailInfo(std::move(detailinfo))
        , m_errorcode(std::move(errorcode))
    {
    }
    DaGetResultDef getResult() const
    {
        return m_result;
    }

    const String& getDetailInfo() const
    {
        return m_detailInfo;
    }

    ErrorCode getErrorCode() const
    {
        return m_errorcode;
    }

    DaGetResultDef m_result;

private:
    String m_detailInfo;
    ErrorCode m_errorcode;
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
        kInvalid = 0x04U,
    };

    DaGetResultInd(DaGetResultDef upgradeResultType, String detailinfo, ErrorCode errorcode, UpgradeResultType detailResultType, Percent percent)
        : MessageSubDa(MessageInfo(MsgType::kEvtInd, MsgId::kDaGetResultInd))
        , m_daResult(upgradeResultType)
        , m_detailInfo(std::move(detailinfo))
        , m_errorcode(std::move(errorcode))
        , m_detailResultType(std::move(detailResultType))
        , m_percent(std::move(percent))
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

    DaGetResultDef getResult() const
    {
        return m_daResult;
    }

    const String& getDetailInfo() const
    {
        return m_detailInfo;
    }

    ErrorCode getErrorCode() const
    {
        return m_errorcode;
    }

    UpgradeResultType getDetailResultType() const
    {
        return m_detailResultType;
    }
    Percent getPercent() const
    {
        return m_percent;
    }

private:
    DaGetResultDef m_daResult;
    String m_detailInfo;
    ErrorCode m_errorcode;
    UpgradeResultType m_detailResultType;
    Percent m_percent;
};

class DaGetInfoReq : public MessageSubDa
{
public:
    DaGetInfoReq()
        : MessageSubDa(MessageInfo(MsgType::kPrcReq, MsgId::kDaGetInfo))
    {
    }
};

class DaGetInfoRes : public MessageSubDa
{
public:
    DaGetInfoRes(const String& softwareVersionNumber, const String& hardwareNumber, const String& bootSoftwareIdentification, const String& serialNumber, const String& sparePartNumber, const String& supplierIdentifier)
        : MessageSubDa(MessageInfo(MsgType::kPrcRes, MsgId::kDaGetInfo))
        , m_softwareVersionNumber{softwareVersionNumber}
        , m_hardwareNumber{hardwareNumber}
        , m_bootSoftwareIdentification{bootSoftwareIdentification}
        , m_serialNumber{serialNumber}
        , m_sparePartNumber{sparePartNumber}
        , m_supplierIdentifier{supplierIdentifier}
    {
    }

    const String& getSoftwareVersionNumber() const
    {
        return m_softwareVersionNumber;
    }
    const String& getHardwareNumber() const
    {
        return m_hardwareNumber;
    }
    const String& getBootSoftwareIdentification() const
    {
        return m_bootSoftwareIdentification;
    }
    const String& getSerialNumber() const
    {
        return m_serialNumber;
    }
    const String& getSparePartNumber() const
    {
        return m_sparePartNumber;
    }
    const String& getSupplierIdentifier() const
    {
        return m_supplierIdentifier;
    }

private:
    String m_softwareVersionNumber{"00.10.00"};  // DID: 0xF189 Variant service
    String m_hardwareNumber{"0.0.1"};            // DID: 0xF089 board id Mapping
    String m_bootSoftwareIdentification{"FF"};   // DID:0xF180 MCU
    String m_serialNumber{"FF"};                 // DID:0xF18C Persistency
    String m_sparePartNumber{"702000045AA"};     // DID:0xF187 persistency
    String m_supplierIdentifier{"1ME"};          // DID: 0xF18A Variant service
};

class DaUpgradeStartReq : public MessageSubDa
{
public:
    DaUpgradeStartReq(const String& jsonStr, Bool checkVehicleConditionIndependently, Bool verifySignIndependently, Bool rebootIndependently, Bool rebootAfterActivate, Bool setFingerprintMyself)
        : MessageSubDa(MessageInfo(MsgType::kPrcReq, MsgId::kDaUpgradeStart))
        , m_jsonStr{jsonStr}
        , m_checkVehicleConditionIndependentlyFlag{checkVehicleConditionIndependently}
        , m_verifySignIndependentlyFlag{verifySignIndependently}
        , m_rebootIndependentlyAfterUpdateFlag{rebootIndependently}
        , m_rebootAfterActivateFlag{rebootAfterActivate}
        , m_setFingerprintMyselfFlag{setFingerprintMyself}
    {
    }
    const String& getJsonStr() const { return m_jsonStr; }
    Bool getCheckVehicleConditionIndependentlyFlag() const { return m_checkVehicleConditionIndependentlyFlag; }  // DoIp case would call check vehicle condition independently, then call upgrade, while OTA case would do check vehicle condition and upgrade together.
    Bool getVerifySignIndependentlyFlag() const { return m_verifySignIndependentlyFlag; }                        // DoIp case would call verify signature independently, then call upgrade, while OTA case would do verification and upgrade together.
    Bool getRebootIndependentlyAfterUpdateFlag() const { return m_rebootIndependentlyAfterUpdateFlag; }          // DoIp case would reboot system after UPDATE finishes independently, for this case, OTAClient does not need to reboot system.
    Bool getRebootAfterActivateFlag() const { return m_rebootAfterActivateFlag; }                                // DoIp case: the vflash/tester does not reboot system after ACTIVATE finishes. WORKAROUND: reboot system in OTAClient. While OTA case, CarOTA would trigger clearDtc and we reboot system in that function.
    Bool getSetFingerprintMyselfFlag() const { return m_setFingerprintMyselfFlag; }                              // DoIp case: rb-dm would send finger info to OTAClient, and OTAClient writes them to persistence. OTA case: after activating, OTAClient writes time and "OTA001" to persistence

private:
    String m_jsonStr;
    Bool m_checkVehicleConditionIndependentlyFlag;
    Bool m_verifySignIndependentlyFlag;
    Bool m_rebootIndependentlyAfterUpdateFlag;
    Bool m_rebootAfterActivateFlag;
    Bool m_setFingerprintMyselfFlag;
};

class DaUpgradeStartRes : public MessageSubDa
{
public:
    DaUpgradeStartRes()
        : MessageSubDa(MessageInfo(MsgType::kPrcRes, MsgId::kDaUpgradeStart))
    {
    }
};

class DaNotifyFinishReq : public MessageSubDa
{
public:
    explicit DaNotifyFinishReq(ActionVectorType actionList)
        : MessageSubDa(MessageInfo(MsgType::kPrcReq, MsgId::kDaNotifyFininsh))
        , m_actionList(std::move(actionList))
    {
    }
    const ActionVectorType& getActionList() const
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
        : MessageSubDa(MessageInfo(MsgType::kPrcRes, MsgId::kDaNotifyFininsh))
    {
    }
};

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch

#endif  //MESSAGE_DA_HPP
