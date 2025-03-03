//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021-2022 by DENSO CORPORATION. All rights reserved.
//
// This file is property of DENSO CORPORATION. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#include <NmExclusiveControlObject.h>
#include <NmSkeletonImp.h>
#include <ara/core/string.h>
#include <atomic>
#include <mutex>

namespace nm
{

ara::core::Future<NetworkStateType> CNmSkeletonImp::getCurrentStateHandler(void) const
{
    std::lock_guard<std::mutex> lk(s_serviceInterfaceUpdateMutex);
    ara::core::Promise<NetworkStateType> promise;
    NetworkStateType fieldData = m_networkHandleState->getCurrentState();
    nm::s_logManager.getLogger()->LogDebug()
        << CLogPrefix{__func__, __FILE__, __LINE__}
        << "getCurrentStateHandler: state:" << (fieldData == NetworkStateType::kFullCom);
    promise.set_value(fieldData);
    return promise.get_future();
}

ara::core::Future<NetworkStateType> CNmSkeletonImp::setRequestedStateHandler(const NetworkStateType f_newState) const
{
    std::lock_guard<std::mutex> lk(s_serviceInterfaceUpdateMutex);
    ara::core::Promise<NetworkStateType> promise;
    m_networkHandleState->setRequestedState(f_newState);
    nm::s_logManager.getLogger()->LogDebug()
        << CLogPrefix{__func__, __FILE__, __LINE__}
        << "setRequestedStateHandler: state:" << (f_newState == NetworkStateType::kFullCom);
    promise.set_value(f_newState);
    return promise.get_future();
}

ara::core::Future<NetworkStateType> CNmSkeletonImp::getRequestedStateHandler(void) const
{
    std::lock_guard<std::mutex> lk(s_serviceInterfaceUpdateMutex);
    ara::core::Promise<NetworkStateType> promise;
    NetworkStateType fieldData = m_networkHandleState->getRequestedState();
    nm::s_logManager.getLogger()->LogDebug()
        << CLogPrefix{__func__, __FILE__, __LINE__}
        << "getRequestedStateHandler: state:" << (fieldData == NetworkStateType::kFullCom);
    promise.set_value(fieldData);
    return promise.get_future();
}

void CNmSkeletonImp::initialize()
{
    NetworkCurrentState.RegisterGetHandler(
        [this]() -> ara::core::Future<NetworkStateType> { return this->getCurrentStateHandler(); });
    NetworkRequestedState.RegisterSetHandler(
        [this](const NetworkStateType newState) -> ara::core::Future<NetworkStateType> {
            return this->setRequestedStateHandler(newState);
        });
    NetworkRequestedState.RegisterGetHandler(
        [this]() -> ara::core::Future<NetworkStateType> { return this->getRequestedStateHandler(); });

    m_networkHandleState->registerCurrentStateUpdateCallback([this](NetworkStateType newState) -> void {
        /* RULECHECKER_comment(1, 1, check_conditional_as_sub_expression, "since this is not sub expression", false) */
        ara::core::String stateStr = (newState == NetworkStateType::kFullCom) ? "kFullCom" : "kNoCom";
        nm::s_logManager.getLogger()->LogDebug()
            << CLogPrefix{__func__, __FILE__, __LINE__} << "CurrentState updated. new state:" << stateStr;
        NetworkCurrentState.Update(newState);
    });

    // For a service that contains a Field, call OfferService () after setting the initial value of the Field via Update
    // ().(com api specification)
    NetworkCurrentState.Update(m_networkHandleState->getCurrentState());
    NetworkRequestedState.Update(m_networkHandleState->getRequestedState());
    OfferService();
}

void CNmSkeletonImp::terminate()
{
    m_networkHandleState->unregisterCurrentStateUpdateCallback();
    NetworkCurrentState.Update(NetworkStateType::kNoCom);
    nm::s_logManager.getLogger()->LogDebug()
        << CLogPrefix{__func__, __FILE__, __LINE__} << "CurrentState set to kNoCom on terminate";
    StopOfferService();
}

void CNmSkeletonImp::updateState() const
{
    static_cast<void>(m_networkHandleState->updateState());
}

} // namespace nm
