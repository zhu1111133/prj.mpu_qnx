//==============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//==============================================================================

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
    MockCheckpointObserver(const char* const f_checkpointCfgName_p, const uint32_t f_checkpointId) :
        CheckpointObserver(f_checkpointCfgName_p, f_checkpointId)
    {
    }
    virtual ~MockCheckpointObserver() = default;

    MOCK_CONST_METHOD0(getId, uint32_t(void));
    MOCK_METHOD(uint64_t, getTimestamp, (), (const, noexcept));
    MOCK_METHOD1(pushData, void(const uint64_t f_timestamp));
    MOCK_METHOD1(setDataLossEvent, void(bool f_isDataLossEvent));
    MOCK_CONST_METHOD0(getDataLossEvent, bool(void));
    MOCK_CONST_METHOD0(getConfigName, const char*(void));
};

uint16_t s_mockCheckpointObserverArrayIndex{0U};
MockCheckpointObserver* s_mockCheckpointObserverArray_p{
    new MockCheckpointObserver[6]{{"mockCheckpointObserver0", 0U},
                                  {"mockCheckpointObserver1", 1U},
                                  {"mockCheckpointObserver2", 2U},
                                  {"mockCheckpointObserver3", 3U},
                                  {"mockCheckpointObserver4_OnlyOneSupervision", 4U},
                                  {"mockCheckpointObserver5_Artificial", 5U}}};
MockCheckpointObserver* s_mockCheckpointObserver_p{&s_mockCheckpointObserverArray_p[0]};

#ifndef MOCKCHECKPOINT_REDIRECT_GUARD
#    define MOCKCHECKPOINT_REDIRECT_GUARD
CheckpointObserver::CheckpointObserver(const char* const f_checkpointCfgName_p, const uint32_t f_checkpointId) :
    Observable<CheckpointObserver>(),
    k_configName(f_checkpointCfgName_p),
    k_checkpointId(f_checkpointId),
    isDataLossEvent(false),
    timestamp(0U)
{
}

uint32_t CheckpointObserver::getId(void) const
{
    return s_mockCheckpointObserverArray_p[s_mockCheckpointObserverArrayIndex].getId();
}

uint64_t CheckpointObserver::getTimestamp(void) const noexcept
{
    return s_mockCheckpointObserverArray_p[s_mockCheckpointObserverArrayIndex].getTimestamp();
}

void CheckpointObserver::pushData(const uint64_t f_timestamp)
{
    s_mockCheckpointObserverArray_p[s_mockCheckpointObserverArrayIndex].pushData(f_timestamp);
}

void CheckpointObserver::setDataLossEvent(const bool f_isDataLossEvent)
{
    s_mockCheckpointObserverArray_p[s_mockCheckpointObserverArrayIndex].setDataLossEvent(f_isDataLossEvent);
}

bool CheckpointObserver::getDataLossEvent(void) const
{
    return s_mockCheckpointObserverArray_p[s_mockCheckpointObserverArrayIndex].getDataLossEvent();
}

const char* CheckpointObserver::getConfigName(void) const
{
    return s_mockCheckpointObserverArray_p[s_mockCheckpointObserverArrayIndex].getConfigName();
}
#endif

}  // namespace ifappl
}  // namespace saf
}  // namespace vrte
}  // namespace bosch

#endif
