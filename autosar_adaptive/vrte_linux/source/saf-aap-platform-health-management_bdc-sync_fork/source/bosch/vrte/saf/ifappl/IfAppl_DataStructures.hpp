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
#ifndef IFAPPL_DATASTRUCTURES_HPP_INCLUDED
#define IFAPPL_DATASTRUCTURES_HPP_INCLUDED

#include <cstdint>

#include "ara/phm/supervised_entity.h"
#include "bosch/vrte/saf/timers/Timers_OsClock.hpp"

namespace bosch
{
namespace vrte
{
namespace saf
{
namespace ifappl
{

/// Maximum number of CheckpointRingBuffer
/// entries which shall be supported
/// for now.
/// @todo Implement logic to determine the number of checkpoint entries
/// that a supervised entity instance can report between two cycles
/// of PHM daemon.
constexpr uint16_t k_maxCheckpointBufferElements{500U};

/// Version information of the Data structure used for communication
/// between Supervised entity interface and PHM daemon
constexpr uint16_t k_supEntityDataExchangeMajorVersion{1U};
constexpr uint16_t k_supEntityDataExchangeMinorVersion{0U};
constexpr uint16_t k_supEntityDataExchangeBugfixVersion{0U};

/// Version information of the data exchange between Supervised entity
/// interface with PHM daemon.
/// @todo Major, minor and bugfix versions are not required to be
/// maintained separately, as any change in any of these version attributes
/// will require updating both PHM library and daemon. Therefore, later, we
/// shall just maintain just one 'magic number' of 4 bytes (distinct between
/// Supervised entity interface), instead of the
/// below structure which can then be used for data exchange compatibility checks.
/* RULECHECKER_comment(0, 8, check_incomplete_data_member_construction, "Structure is not provided\
   the member initializer", false) */
struct VersionInfo
{
    uint16_t majorVersion;   ///< Major Version
    uint16_t minorVersion;   ///< Minor Version
    uint16_t bugfixVersion;  ///< Bugfix Version
};

/// RingBufferInfo structure stores the information about read, write
/// operations on the Shared memory (for data exchange between PHM library and daemon)
/* RULECHECKER_comment(0, 13, check_incomplete_data_member_construction, "Structure is not provided\
   the member initializer", false) */
struct RingBufferInfo final
{
    uint16_t size;        ///< Ring buffer size
    uint16_t writeIndex;  ///< Ring buffer index for writing
    bool overflow;        ///< Flag to indicate overflow
};

/// Fixed data exchange buffer: Fixed set of information
/// which is stored as a header in the shared memory
/// @remark Alignment is set to 8 to ease simulation of resulting shared memory structure
///         SupervisedEntity shared memory
///         {
///             SupervisedEntityHeader
///             CheckpointBufferElement[...]
///         }
///         Without alignment structure cannot be simulated this way.
/* RULECHECKER_comment(0, 12, check_incomplete_data_member_construction, "Structure is not provided\
   the member initializer", false) */
struct alignas(8) SupervisedEntityHeader final
{
    VersionInfo dataExchangeVersionInfo;      ///< Shared memory layout version for interface Supervised Entity
    RingBufferInfo checkpointRingBufferInfo;  ///< Checkpoint ring buffer information
    uint32_t globalSupervisionStatus;         ///< Global supervision status
    /* RULECHECKER_comment(0, 4, check_c_style_array, "instanceSpecifierPath is implemented\
       as char array to reduce heap usage", true_low) */
    char instanceSpecifierPath[500];  ///<  Instance specifier of the connected SE instance
};

/// Variable data exchange buffer: For every report of checkpoint,
/// one new instance of the below structure is created and stored
/// in the shared memory
/* RULECHECKER_comment(0, 7, check_incomplete_data_member_construction, "Structure is not provided\
   the member initializer", false) */
struct CheckpointBufferElement final
{
    bosch::vrte::saf::timers::NanoSecondType timestamp;  ///< Timestamp
    uint32_t checkpointId;                               ///< Checkpoint ID
};

}  // namespace ifappl
}  // namespace saf
}  // namespace vrte
}  // namespace bosch

#endif
