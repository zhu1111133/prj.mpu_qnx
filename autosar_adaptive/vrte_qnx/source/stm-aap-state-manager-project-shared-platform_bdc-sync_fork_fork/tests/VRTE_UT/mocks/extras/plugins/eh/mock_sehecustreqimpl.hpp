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
/// @file      tests/VRTE_UT/mocks/extras/plugins/eh/mock_sehecustreqimpl.hpp
/// @brief     Mock for sehecustreqimpl
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef MOCK_SEHECUSTREQIMPL_HPP_INCLUDED
#define MOCK_SEHECUSTREQIMPL_HPP_INCLUDED

#include "bosch/vrte/stm/mock_base.hpp"
#include "bosch/vrte/stm/mock_eventloop.hpp"
#include "bosch/vrte/stm/mock_logging.hpp"
#include "extras/plugins/eh/seh_ecuresetrequest/sehecurstreqimpl.hpp"
#include "bosch/vrte/stm/mock_event.hpp"
#include "bosch/vrte/stm/mock_stringutils.hpp"

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace eh
{

class MockCSehEcuRstReqImpl
{
public:
    MOCK_METHOD0(updateFgList, void());
    MOCK_METHOD2(acceptEventFromEh, void(const uint64_t, const bosch::vrte::stm::String));
    MOCK_METHOD2(handleEvent, void(const uint64_t, const bosch::vrte::stm::String));
};

MockCSehEcuRstReqImpl* g_MockCSehEcuRstReqImpl = nullptr;

CSehEcuRstReqImpl::CSehEcuRstReqImpl(CIEventHandler& f_eh, const ecucfg::CIConfigManager& f_ecucfg)
    : m_eh(f_eh)
    , m_events(nullptr, CLogger::Context::EH, "", std::chrono::milliseconds(0U), 0U)
    , m_ecucfg(f_ecucfg)

{
}

CSehEcuRstReqImpl::~CSehEcuRstReqImpl() {}

void CSehEcuRstReqImpl::acceptEventFromEh(const uint64_t f_event, const bosch::vrte::stm::String& f_data)
{
    return g_MockCSehEcuRstReqImpl->acceptEventFromEh(f_event, f_data);
}

void CSehEcuRstReqImpl::handleEvent(const uint64_t f_event, const bosch::vrte::stm::String& f_data)
{
    return g_MockCSehEcuRstReqImpl->handleEvent(f_event, f_data);
}

void CSehEcuRstReqImpl::updateFgList()
{
    return g_MockCSehEcuRstReqImpl->updateFgList();
}

CREATE_MOCK_INSTANCE(MockCSehEcuRstReqImpl, g_MockCSehEcuRstReqImpl);

}  // namespace eh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // MOCK_SEHECUSTREQIMPL_HPP_INCLUDED
