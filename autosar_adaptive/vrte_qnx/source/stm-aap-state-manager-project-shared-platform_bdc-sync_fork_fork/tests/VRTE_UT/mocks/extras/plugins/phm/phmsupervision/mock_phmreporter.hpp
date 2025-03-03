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
/// @file      tests/VRTE_UT/mocks/extras/plugins/phm/phmsupervision/mock_phmreporter.hpp
/// @brief     Mock for phmreporter
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef MOCK_PHMREPORTER_HPP_INCLUDED
#define MOCK_PHMREPORTER_HPP_INCLUDED

#include "bosch/vrte/stm/mock_base.hpp"
#include "bosch/vrte/stm/mock_eventloop.hpp"
#include "bosch/vrte/stm/mock_logging.hpp"
#include "extras/plugins/phm/phmsupervision/phmreporter.hpp"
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

class MockCPhmReporter
{
public:
    MOCK_METHOD2(addConfigElements, void(const Vector<uint64_t>&, std::shared_ptr<CISupervisedEntityWrapper>));
    MOCK_METHOD2(acceptEventFromEh, void(const uint64_t, const bosch::vrte::stm::String));
    MOCK_METHOD2(handleEvent, void(const uint64_t, const bosch::vrte::stm::String));
};

MockCPhmReporter* g_CPhmReporterPtr = nullptr;
CREATE_MOCK_INSTANCE(MockCPhmReporter, g_CPhmReporterPtr);

CPhmReporter::CPhmReporter(CIEventHandler& f_eh)
    : m_eh(f_eh)
    , m_events(nullptr, CLogger::Context::EH, "", std::chrono::milliseconds(0U), 0U)
{
}

CPhmReporter::~CPhmReporter() {}

void CPhmReporter::acceptEventFromEh(const uint64_t f_event, const bosch::vrte::stm::String& f_data)
{
    return g_CPhmReporterPtr->acceptEventFromEh(f_event, f_data);
}

void CPhmReporter::handleEvent(const uint64_t f_event, const bosch::vrte::stm::String& f_data)
{
    return g_CPhmReporterPtr->handleEvent(f_event, f_data);
}

void CPhmReporter::addConfigElements(const Vector<uint64_t>&                    f_events,
                                     std::shared_ptr<CISupervisedEntityWrapper> f_supervisedEntity)
{
    return g_CPhmReporterPtr->addConfigElements(f_events, f_supervisedEntity);
}

}  // namespace eh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // MOCK_PHMREPORTER_HPP_INCLUDED
