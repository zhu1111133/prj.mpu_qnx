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

/// @file         src/app/pkg_manager_test/Components/ParamProvider/ParamProvider.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       XQU7SGH
/// @version
/// @remarks

#include "paramprovider.hpp"

#include "typesdefine.hpp"
#include "eventservice.hpp"
#include "event.hpp"
#include "message_fun.hpp"
#include "message_param.hpp"

namespace bosch
{
namespace bsw
{
namespace param
{
using bosch::bsw::swupdate::com::kNewSeqId;

ParamProvider::ParamProvider(ComponentParameterRef& paraRef, Event::Ptr eventPtr, const ara::com::InstanceIdentifier& instance, ara::com::MethodCallProcessingMode mode)
    : EventService(std::move(eventPtr), "ParamProvider")
    , com::bosch::wave3::param::skeleton::ParamInterfacePackageSkeleton(instance, mode)
    , m_paraRef{paraRef}
    , m_id{instance}
    , m_pkgMgr{std::make_unique<PkgMgr>(paraRef)}
{
    std::ignore = mode;
    Log_Debug(m_paraRef.log) << "create ParamProvider";
    registerEventCallback(MsgId::kParameterInstall, std::bind(&ParamProvider::InstallRes, this, std::placeholders::_1));
    registerEventCallback(MsgId::kParameterRollback, std::bind(&ParamProvider::RollbackRes, this, std::placeholders::_1));
    registerEventCallback(MsgId::kParameterFinish, std::bind(&ParamProvider::FinishRes, this, std::placeholders::_1));
}

ParamProvider::~ParamProvider()
{
    logCnt();
}

void ParamProvider::logCnt() const
{
    STUB;
    // Log_Debug(m_paraRef.log) << "called TransferData cnt: " << m_reqCounter.transferDataCnt;
    // Log_Debug(m_paraRef.log) << "called GetSwProcessProgress cnt: " << m_reqCounter.swProcessProgressCnt;
}

void ParamProvider::start()
{
    EventService::start();
    Log_Debug(m_paraRef.log) << "start";
    // std::ignore = CurrentStatus.Update(PackageManagerStatusType::kIdle);
    Log_Info(m_paraRef.log) << "OfferService";
    std::ignore = OfferService();
}
void ParamProvider::stop()
{
    EventService::stop();
    StopOfferService();
    Log_Debug(m_paraRef.log) << "stop";
}

ara::core::Future<OutputGetInfo> ParamProvider::GetInfo(void)
{
    STUB;
    ara::core::Promise<OutputGetInfo> promise;
    const String key{"VEHICLE_MANUFACTURE_ECU_SOFTWARE_VER"};
    String val = m_pkgMgr->getValFromBuildInfo(key);
    OutputGetInfo res;
    Log_Info(m_paraRef.log) << "GetInfo() " << val;
    res.version_info = val.c_str();
    promise.set_value(res);
    return promise.get_future();
}

/* PRQA S 2009 EOF #RB_DEVIATION_PJ-W3_qacpp_2009 */
ara::core::Future<OutputInstall> ParamProvider::Install(const ParamPackagePathType packagePath, const ParamManifestPathType manifestPath)
{
    STUB;
    Promise<OutputInstall> p;
    Future<OutputInstall> f = p.get_future();
    auto msgPtr = std::make_unique<ParamInstallReq>(packagePath, manifestPath);
    SeqId id = m_event.setMsgId(*msgPtr.get());
    safeMapEmplace(id, std::move(p));
    m_event.sendEvent(EventId::EventParameterFunctionManager, std::move(msgPtr));
    f.wait();
    return f;
}

ara::core::Future<OutputFinish> ParamProvider::Finish(void)
{
    STUB;
    Promise<OutputFinish> p;
    Future<OutputFinish> f = p.get_future();
    auto msgPtr = std::make_unique<ParamFinishReq>();
    SeqId id = m_event.setMsgId(*msgPtr.get());
    safeMapEmplace(id, std::move(p));
    m_event.sendEvent(EventId::EventParameterFunctionManager, std::move(msgPtr));
    f.wait();
    return f;
}

ara::core::Future<OutputRollback> ParamProvider::Rollback(void)
{
    STUB;
    Promise<OutputRollback> p;
    Future<OutputRollback> f = p.get_future();
    auto msgPtr = std::make_unique<ParamRollbackReq>();
    SeqId id = m_event.setMsgId(*msgPtr.get());
    safeMapEmplace(id, std::move(p));
    m_event.sendEvent(EventId::EventParameterFunctionManager, std::move(msgPtr));
    f.wait();
    return f;
}

void ParamProvider::InstallRes(Message& msg)
{
    // STUB;
    bool result = false;
    OutputInstall out{};
    out.install_result = InstallResult::kSuccess;
    if (!msg.isError()) {
        /* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
        const ParamInstallRes* const installPkgRes = dynamic_cast<ParamInstallRes*>(&msg);
        if (installPkgRes != nullptr) {
            result = installPkgRes->getResult();

            if (!result) {
                Log_Error(m_paraRef.log) << __func__ << " error: " << msg.getErrCode();
                out.install_result = InstallResult::kFailed;
            }
        }
        else {
            Log_Warn(m_paraRef.log) << "not ParamInstallRes msg";
        }
    }
    else {
        Log_Error(m_paraRef.log) << __func__ << " error: " << msg.getErrCode();
        out.install_result = InstallResult::kFailed;
    }

    auto pr = safeMapAt(msg.getSeqId());
    Promise<OutputInstall>* p = pr.get<Promise<OutputInstall>>();
    if (nullptr != p) {
        p->set_value(out);
        safeMapErase(msg.getSeqId());
    }
    else {
        Log_Error(m_paraRef.log) << "This error will block the Response";
    }
}

void ParamProvider::FinishRes(Message& msg)
{
    // STUB;
    bool result = false;
    OutputFinish out{};
    if (!msg.isError()) {
        /* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
        const ParamFinishRes* const finishRes = dynamic_cast<ParamFinishRes*>(&msg);
        if (finishRes != nullptr) {
            result = finishRes->getResult();

            if (!result) {
                Log_Error(m_paraRef.log) << __func__ << " error: " << msg.getErrCode();
                /* PRQA S 4899 EOF #RB_DEVIATION_PJ-W3_qacpp_4899 */
                out.error_code = static_cast<ParameterErrorsType>(msg.getErrCode());
            }
        }
        else {
            Log_Warn(m_paraRef.log) << "not ParamFinishRes msg";
        }
    }
    else {
        Log_Error(m_paraRef.log) << __func__ << " error: " << msg.getErrCode();
        /* PRQA S 4899 EOF #RB_DEVIATION_PJ-W3_qacpp_4899 */
        out.error_code = static_cast<ParameterErrorsType>(msg.getErrCode());
    }

