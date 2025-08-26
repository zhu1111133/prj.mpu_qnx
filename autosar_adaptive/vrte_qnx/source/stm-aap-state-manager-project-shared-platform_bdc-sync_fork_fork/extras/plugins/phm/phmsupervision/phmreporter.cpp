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
/// @file      extras/plugins/phm/phmsupervision/phmreporter.cpp
/// @brief     Implementation of CPhmReporter class
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================
#define STM_LOG_CONTEXT EH
#include "bosch/vrte/stm/logging.hpp"

#include "phmreporter.hpp"

#include "bosch/vrte/stm/eh/ieventhandler.hpp"

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace eh
{

CPhmReporter::CPhmReporter(CIEventHandler& f_eh)
    : CIExternalInterface()
    , m_eh(f_eh)
    , m_events(std::bind(&CPhmReporter::handleEvent, this, std::placeholders::_1, std::placeholders::_2),
               CLogger::Context::EH,
               "PHM_Reporter")
    , m_mapEventToSupervisedEntity{}
{
    static_cast<void>(LOG_DEBUG());

    // Register the module with event handler
    EStdReturnType retCode{EStdReturnType::NOT_OK};
    retCode = m_eh.intRegisterAtEventHandler(*this, "PLUGIN_PHM_REPORTER", false);
    if (EStdReturnType::OK == retCode)
    {
        LOG_DEBUG() << " CPhmReporter registered with EH";
    }
    else
    {
        LOG_WARN() << " Failed to register CPhmReporter with EH";
    }
    m_events.start();
}

CPhmReporter::~CPhmReporter()
{
    // deregister at EH
    static_cast<void>(
        m_eh.intRemoveClientAtEventHandler(*this, "PLUGIN_PHM_REPORTER",
                                           false));  // since we're already dead, can't do much if deregistration fails
}

void CPhmReporter::acceptEventFromEh(const uint64_t f_event, const String& f_data)
{
    m_events.push(f_event, f_data);
}

void CPhmReporter::addConfigElements(const Vector<uint64_t>&                    f_events,
                                     std::shared_ptr<CISupervisedEntityWrapper> f_supervisedEntity)
{
    for (const auto& event : f_events)
    {
        static_cast<void>(m_mapEventToSupervisedEntity.insert({event, f_supervisedEntity}));
    }
}

void CPhmReporter::handleEvent(const uint64_t f_event, const String& f_data)
{
    static_cast<void>(f_data);
    auto iter{m_mapEventToSupervisedEntity.find(f_event)};

    if (m_mapEventToSupervisedEntity.end() != iter)
    {
        LOG_INFO() << "Reporting Checkpoint for event " << m_eh.getEventInfo(f_event, f_data);
        iter->second->reportCheckpoint(f_event);
    }
    else
    {
        // ignore
    }
}
}  // namespace eh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
