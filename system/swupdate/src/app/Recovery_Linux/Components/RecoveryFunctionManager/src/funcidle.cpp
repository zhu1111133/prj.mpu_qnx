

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

/// @file         src/app/otaclient/Components/FunctionManager/inc/funcidle.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#include <iostream>
#include "funcidle.hpp"
#include "event.hpp"
#include "typeconvert.hpp"
#include "message_fun.hpp"
#include "upgradehistory.hpp"
#include "jsonHelper.hpp"
#include "message_stm.hpp"
#include "fileUtility.hpp"
#include "recoverypath.hpp"
#include "message_web.hpp"

namespace bosch
{
namespace bsw
{
namespace recovery
{
using bosch::bsw::swupdate::com::ErrorCode;
using bosch::bsw::swupdate::com::EventId;

FuncId FuncIdle::proc(Message& msg)
{
    const auto msgId = msg.getMsgId();
    if (m_funcMap.count(msgId) != 0UL) {
        return m_funcMap[msgId](msg);
    }
    else {
        return m_funcMap[MsgId::kError](msg);
    }
}
FuncId FuncIdle::daUpgradeStart(Message& msg)
{
    STUB;
    const WebUpgradeStartReq* const reqMsg = dynamic_cast<WebUpgradeStartReq*>(&msg);
    if (reqMsg) {
        // response da provider first, do not block http request
        getEvent().sendEvent(msg.getSeqId(), reqMsg->getSrcId() /*EventId::EventDaProvider*/, std::make_unique<WebUpgradeStartRes>());

        m_paraRef.dataMgr->reset();

        m_paraRef.dataMgr->setUpgradeResult(swupdate::com::UpgradeResultType::kPreInstalling);
        notifyProgress();
        OtaPersistence::setVerifySignIndependentlyFlag(m_paraRef.persistence, reqMsg->getVerifySignIndependentlyFlag());

        String jsonStr = reqMsg->getJsonStr();
        Object::Ptr objectPtr = swupdate::util::json::extract(swupdate::util::json::parse(jsonStr.c_str()));
        String packagePath = swupdate::util::json::get(objectPtr, "config");

        Log_Info(m_paraRef.log) << "config: " << packagePath;

        if (swupdate::utl::fileExists(packagePath)) {
            m_pkgMgr->setPackagePath(packagePath);
        }
        else {
            m_paraRef.dataMgr->setUpgradeResult(swupdate::com::UpgradeResultType::kPreInstallFailed);
            m_paraRef.dataMgr->setDetailInfo(packagePath + " not exist!!");
            notifyProgress();

            // error message
            Log_Error(m_paraRef.log) << "package not exist";
            // XXX send back a message to da provider with error code
            getEvent().sendEvent(msg.getSeqId(), msg.getSrcId() /*EventId::EventDaProvider*/, std::make_unique<WebUpgradeStartRes>());
            // next function is still idle
            return FuncId::kIdle;
        }

        String rsaPath = swupdate::util::json::get(objectPtr, "rsa");
        Log_Info(m_paraRef.log) << "rsa: " << rsaPath;
        if (swupdate::utl::fileExists(rsaPath)) {
            String sigPath = ota_paths::SIGNATURE_PATH;
            if (m_pkgMgr->parseSigFile(rsaPath, sigPath)) {
                m_pkgMgr->setSigFilePath(sigPath);
            }
            else {
                m_paraRef.dataMgr->setUpgradeResult(swupdate::com::UpgradeResultType::kPreInstallFailed);
                m_paraRef.dataMgr->setDetailInfo("parse sigFile failed");
                Log_Warn(m_paraRef.log) << "parse sigFile failed";
                notifyProgress();

                // XXX send back a message to da provider with error code
                getEvent().sendEvent(msg.getSeqId(), msg.getSrcId() /*EventId::EventDaProvider*/, std::make_unique<WebUpgradeStartRes>());
                // next function is still idle
                return FuncId::kIdle;
            }
        }
        else {
            m_paraRef.dataMgr->setUpgradeResult(swupdate::com::UpgradeResultType::kPreInstallFailed);
            m_paraRef.dataMgr->setDetailInfo(rsaPath + " not exist!!");
            notifyProgress();
            // error message
            Log_Error(m_paraRef.log) << "rsa not exist";
            // XXX send back a message to da provider with error code
            getEvent().sendEvent(msg.getSeqId(), msg.getSrcId() /*EventId::EventDaProvider*/, std::make_unique<WebUpgradeStartRes>());
            // next function is still idle
            return FuncId::kIdle;
        }
    }
    else {
        // error message
        Log_Error(m_paraRef.log) << "not DaUpgradeStartReq message";
        // XXX send back a message to da provider with error code
        getEvent().sendEvent(msg.getSeqId(), msg.getSrcId() /*EventId::EventDaProvider*/, std::make_unique<WebUpgradeStartRes>());
        // next function is still idle
        return FuncId::kIdle;
    }

    return FuncId::kCampaign;
}

void FuncIdle::updateFinish()
{
    OtaPersistence::setStartUpdateFlag(m_paraRef.persistence, false);
    OtaPersistence::setDoingCampaignFlag(m_paraRef.persistence, false);
}

void FuncIdle::resetResource()
{
    // send reset message to any component which needs to reset resource
}

}  // namespace recovery
}  // namespace bsw
}  // namespace bosch
