//=================================================================================
// C O P Y R I G H T
//---------------------------------------------------------------------------------
// Copyright (c) 2020-2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=================================================================================

#ifndef MOCKISUPERVISION_HPP_INCLUDED
#define MOCKISUPERVISION_HPP_INCLUDED

#include "bosch/vrte/saf/supervision/ISupervision.hpp"
#include "gmock/gmock.h"

namespace bosch
{
namespace vrte
{
namespace saf
{
namespace supervision
{

// Mocks may be passing a nullptr here
ISupervision::ISupervision(const char* const f_supervisionConfigName_p) :
    k_cfgName((f_supervisionConfigName_p) ? f_supervisionConfigName_p : "")

{
}

class MockISupervision : public ISupervision
{
public:
    MockISupervision() : ISupervision("")
    {
    }
    virtual ~MockISupervision() = default;

    MOCK_METHOD(const char*, getConfigName, (), (const));
    MOCK_METHOD(void, evaluate, (const timers::NanoSecondType f_syncTimestamp));
};

MockISupervision* s_mockISupervision_p = new MockISupervision;

const char* ISupervision::getConfigName(void) const
{
    return s_mockISupervision_p->getConfigName();
}

}  // namespace supervision
}  // namespace saf
}  // namespace vrte
}  // namespace bosch

#endif