    auto pr = safeMapAt(msg.getSeqId());
    Promise<OutputFinish>* p = pr.get<Promise<OutputFinish>>();
    if (nullptr != p) {
        p->set_value(out);
        safeMapErase(msg.getSeqId());
    }
    else {
        Log_Error(m_paraRef.log) << "This error will block the Response";
    }
}

void ParamProvider::RollbackRes(Message& msg)
{
    // STUB;
    bool result = false;
    OutputRollback out{};
    if (!msg.isError()) {
        /* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
        const ParamRollbackRes* const rollbackRes = dynamic_cast<ParamRollbackRes*>(&msg);
        if (rollbackRes != nullptr) {
            result = rollbackRes->getResult();

            if (!result) {
                Log_Error(m_paraRef.log) << __func__ << " error: " << msg.getErrCode();
                /* PRQA S 4899 EOF #RB_DEVIATION_PJ-W3_qacpp_4899 */
                out.error_code = static_cast<ParameterErrorsType>(msg.getErrCode());
            }
        }
        else {
            Log_Warn(m_paraRef.log) << "not RollbackRes msg";
        }
    }
    else {
        Log_Error(m_paraRef.log) << __func__ << " error: " << msg.getErrCode();
        /* PRQA S 4899 EOF #RB_DEVIATION_PJ-W3_qacpp_4899 */
        out.error_code = static_cast<ParameterErrorsType>(msg.getErrCode());
    }

    auto pr = safeMapAt(msg.getSeqId());
    Promise<OutputRollback>* p = pr.get<Promise<OutputRollback>>();
    if (nullptr != p) {
        p->set_value(out);
        safeMapErase(msg.getSeqId());
    }
    else {
        Log_Error(m_paraRef.log) << "This error will block the Response";
    }
}

void ParamProvider::safeMapEmplace(SeqId seqId, ParamProvider::DoPromiseType&& pr)
{
    // Log_Trace(m_paraRef.log) << "safeMapEmplace:" << seqId;
    const std::lock_guard<std::mutex> lock(m_promiseMapMutex);
    /* PRQA S 4126 EOF #RB_DEVIATION_PJ-W3_qacpp_4126 */
    std::ignore = m_promiseMap.emplace(seqId, std::move(pr));
}
ParamProvider::DoPromiseType&& ParamProvider::safeMapAt(SeqId seqId)
{
    // Log_Trace(m_paraRef.log) << "safeMapAt:" << seqId;
    const std::lock_guard<std::mutex> lock(m_promiseMapMutex);
    return std::move(m_promiseMap[seqId]);
}
void ParamProvider::safeMapErase(SeqId seqId)
{
    // Log_Trace(m_paraRef.log) << "safeMapErase:" << seqId;
    const std::lock_guard<std::mutex> lock(m_promiseMapMutex);
    auto erase_result = m_promiseMap.erase(seqId);
    std::ignore = erase_result;
}
}  // namespace param
}  // namespace bsw
}  // namespace bosch
