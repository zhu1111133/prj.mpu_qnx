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

#ifndef MOCKICHECKPOINTSUPERVISION_HPP_INCLUDED
#define MOCKICHECKPOINTSUPERVISION_HPP_INCLUDED

#include "MockLocal.hpp"
#include "bosch/vrte/saf/supervision/ICheckpointSupervision.hpp"
#include "gmock/gmock.h"

namespace bosch
{
namespace vrte
{
namespace saf
{
namespace supervision
{

class MockICheckpointSupervision : public ICheckpointSupervision
{
public:
    MockICheckpointSupervision() : ICheckpointSupervision("")
    {
    }
    virtual ~MockICheckpointSupervision() = default;

    MOCK_METHOD1(attachObserver, bool(Local& f_localSupervision_r));
    MOCK_METHOD(void, updateData,(const bosch::vrte::saf::ifappl::CheckpointObserver& f_checkpoint_r), (noexcept (true)));
    MOCK_METHOD1(evaluate, void(timers::NanoSecondType));
};

ICheckpointSupervision::ICheckpointSupervision(const char* const f_supervisionConfigName_p) :
    ISupervision(f_supervisionConfigName_p)
{
}

}  // namespace supervision
}  // namespace saf
}  // namespace vrte
}  // namespace bosch

#endif
