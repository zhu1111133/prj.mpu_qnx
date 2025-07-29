//==============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//==============================================================================
#ifndef MOCKPROCESSSTATEREADER_HPP_INCLUDED
#define MOCKPROCESSSTATEREADER_HPP_INCLUDED

#include "MockIProcessStateClient.hpp"
#include "bosch/vrte/saf/ifexm/ProcessStateReader.hpp"
#include "gmock/gmock.h"

namespace bosch
{
namespace vrte
{
namespace saf
{
namespace ifexm
{

class MockProcessStateReader : public ProcessStateReader
{
public:
    MockProcessStateReader() : ProcessStateReader()
    {
    }

    virtual ~MockProcessStateReader() = default;

    MOCK_METHOD((bool), init, (), (noexcept(false)));
    MOCK_METHOD((bool), registerProcessState, (ProcessState & f_processState_r, const int16_t f_processId),
                (noexcept(false)));
    MOCK_METHOD(void, deregisterProcessState, (ProcessState & f_processState_r, const int16_t f_processId), (noexcept));
    MOCK_METHOD((bool), distributeChanges, (const timers::NanoSecondType f_syncTimestamp), ());
};

static MockProcessStateReader* s_mockProcessStateReader_p = new MockProcessStateReader;

ProcessStateReader::ProcessStateReader() :
    logger_r(logging::PhmLogger::getLogger(logging::PhmLogger::EContext::supervision))
{
}

bool ProcessStateReader::init(void) noexcept(false)
{
    return s_mockProcessStateReader_p->init();
}

bool ProcessStateReader::registerProcessState(ProcessState& f_processState_r, const int16_t f_processId) noexcept(false)
{
    return s_mockProcessStateReader_p->registerProcessState(f_processState_r, f_processId);
}

void ProcessStateReader::deregisterProcessState(ProcessState& f_processState_r, const int16_t f_processId) noexcept
{
    s_mockProcessStateReader_p->deregisterProcessState(f_processState_r, f_processId);
}

bool ProcessStateReader::distributeChanges(const timers::NanoSecondType f_syncTimestamp)
{
    return s_mockProcessStateReader_p->distributeChanges(f_syncTimestamp);
}

}  // namespace ifexm
}  // namespace saf
}  // namespace vrte
}  // namespace bosch

#endif
