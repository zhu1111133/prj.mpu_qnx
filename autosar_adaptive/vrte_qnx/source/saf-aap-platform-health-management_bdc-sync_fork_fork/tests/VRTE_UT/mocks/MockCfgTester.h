//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#ifndef _MockCfgTester_H_
#define _MockCfgTester_H_

#include "bosch/vrte/saf/cfg/rb_CfgTester.hpp"
#include "gmock/gmock.h"

namespace bosch
{
namespace vrte
{
namespace saf
{
namespace cfg
{

#ifdef USE_DLT
class MockCfgTester : public CfgTester
{
public:
    MOCK_METHOD1(displayPhmSupervisionCfg, void(CPhmConfig* phmConfigObj));
};

CfgTester::CfgTester()
{
}

MockCfgTester* s_mockCfgTester_p = new MockCfgTester();

void CfgTester::displayPhmSupervisionCfg(CPhmConfig* phmConfigObj)
{
    s_mockCfgTester_p->displayPhmSupervisionCfg(phmConfigObj);
}
#endif

}  // namespace cfg
}  // namespace saf
}  // namespace vrte
}  // namespace bosch

#endif
