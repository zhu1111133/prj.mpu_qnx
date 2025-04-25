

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

/// @file         src/app/Recovery_Linux/Common/messaage_web.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       XQU7SGH
/// @version
/// @remarks

#ifndef MESSAAGE_WEB_HPP
#define MESSAAGE_WEB_HPP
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
namespace recovery
{
using swupdate::com::ErrorCode;
using swupdate::com::Message;
using swupdate::com::MessageInfo;
using swupdate::com::MsgId;
using swupdate::com::MsgType;

using Poco::JSON::Object;
using HTTPStatus = Poco::Net::HTTPResponse::HTTPStatus;
class MessageHttp
{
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

using GetResultOutput = MessageHttp;
using UpgradeStartOutput = MessageHttp;

enum class FinishAction : UInt16
{
    kCleanDTC = 0x0001,
};

using ActionVectorType = Vector<FinishAction>;

class MessageWeb : public Message
{
public:
    MessageWeb(const MessageInfo& msgInfo)
        : Message(msgInfo)
    {
    }
};

class WebGetResultReq : public MessageWeb
{
public:
    WebGetResultReq()
        : MessageWeb(MessageInfo(MsgType::kPrcReq, MsgId::kDaGetResult))
    {
    }
};

class WebGetResultRes : public MessageWeb
{
public:
    using WebGetResultDef = enum class InstallStatus : UInt8  /// install status
    {
        kInit = 0x00U,
        kUpgrading = 0x01U,
        kSucceed = 0x02U,
        kFailed = 0x03U,
        kInvalid = 0x04U,
    };

    WebGetResultRes(WebGetResultDef upgradeResultType, String detailinfo, ErrorCode errorcode)
        : MessageWeb(MessageInfo(MsgType::kPrcRes, MsgId::kDaGetResult))
        , m_result{upgradeResultType}
        , m_detailInfo{detailinfo}
        , m_errorcode{errorcode}
    {
    }
    WebGetResultDef getResult() const
    {
        return m_result;
    }

    const String& getDetailInfo() const
    {
        return m_detailInfo;
    }

    ErrorCode getErrorCode()
    {
        return m_errorcode;
    }

    WebGetResultDef m_result;

private:
    String m_detailInfo;
    ErrorCode m_errorcode;
};

class WebGetResultInd : public MessageWeb
{
public:
    using WebGetResultDef = enum class InstallStatus : UInt8  /// install status
    {
        kFailed = 0x00U,
        kConnecting = 0x01U,
        kVerify = 0x02U,
        kUpgrading = 0x03U,
        kSucceed = 0x05U,
        kInvalid = 0x06U,
    };

    WebGetResultInd(WebGetResultDef upgradeResultType, String detailinfo, ErrorCode errorcode, UInt32 progress)
        : MessageWeb(MessageInfo(MsgType::kEvtInd, MsgId::kDaGetResultInd))
        , m_result{upgradeResultType}
        , m_detailInfo{detailinfo}
        , m_errorcode{errorcode}
        , m_progress{progress}
    {
    }

    static String str(WebGetResultDef result)
    {
        std::stringstream out;
        static Map<WebGetResultDef, String> resultStrMap{
            {WebGetResultDef::kConnecting, "kConnecting"},
            {WebGetResultDef::kVerify, "kVerify"},
            {WebGetResultDef::kUpgrading, "kUpgrading"},
            {WebGetResultDef::kSucceed, "kSucceed"},
            {WebGetResultDef::kFailed, "kFailed"},
            {WebGetResultDef::kInvalid, "kInvalid"},
        };

        if (resultStrMap.count(result) != 0) {
            out << resultStrMap[result];
        }

        else {
            out << "need defined in " << __builtin_FILE();
        }
        return out.str();
    }

    WebGetResultDef getResult() const
    {
        return m_result;
    }

    const String& getDetailInfo() const
    {
        return m_detailInfo;
    }

    ErrorCode getErrorCode()
    {
        return m_errorcode;
    }

    UInt32 getProgress() const
    {
        return m_progress;
    }

    WebGetResultDef m_result;

private:
    String m_detailInfo;
    ErrorCode m_errorcode;
    UInt32 m_progress;
};

class WebUpgradeStartReq : public MessageWeb
{
public:
    WebUpgradeStartReq(const String& jsonStr, Bool verifySignIndependently, Bool rebootIndependently)
        : MessageWeb(MessageInfo(MsgType::kPrcReq, MsgId::kDaUpgradeStart))
        , m_jsonStr{jsonStr}
        , m_verifySignIndependentlyFlag{verifySignIndependently}
        , m_rebootIndependentlyAfterUpdateFlag{rebootIndependently}
    {
    }
    const String& getJsonStr() const { return m_jsonStr; }
    Bool getVerifySignIndependentlyFlag() const { return m_verifySignIndependentlyFlag; }                // DoIp case would call verify signature independently, then call upgrade, while OTA case would do verification and upgrade together.
    Bool getRebootIndependentlyAfterUpdateFlag() const { return m_rebootIndependentlyAfterUpdateFlag; }  // DoIp case would reboot system after UPDATE finishes independently, for this case, OTAClient does not need to reboot system.

private:
    String m_jsonStr;
    Bool m_verifySignIndependentlyFlag;
    Bool m_rebootIndependentlyAfterUpdateFlag;
};

class WebUpgradeStartRes : public MessageWeb
{
public:
    WebUpgradeStartRes()
        : MessageWeb(MessageInfo(MsgType::kPrcRes, MsgId::kDaUpgradeStart))
    {
    }
};

}  // namespace recovery
}  // namespace bsw
}  // namespace bosch

#endif  //MESSAAGE_WEB_HPP
