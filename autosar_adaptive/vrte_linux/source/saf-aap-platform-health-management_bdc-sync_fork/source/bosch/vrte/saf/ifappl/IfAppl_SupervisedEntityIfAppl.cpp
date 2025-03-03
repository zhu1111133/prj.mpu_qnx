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

#include "bosch/vrte/saf/ifappl/IfAppl_SupervisedEntityIfAppl.hpp"

#include "ara/core/string.h"
#include "bosch/vrte/saf/logging/PhmLogger.hpp"
#include "bosch/vrte/saf/timers/Timers_OsClock.hpp"

namespace bosch
{
namespace vrte
{
namespace saf
{
namespace ifappl
{

SupervisedEntityIfAppl::SupervisedEntityIfAppl(SupervisedEntityHeader* const f_dataExchangeStartLocation_p) :
    SupervisedEntityIf(f_dataExchangeStartLocation_p), isDataExchangeCompatible(false)
{
    checkDataExchangeCompatibility();
}

bool SupervisedEntityIfAppl::reportCheckpoint(const uint32_t f_checkpointId) const
{
    bool isCheckpointReported{false};

    if (isDataExchangeCompatible)
    {
        if (!ringBufferHelper.getOverflowIndication())
        {
            CheckpointBufferElement* checkpointRingBufferElement_p;
            uint16_t writeIndex{ringBufferHelper.getWriteIndex()};

            checkpointRingBufferElement_p = getCheckpointBufferElement(writeIndex);

            checkpointRingBufferElement_p->checkpointId = f_checkpointId;
            checkpointRingBufferElement_p->timestamp = saf::timers::OsClock::getMonotonicSystemClock();

            ringBufferHelper.incrementWriteIndex();

            isCheckpointReported = true;
        }
    }

    return isCheckpointReported;
}

void SupervisedEntityIfAppl::checkDataExchangeCompatibility(void)
{
    VersionInfo& dataExchangeVersionInfo{getDataExchangeVersionInfo()};
    if ((dataExchangeVersionInfo.majorVersion == k_supEntityDataExchangeMajorVersion) &&
        (dataExchangeVersionInfo.minorVersion == k_supEntityDataExchangeMinorVersion) &&
        (dataExchangeVersionInfo.bugfixVersion == k_supEntityDataExchangeBugfixVersion))
    {
        isDataExchangeCompatible = true;
    }
    else
    {
        logging::PhmLogger& logger{logging::PhmLogger::getLogger(logging::PhmLogger::EContext::supervision)};
        logger.LogWarn() << "Supervised Entity: Incompatible data structure used by the application instance: "
                            "to communicate with PHM daemon";

        uint16_t dataExchangeMajorVersion{dataExchangeVersionInfo.majorVersion};
        uint16_t dataExchangeMinorVersion{dataExchangeVersionInfo.minorVersion};
        uint16_t dataExchangeBugfixVersion{dataExchangeVersionInfo.bugfixVersion};

        const ara::core::String daemonDataExchangeVersion =
            "Supervised Entity: Version of the data structures used by PHM daemon: " +
            ara::core::to_string<unsigned>(static_cast<uint32_t>(dataExchangeMajorVersion)) + "." +
            ara::core::to_string<unsigned>(static_cast<uint32_t>(dataExchangeMinorVersion)) + "." +
            ara::core::to_string<unsigned>(static_cast<uint32_t>(dataExchangeBugfixVersion));

        logger.LogDebug() << daemonDataExchangeVersion;

        const ara::core::String supEntityDataExchangeVersion =
            "Supervised Entity: Version of the data structures expected by the application: " +
            ara::core::to_string<unsigned>(k_supEntityDataExchangeMajorVersion) + "." +
            ara::core::to_string<unsigned>(k_supEntityDataExchangeMinorVersion) + "." +
            ara::core::to_string<unsigned>(k_supEntityDataExchangeBugfixVersion);

        logger.LogDebug() << supEntityDataExchangeVersion;
    }
}

}  // namespace ifappl
}  // namespace saf
}  // namespace vrte
}  // namespace bosch
