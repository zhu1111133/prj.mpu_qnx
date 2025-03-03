//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#ifndef MOCKSUPERVISEDENTITYIFAPPL_HPP_INCLUDED
#define MOCKSUPERVISEDENTITYIFAPPL_HPP_INCLUDED

#include "MockSupervisedEntityIf.hpp"
#include "bosch/vrte/saf/ifappl/IfAppl_SupervisedEntityIfAppl.hpp"

namespace bosch
{
namespace vrte
{
namespace saf
{
namespace ifappl
{
SupervisedEntityHeader s_supervisedEntityHeader;

class MockSupervisedEntityIfAppl : public SupervisedEntityIfAppl
{
public:
    MockSupervisedEntityIfAppl() : SupervisedEntityIfAppl(&s_supervisedEntityHeader){};

    MOCK_CONST_METHOD1(reportCheckpoint, bool(const uint32_t f_checkpointId));
};

MockSupervisedEntityIfAppl* s_mockSupervisedEntityIfAppl_p = new MockSupervisedEntityIfAppl();
const char* supEntityInstanceSpecifierPath;

SupervisedEntityIfAppl::SupervisedEntityIfAppl(SupervisedEntityHeader* const f_dataExchangeStartLocation_p) :
    SupervisedEntityIf(f_dataExchangeStartLocation_p), isDataExchangeCompatible(false)
{
}

bool SupervisedEntityIfAppl::reportCheckpoint(const uint32_t f_checkpointId) const
{
    return s_mockSupervisedEntityIfAppl_p->reportCheckpoint(f_checkpointId);
}

}  // namespace ifappl
}  // namespace saf
}  // namespace vrte
}  // namespace bosch

#endif
