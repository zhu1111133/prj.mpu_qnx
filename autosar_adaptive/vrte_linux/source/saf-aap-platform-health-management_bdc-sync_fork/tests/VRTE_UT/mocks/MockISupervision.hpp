//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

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

ISupervision::ISupervision(const char* const f_supervisionConfigName_p) : k_cfgName(f_supervisionConfigName_p)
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
    MOCK_METHOD(void, evaluate, (const timers::NanoSecondType f_syncTimestam));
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
