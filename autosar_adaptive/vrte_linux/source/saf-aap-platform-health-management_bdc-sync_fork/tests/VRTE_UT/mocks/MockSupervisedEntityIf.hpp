//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#ifndef MOCKSUPERVISEDENTITYIF_HPP_INCLUDED
#define MOCKSUPERVISEDENTITYIF_HPP_INCLUDED

#include "bosch/vrte/saf/ifappl/IfAppl_SupervisedEntityIf.hpp"

namespace bosch
{
namespace vrte
{
namespace saf
{
namespace ifappl
{

/// @todo Use GMOCK instead of stubs for the following mocks and use EXPECT_CALL(...)
/// where we would expect certain calls to the mocked functions

SupervisedEntityHeader* testSupEntityDataExchange_p = nullptr;

SupervisedEntityIf::SupervisedEntityIf(SupervisedEntityHeader* const f_dataExchangeStartLocation_p) :
    dataExchangeHeader_p(f_dataExchangeStartLocation_p),
    ringBufferHelper(dataExchangeHeader_p->checkpointRingBufferInfo)
{
    testSupEntityDataExchange_p = dataExchangeHeader_p;
}

static uint32_t dummySizeOfSupEntityDataExchange;

uint32_t SupervisedEntityIf::calculateSizeOfDataExchange(const uint16_t f_checkpointBufferSize)
{
    (void)f_checkpointBufferSize;
    return dummySizeOfSupEntityDataExchange;
}

CheckpointBufferElement dummyCheckpointBufferElement;

CheckpointBufferElement* SupervisedEntityIf::getCheckpointBufferElement(const uint16_t f_bufferIndex) const
{
    CheckpointBufferElement* checkpointRingBufferElement_p = &dummyCheckpointBufferElement;
    (void)f_bufferIndex;
    return checkpointRingBufferElement_p;
}

uint16_t checkpointBufferSize;

void SupervisedEntityIf::setCheckpointBufferSize(const uint16_t f_bufferSize)
{
    checkpointBufferSize = f_bufferSize;
}

}  // namespace ifappl
}  // namespace saf
}  // namespace vrte
}  // namespace bosch

#endif
