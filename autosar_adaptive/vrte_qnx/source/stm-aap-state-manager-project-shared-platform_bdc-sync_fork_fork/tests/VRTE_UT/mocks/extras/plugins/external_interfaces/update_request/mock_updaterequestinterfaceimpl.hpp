//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2024 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      tests/VRTE_UT/mocks/extras/plugins/external_interfaces/update_request/mock_updaterequestinterfaceimpl.hpp
/// @brief     Mock of CUpdateRequestSkeletonImpl
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef MOCK_UPDATEREQUESTINTERFACEIMPL_HPP_INCLUDED
#define MOCK_UPDATEREQUESTINTERFACEIMPL_HPP_INCLUDED

#include "bosch/vrte/stm/ecucfg/specificprojectconfig.hpp"
#include "bosch/vrte/stm/mock_base.hpp"
#include "extras/plugins/external_interfaces/update_request/updaterequestinterfaceimpl.hpp"

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace eh
{

class Mock_CUpdateRequestSkeletonImpl
{
public:
    MOCK_METHOD2(acceptEventFromEh, void(const uint64_t, const bosch::vrte::stm::String&));
    MOCK_METHOD1(PrepareUpdate,
                 ara::core::Future<ara::sm::update_request::OutputPrepareUpdate>(
                     const ara::sm::FunctionGroupList f_functionGroupList));
    MOCK_METHOD1(VerifyUpdate,
                 ara::core::Future<ara::sm::update_request::OutputVerifyUpdate>(
                     const ara::sm::FunctionGroupList f_functionGroupList));
    MOCK_METHOD0(RequestUpdateSession, ara::core::Future<ara::sm::update_request::OutputRequestUpdateSession>());
    MOCK_METHOD0(StopUpdateSession, ara::core::Future<ara::sm::update_request::OutputStopUpdateSession>());
    MOCK_METHOD0(ResetMachine, ara::core::Future<ara::sm::update_request::OutputResetMachine>());
    MOCK_METHOD1(PrepareRollback,
                 ara::core::Future<ara::sm::update_request::OutputPrepareRollback>(
                     const ara::sm::FunctionGroupList f_functionGroupList));
    MOCK_METHOD2(handleEvent, void(const uint64_t, const String&));
};

Mock_CUpdateRequestSkeletonImpl* g_Mock_CUpdateRequestSkeletonImplPtr = nullptr;

CREATE_MOCK_INSTANCE(Mock_CUpdateRequestSkeletonImpl, g_Mock_CUpdateRequestSkeletonImplPtr);

CUpdateRequestSkeletonImpl::CUpdateRequestSkeletonImpl(CIEventHandler&                    f_eh,
                                                       ecucfg::CIConfigManager&           f_ecucfg,
                                                       persistency::CIPersistencyHandler& f_persistency)
    : UpdateRequestSkeleton(ara::com::InstanceIdentifier("Any"), ara::com::MethodCallProcessingMode::kEventSingleThread)
    , m_eh(f_eh)
    , m_ecucfg(f_ecucfg)
    , m_events([this](const uint64_t, const String&) {}, CLogger::Context::EH, "IF_UpdateRequest")
    , m_persistency(f_persistency)
    , m_reloadEcuCfgRequired(false)
    , m_stopAliveResponse(false)
    , m_mutex{}
    , m_timeoutThread("UCM-IF_Timeout")
    , m_startupTimeout(std::chrono::seconds(1))
    , m_rejectUpdateFGList{}
{
}

CUpdateRequestSkeletonImpl::~CUpdateRequestSkeletonImpl() {}

void CUpdateRequestSkeletonImpl::acceptEventFromEh(const uint64_t f_event, const bosch::vrte::stm::String& f_data)
{
    g_Mock_CUpdateRequestSkeletonImplPtr->acceptEventFromEh(f_event, f_data);
}

ara::core::Future<ara::sm::update_request::OutputPrepareUpdate>
CUpdateRequestSkeletonImpl::PrepareUpdate(const ara::sm::FunctionGroupList f_functionGroupList)
{
    return g_Mock_CUpdateRequestSkeletonImplPtr->PrepareUpdate(f_functionGroupList);
}
ara::core::Future<ara::sm::update_request::OutputVerifyUpdate>
CUpdateRequestSkeletonImpl::VerifyUpdate(const ara::sm::FunctionGroupList f_functionGroupList)
{
    return g_Mock_CUpdateRequestSkeletonImplPtr->VerifyUpdate(f_functionGroupList);
}
ara::core::Future<ara::sm::update_request::OutputRequestUpdateSession>
CUpdateRequestSkeletonImpl::RequestUpdateSession()
{
    return g_Mock_CUpdateRequestSkeletonImplPtr->RequestUpdateSession();
}
ara::core::Future<ara::sm::update_request::OutputStopUpdateSession> CUpdateRequestSkeletonImpl::StopUpdateSession(void)
{
    return g_Mock_CUpdateRequestSkeletonImplPtr->StopUpdateSession();
}
ara::core::Future<ara::sm::update_request::OutputResetMachine> CUpdateRequestSkeletonImpl::ResetMachine(void)
{
    return g_Mock_CUpdateRequestSkeletonImplPtr->ResetMachine();
}
ara::core::Future<ara::sm::update_request::OutputPrepareRollback>
CUpdateRequestSkeletonImpl::PrepareRollback(const ara::sm::FunctionGroupList f_functionGroupList)
{
    return g_Mock_CUpdateRequestSkeletonImplPtr->PrepareRollback(f_functionGroupList);
}

void CUpdateRequestSkeletonImpl::handleEvent(const uint64_t f_event, const String& f_data)
{
    return g_Mock_CUpdateRequestSkeletonImplPtr->handleEvent(f_event, f_data);
}

}  // namespace eh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // MOCK_UPDATEREQUESTINTERFACEIMPL_HPP_INCLUDED
