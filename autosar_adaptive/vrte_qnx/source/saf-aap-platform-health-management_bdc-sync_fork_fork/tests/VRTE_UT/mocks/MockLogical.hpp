//=================================================================================
// C O P Y R I G H T
//---------------------------------------------------------------------------------
// Copyright (c) 2022-2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=================================================================================

#ifndef MOCKLOGICAL_HPP_INCLUDED
#define MOCKLOGICAL_HPP_INCLUDED

#include "MockCheckpointObserver.hpp"
#include "MockProcessStateTracker.hpp"
#include "bosch/vrte/saf/ifappl/IfAppl_CheckpointObserver.hpp"
#include "bosch/vrte/saf/supervision/Logical.hpp"
#include "gmock/gmock.h"

namespace bosch
{
namespace vrte
{
namespace saf
{
namespace supervision
{

// Mock of class Logical

ara::core::Vector<int16_t> s_mockLocalRefStateIds;
ara::core::Vector<ifexm::ProcessState*> s_mockLogicalProcesses;

std::unique_ptr<supervision::LogicalSupervisionCfg> getLogicalCfg()
{
    std::unique_ptr<supervision::LogicalSupervisionCfg> mockLogicalSupervisionCfg{
        std::make_unique<supervision::LogicalSupervisionCfg>(s_mockLocalRefStateIds, s_mockLogicalProcesses)};
    mockLogicalSupervisionCfg->cfgName_p = "Logical";
    return mockLogicalSupervisionCfg;
}

class MockLogical : public Logical
{
public:
    MockLogical() : Logical(*getLogicalCfg())
    {
    }

    virtual ~MockLogical() = default;

    MOCK_METHOD(void, addGraph,
                (ara::core::Vector<GraphElement*> & f_graphEntries_r,
                 ara::core::Vector<GraphElement>& f_graphElements_r),
                ());
    MOCK_METHOD(void, updateData, (const ifexm::ProcessState& f_observable_r), (noexcept(true)));
    MOCK_METHOD(void, updateData, (const bosch::vrte::saf::ifappl::CheckpointObserver& f_observable_r),
                (noexcept(true)));
    MOCK_METHOD(void, evaluate, (const timers::NanoSecondType f_syncTimestamp), ());
    MOCK_METHOD(Logical::EStatus, getStatus, (), (const, noexcept(true)));
    MOCK_METHOD(timers::NanoSecondType, getTimestamp, (), (const, noexcept(true)));
};

MockLogical* s_mockLogical_p = new MockLogical();

// TODO: Check why initialization of ICheckpointSupervision(f_logicalCfg_r.cfgName_p) leads to a segfault
//       when added here
Logical::Logical(const LogicalSupervisionCfg& f_logicalCfg_r) :
    ICheckpointSupervision(f_logicalCfg_r),
    logger_r(logging::PhmLogger::getLogger(logging::PhmLogger::EContext::supervision)),
    timeSortingUpdateEventBuffer(common::TimeSortingBuffer<TimeSortedUpdateEvent>(f_logicalCfg_r.checkpointBufferSize)),
    processTracker(f_logicalCfg_r.refFuntionGroupStates_r, f_logicalCfg_r.refProcesses_r)
{
}

void Logical::addGraph(ara::core::Vector<GraphElement*>& f_graphEntries_r,
                       ara::core::Vector<GraphElement>& f_graphElements_r)
{
    s_mockLogical_p->addGraph(f_graphEntries_r, f_graphElements_r);
}

void Logical::updateData(const ifexm::ProcessState& f_observable_r) noexcept(true)
{
    s_mockLogical_p->updateData(f_observable_r);
}

void Logical::updateData(const bosch::vrte::saf::ifappl::CheckpointObserver& f_observable_r) noexcept(true)
{
    s_mockLogical_p->updateData(f_observable_r);
}

void Logical::evaluate(const timers::NanoSecondType f_syncTimestamp)
{
    s_mockLogical_p->evaluate(f_syncTimestamp);
}

Logical::EStatus Logical::getStatus(void) const noexcept(true)
{
    return s_mockLogical_p->getStatus();
}

timers::NanoSecondType Logical::getTimestamp(void) const noexcept(true)
{
    return s_mockLogical_p->getTimestamp();
}

// Mock of class Logical::GraphElement

ifappl::CheckpointObserver mockGraphElementCheckpoint("mockGraphElementCheckpoint", 0U, nullptr);

class MockGraphElement : public Logical::GraphElement
{
public:
    MockGraphElement(void) : Logical::GraphElement(mockGraphElementCheckpoint, false)
    {
    }

    virtual ~MockGraphElement() = default;

    MOCK_METHOD(void, addValidNextGraphElement, (GraphElement & f_element_r), ());
    MOCK_METHOD((ifappl::CheckpointObserver*), getTrackedCheckpoint, (), (const noexcept));
    MOCK_METHOD(bool, isFinal, (), (const noexcept));
    MOCK_METHOD(EResult, getNextElement,
                (GraphElement * &f_returnElement_pr, const ifappl::CheckpointObserver& f_checkpoint_r),
                (const noexcept));
};

MockGraphElement* s_mockGraphElement_p = new MockGraphElement();

Logical::GraphElement::GraphElement(ifappl::CheckpointObserver& f_checkpoint_r, const bool f_isFinal) noexcept :
    trackedCheckpoint_r(f_checkpoint_r)
{
    // Just to avoid compiler and SCA warnings

    (void)f_checkpoint_r;
    (void)f_isFinal;
}

void Logical::GraphElement::addValidNextGraphElement(GraphElement& f_element_r)
{
    s_mockGraphElement_p->addValidNextGraphElement(f_element_r);
}

ifappl::CheckpointObserver* Logical::GraphElement::getTrackedCheckpoint(void) const noexcept
{
    return s_mockGraphElement_p->getTrackedCheckpoint();
}

bool Logical::GraphElement::isFinal(void) const noexcept
{
    return s_mockGraphElement_p->isFinal();
}

Logical::GraphElement::EResult Logical::GraphElement::getNextElement(
    GraphElement*& f_returnElement_pr, const ifappl::CheckpointObserver& f_checkpoint_r) const noexcept
{
    return s_mockGraphElement_p->getNextElement(f_returnElement_pr, f_checkpoint_r);
}

}  // namespace supervision
}  // namespace saf
}  // namespace vrte
}  // namespace bosch

#endif
