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
#include <ara/com/com_error_domain.h>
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

ENmResultInit CNmSkeletonImp::initialize()
{
    m_resultInit = ENmResultInit::ok;

    auto result = NetworkCurrentState.RegisterGetHandler(
        [this]() -> ara::core::Future<NetworkStateType> { return this->getCurrentStateHandler(); });
    if (!result.HasValue())
    {
        nm::s_logManager.getLogger()->LogFatal()
            << CLogPrefix{__func__, __FILE__, __LINE__} << "NetworkCurrentState.RegisterGetHandler failed.";
        m_resultInit = ENmResultInit::errorRegisterHandler;
        return m_resultInit;
    }
    result = NetworkRequestedState.RegisterSetHandler(
        [this](const NetworkStateType newState) -> ara::core::Future<NetworkStateType> {
            return this->setRequestedStateHandler(newState);
        });
    if (!result.HasValue())
    {
        nm::s_logManager.getLogger()->LogFatal()
            << CLogPrefix{__func__, __FILE__, __LINE__} << "NetworkRequestedState.RegisterSetHandler failed.";
        m_resultInit = ENmResultInit::errorRegisterHandler;
        return m_resultInit;
    }
    result = NetworkRequestedState.RegisterGetHandler(
        [this]() -> ara::core::Future<NetworkStateType> { return this->getRequestedStateHandler(); });
    if (!result.HasValue())
    {
        nm::s_logManager.getLogger()->LogFatal()
            << CLogPrefix{__func__, __FILE__, __LINE__} << "NetworkRequestedState.RegisterGetHandler failed.";
        m_resultInit = ENmResultInit::errorRegisterHandler;
        return m_resultInit;
    }

    m_networkHandleState->registerCurrentStateUpdateCallback([this](NetworkStateType newState) -> void {
        /* RULECHECKER_comment(1, 1, check_conditional_as_sub_expression, "since this is not sub expression", false) */
        ara::core::String stateStr = (newState == NetworkStateType::kFullCom) ? "kFullCom" : "kNoCom";
        nm::s_logManager.getLogger()->LogDebug()
            << CLogPrefix{__func__, __FILE__, __LINE__} << "CurrentState updated. new state:" << stateStr;
        auto ret = NetworkCurrentState.Update(newState);
        if (!ret.HasValue())
        {
            nm::s_logManager.getLogger()->LogFatal()
                << CLogPrefix{__func__, __FILE__, __LINE__} << "NetworkCurrentState.Update failed.";
        }
    });

    // For a service that contains a Field, call OfferService () after setting the initial value of the Field via Update
    // ().(com api specification)
    result = NetworkCurrentState.Update(m_networkHandleState->getCurrentState());
    if ((!result.HasValue()) && (result.Error() != ara::com::ComErrc::kServiceNotOffered))
    {
        nm::s_logManager.getLogger()->LogFatal()
            << CLogPrefix{__func__, __FILE__, __LINE__} << "NetworkCurrentState.Update failed."
            << "Error is " << result.Error();
        m_resultInit = ENmResultInit::errorCurrentStateUpdate;
        return m_resultInit;
    }
    result = NetworkRequestedState.Update(m_networkHandleState->getRequestedState());
    if ((!result.HasValue()) && (result.Error() != ara::com::ComErrc::kServiceNotOffered))
    {
        nm::s_logManager.getLogger()->LogFatal()
            << CLogPrefix{__func__, __FILE__, __LINE__} << "NetworkRequestedState.Update failed."
            << "Error is " << result.Error();
        m_resultInit = ENmResultInit::errorRequestedStateUpdate;
        return m_resultInit;
    }
    result = OfferService();
    if (!result.HasValue())
    {
        nm::s_logManager.getLogger()->LogFatal() << CLogPrefix{__func__, __FILE__, __LINE__} << "OfferService failed.";
        m_resultInit = ENmResultInit::errorOfferService;
        return m_resultInit;
    }
    return m_resultInit;
}

void CNmSkeletonImp::terminate()
{
    if ((ENmResultInit::none != m_resultInit) && (ENmResultInit::errorRegisterHandler != m_resultInit))
    {
        m_networkHandleState->unregisterCurrentStateUpdateCallback();

        nm::s_logManager.getLogger()->LogDebug()
            << CLogPrefix{__func__, __FILE__, __LINE__} << "CurrentState set to kNoCom on terminate";
        auto result = NetworkCurrentState.Update(NetworkStateType::kNoCom);
        if (!result.HasValue())
        {
            nm::s_logManager.getLogger()->LogFatal()
                << CLogPrefix{__func__, __FILE__, __LINE__} << "NetworkCurrentState.Update failed.";
        }

        if ((ENmResultInit::ok == m_resultInit) || (ENmResultInit::errorOfferService == m_resultInit))
        {
            StopOfferService();
        }
    }
}

void CNmSkeletonImp::updateState() const
{
    static_cast<void>(m_networkHandleState->updateState());
}

} // namespace nm
