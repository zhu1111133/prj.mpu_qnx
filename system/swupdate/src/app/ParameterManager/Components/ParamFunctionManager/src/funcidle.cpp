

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

/// @file         src/app/Ucm/Components/FunctionManager/inc/funcidle.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#include "funcidle.hpp"
#include "event.hpp"
#include "message_fun.hpp"
#include "message_stm.hpp"
#include "message_param.hpp"
#include "paramersistence.hpp"
#include "fileUtility.hpp"
#include "message_security.hpp"

namespace bosch
{
namespace bsw
{
namespace param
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

/* PRQA S 4212 EOF # RB_DEVIATION_PJ-W3_qacpp_4212 */
FuncId FuncIdle::startupCheck(const Message& msg) const
{
    std::ignore = msg;
    return FuncId::kCampaign;
}

FuncId FuncIdle::installPkgReq(Message& msg) const
{
    STUB;
    /* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
    const ParamInstallReq* const rmsg = dynamic_cast<ParamInstallReq*>(&msg);
    // if happen, ignore and stay in current phase
    if (nullptr == rmsg) {
        Log_Error(m_paraRef.log) << "ParamInstallReq is null";
        return getFuncId();
    }
    // check file exist
    if (swupdate::utl::fileExists(rmsg->getZipPath()) && swupdate::utl::fileExists(rmsg->getManifestPath())) {
        // space size check
        std::size_t zip_size = swupdate::utl::fileGetSize(rmsg->getZipPath());
        std::size_t mainifest_size = swupdate::utl::fileGetSize(rmsg->getManifestPath());

        UInt64 total_size = static_cast<UInt64>(zip_size) + static_cast<UInt64>(mainifest_size);

        if (total_size < m_pkgMgr->getAvailableSpace(param_paths::PARAM_INSTALL_PKG_DIR)) {
            // copy the zip and manifest to param path
            swupdate::utl::copyFile(rmsg->getZipPath().c_str(), param_paths::PARAM_INSTALL_PKG_FILE.c_str());
            swupdate::utl::copyFile(rmsg->getManifestPath().c_str(), param_paths::PARAM_INSTALL_PKG_MANIFEST.c_str());
            Log_Info(m_paraRef.log) << "copy " << rmsg->getZipPath() << " to " << param_paths::PARAM_INSTALL_PKG_FILE;
            Log_Info(m_paraRef.log) << "copy " << rmsg->getManifestPath() << " to " << param_paths::PARAM_INSTALL_PKG_MANIFEST;
            // go to state CampaignPhaseInstall
            return FuncId::kCampaign;
        }
    }
    else {
        Log_Error(m_paraRef.log) << "package file or manifest not exist" << rmsg->getZipPath() << " : " << rmsg->getManifestPath();
    }

    // notify ucm the install cmd is finish, and the install result is ng
    m_event.sendEvent(msg.getSeqId(), EventId::EventParameterFunctionManager, std::make_unique<FuncParameterCheckFinish>(false, false));
    return FuncId::kIdle;
}

FuncId FuncIdle::checkFinish(Message& msg) const
{
    STUB;
    /* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
    const FuncParameterCheckFinish* const rmsg = dynamic_cast<FuncParameterCheckFinish*>(&msg);
    // if happen, ignore and stay in current phase
    if (nullptr == rmsg) {
        Log_Error(m_paraRef.log) << "FuncParameterCheckFinish is null";
        return getFuncId();
    }
    // success
    if (rmsg->getResult()) {
        if (rmsg->getNotifySTM()) {
            // notify stm to start asw application, and the check result is ok
            Log_Info(m_paraRef.log) << "notify stm to start asw application, and the check result is ok";
            m_event.sendEvent(msg.getSeqId(), EventId::EventStmRequester, std::make_unique<StmParamCheckFinishInd>(true));
        }
        else {
            // notify ucm the install cmd is finish, and the install result is ok
            Log_Info(m_paraRef.log) << "notify ucm the install cmd is finish, and the install result is ok";
            m_event.sendEvent(msg.getSeqId(), EventId::EventParameterProvider, std::make_unique<ParamInstallRes>(true));
        }
    }
    // failed
    else {
        if (rmsg->getNotifySTM()) {
            // notify stm to start asw application, and the check result is ng
            Log_Info(m_paraRef.log) << "notify stm to start asw application, and the check result is ng";
            m_event.sendEvent(msg.getSeqId(), EventId::EventStmRequester, std::make_unique<StmParamCheckFinishInd>(false));
        }
        else {
            // notify ucm the install cmd is finish, and the install result is ng
            Log_Info(m_paraRef.log) << "notify ucm the install cmd is finish, and the install result is ng";
            m_event.sendEvent(msg.getSeqId(), EventId::EventParameterProvider, std::make_unique<ParamInstallRes>(false));
        }
    }

    return FuncId::kIdle;
}

FuncId FuncIdle::rollback(const Message& msg) const
{
    std::ignore = msg;
    return FuncId::kCampaign;
}
FuncId FuncIdle::finish(const Message& msg) const
{
    std::ignore = msg;
    return FuncId::kCampaign;
}
FuncId FuncIdle::rollbackRes(Message& msg) const
{
    const FuncParameterRollbackRes* const rmsg = dynamic_cast<FuncParameterRollbackRes*>(&msg);
    // if happen, ignore and stay in current phase
    if (nullptr == rmsg) {
        Log_Error(m_paraRef.log) << "FuncParameterRollbackRes is null";
        return getFuncId();
    }
    m_event.sendEvent(msg.getSeqId(), EventId::EventParameterProvider, std::make_unique<ParamRollbackRes>(rmsg->getResult()));
    return FuncId::kIdle;
}
FuncId FuncIdle::finishRes(Message& msg) const
{
    const FuncParameterFinishRes* const rmsg = dynamic_cast<FuncParameterFinishRes*>(&msg);
    // if happen, ignore and stay in current phase
    if (nullptr == rmsg) {
        Log_Error(m_paraRef.log) << "FuncParameterFinishRes is null";
        return getFuncId();
    }
    m_event.sendEvent(msg.getSeqId(), EventId::EventParameterProvider, std::make_unique<ParamFinishRes>(rmsg->getResult()));
    return FuncId::kIdle;
}

}  // namespace param
}  // namespace bsw
}  // namespace bosch
