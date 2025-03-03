//===================================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------------
/// @copyright (c) 2020-2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//===================================================================================

#ifndef MOCKCHECKPOINT_HPP_INCLUDED
#define MOCKCHECKPOINT_HPP_INCLUDED

#include "bosch/vrte/saf/ifappl/IfAppl_CheckpointObserver.hpp"
#include "gmock/gmock.h"

namespace bosch
{
namespace vrte
{
namespace saf
{
namespace ifappl
{

class MockCheckpointObserver : public CheckpointObserver
{
public:
    MockCheckpointObserver(const char* const f_checkpointCfgName_p, const uint32_t f_checkpointId,
                           const ifexm::ProcessState* f_processState_p) :
        CheckpointObserver(f_checkpointCfgName_p, f_checkpointId, f_processState_p)
    {
    }
    virtual ~MockCheckpointObserver() = default;

    MOCK_METHOD(uint32_t, getId, (), (const, noexcept(true)));
    MOCK_METHOD(uint64_t, getTimestamp, (), (const, noexcept(true)));
    MOCK_METHOD(void, pushData, (const uint64_t f_timestamp), (const, noexcept(true)));
    MOCK_METHOD(void, setDataLossEvent, (bool), (const, noexcept(true)));
    MOCK_METHOD(bool, getDataLossEvent, (), (const, noexcept(true)));
    MOCK_METHOD(const char*, getConfigName, (), (const, noexcept(true)));
    MOCK_METHOD(const ifexm::ProcessState*, getProcess, (), (const, noexcept(true)));
};

uint16_t s_mockCheckpointObserverArrayIndex{0U};
MockCheckpointObserver* s_mockCheckpointObserverArray_p{
    new MockCheckpointObserver[6]{{"mockCheckpointObserver0", 0U, nullptr},
                                  {"mockCheckpointObserver1", 1U, nullptr},
                                  {"mockCheckpointObserver2", 2U, nullptr},
                                  {"mockCheckpointObserver3", 3U, nullptr},
                                  {"mockCheckpointObserver4_OnlyOneSupervision", 4U, nullptr},
                                  {"mockCheckpointObserver5_Artificial", 5U, nullptr}}};
MockCheckpointObserver* s_mockCheckpointObserver_p{&s_mockCheckpointObserverArray_p[0]};

#ifndef MOCKCHECKPOINT_REDIRECT_GUARD
#    define MOCKCHECKPOINT_REDIRECT_GUARD
CheckpointObserver::CheckpointObserver(const char* const f_checkpointCfgName_p, const uint32_t f_checkpointId,
                                       const ifexm::ProcessState* f_processState_p) :
    Observable<CheckpointObserver>(),
    k_configName(f_checkpointCfgName_p),
    k_checkpointId(f_checkpointId),
    processState(f_processState_p),
    isDataLossEvent(false),
    timestamp(0U)
{
}

uint32_t CheckpointObserver::getId(void) const noexcept(true)
{
    return s_mockCheckpointObserverArray_p[s_mockCheckpointObserverArrayIndex].getId();
}

uint64_t CheckpointObserver::getTimestamp(void) const noexcept(true)
{
    return s_mockCheckpointObserverArray_p[s_mockCheckpointObserverArrayIndex].getTimestamp();
}

void CheckpointObserver::pushData(const uint64_t f_timestamp) noexcept(true)
{
    s_mockCheckpointObserverArray_p[s_mockCheckpointObserverArrayIndex].pushData(f_timestamp);
}

void CheckpointObserver::setDataLossEvent(const bool f_isDataLossEvent) noexcept(true)
{
    s_mockCheckpointObserverArray_p[s_mockCheckpointObserverArrayIndex].setDataLossEvent(f_isDataLossEvent);
}

bool CheckpointObserver::getDataLossEvent(void) const noexcept(true)
{
    return s_mockCheckpointObserverArray_p[s_mockCheckpointObserverArrayIndex].getDataLossEvent();
}

const char* CheckpointObserver::getConfigName(void) const noexcept(true)
{
    return s_mockCheckpointObserverArray_p[s_mockCheckpointObserverArrayIndex].getConfigName();
}

const ifexm::ProcessState* CheckpointObserver::getProcess(void) const noexcept(true)
{
    return s_mockCheckpointObserverArray_p[s_mockCheckpointObserverArrayIndex].getProcess();
}

#endif

}  // namespace ifappl
}  // namespace saf
}  // namespace vrte
}  // namespace bosch

#endif
