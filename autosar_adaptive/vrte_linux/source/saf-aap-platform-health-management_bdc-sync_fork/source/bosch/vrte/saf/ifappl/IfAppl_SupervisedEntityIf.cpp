//==============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//==============================================================================

#include "bosch/vrte/saf/ifappl/IfAppl_SupervisedEntityIf.hpp"

namespace bosch
{
namespace vrte
{
namespace saf
{
namespace ifappl
{

SupervisedEntityIf::SupervisedEntityIf(SupervisedEntityHeader* const f_dataExchangeStartLocation_p) :
    dataExchangeHeader_p(f_dataExchangeStartLocation_p),
    ringBufferHelper(dataExchangeHeader_p->checkpointRingBufferInfo)
{
    static_cast<void>(0U);
}

uint32_t SupervisedEntityIf::calculateSizeOfDataExchange(const uint16_t f_checkpointBufferSize)
{
    uint32_t sizeDataExchange{static_cast<uint32_t>(sizeof(SupervisedEntityHeader))};
    sizeDataExchange += static_cast<uint32_t>((sizeof(CheckpointBufferElement) * f_checkpointBufferSize));
    return sizeDataExchange;
}

void SupervisedEntityIf::setCheckpointBufferSize(const uint16_t f_bufferSize)
{
    ringBufferHelper.setSize(f_bufferSize);
}

CheckpointBufferElement* SupervisedEntityIf::getCheckpointBufferElement(const uint16_t f_bufferIndex) const
{
    CheckpointBufferElement* checkpointRingBufferElement_p;
    /* RULECHECKER_comment(0, 4, check_reinterpret_cast, "Typecasting is required to convert\
       struct SupervisedEntityHeader to struct CheckpointBufferElement", true_no_defect) */
    checkpointRingBufferElement_p = reinterpret_cast<CheckpointBufferElement*>(dataExchangeHeader_p + 1);
    checkpointRingBufferElement_p += f_bufferIndex;
    return checkpointRingBufferElement_p;
}

VersionInfo& SupervisedEntityIf::getDataExchangeVersionInfo(void) const
{
    return dataExchangeHeader_p->dataExchangeVersionInfo;
}

}  // namespace ifappl
}  // namespace saf
}  // namespace vrte
}  // namespace bosch
