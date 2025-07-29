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
#ifndef IFAPPL_SUPERVISEDENTITYIF_HPP_INCLUDED
#define IFAPPL_SUPERVISEDENTITYIF_HPP_INCLUDED

#include <cstdint>

#include "bosch/vrte/saf/ifappl/IfAppl_DataStructures.hpp"
#include "bosch/vrte/saf/ifappl/IfAppl_RingBufferHelper.hpp"

namespace bosch
{
namespace vrte
{
namespace saf
{
namespace ifappl
{

/// @brief Supervised Entity Interface
/// @details The SupervisedEntityIf class provides methods, which are common for PHM Daemon and Application side.
class SupervisedEntityIf
{
public:
    /// @brief No Default Constructor.
    SupervisedEntityIf() = delete;

    /// @brief No Copy Constructor
    SupervisedEntityIf(const SupervisedEntityIf&) = delete;
    /// @brief No Copy Assignment
    SupervisedEntityIf& operator=(const SupervisedEntityIf&) = delete;
    /// @brief No Move Assignment
    SupervisedEntityIf& operator=(SupervisedEntityIf&&) = delete;

    /// @brief Constructor
    /// @param [in] f_dataExchangeStartLocation_p   Pointer to data exchange of layout:
    ///                                             - SupervisedEntityHeader
    ///                                             - CheckpointRingBuffer[ringBufferSize] (dynamic size)
    /// @warning Please ensure that the pointer argument passed to the constructor is always a valid
    /// pointer, as the constructor doesn't check for null pointer access!
    explicit SupervisedEntityIf(SupervisedEntityHeader* const f_dataExchangeStartLocation_p);

    /// @brief Default destructor
    /* RULECHECKER_comment(0, 3, check_min_instructions, "Default destructor is not provided\
       a function body", true_no_defect) */
    virtual ~SupervisedEntityIf() = default;

    /// @brief Calculate total size of Data exchange
    /// @param [in]  f_checkpointBufferSize  Checkpoint ring buffer size
    /// @return uint32_t        Size required to hold the following data exchange layout is calculated:
    ///                         - SupervisedEntityHeader
    ///                         - CheckpointRingBuffer[f_checkpointRingBufferSize] (dynamic size)
    static uint32_t calculateSizeOfDataExchange(const uint16_t f_checkpointBufferSize);

    /// @brief Write ring buffer size
    /// @details Write given ring buffer size in data exchange
    /// @param [in] f_bufferSize    Checkpoint ring buffer size
    virtual void setCheckpointBufferSize(const uint16_t f_bufferSize);

protected:
    /* RULECHECKER_comment(0, 5, check_incomplete_data_member_construction, "Default constructor is not provided\
       the member initializer", false) */
    /// @brief Default Move Constructor
    SupervisedEntityIf(SupervisedEntityIf&&) = default;
    /// @brief Get pointer to checkpoint ring buffer element
    /// @param [in]  f_bufferIndex        A valid index between 0 and
    /// dataExchangeHeader_p->checkpointRingBufferInfo.size Warning! It is expected that only valid indexes are past a
    /// invalid index will lead to undefined behavior!
    /// @return CheckpointBufferElement*  Pointer to given checkpoint ring buffer element
    CheckpointBufferElement* getCheckpointBufferElement(const uint16_t f_bufferIndex) const;

    /// @brief Get data exchange version information
    /// @details Get the version information of the supervised entity data structures used for
    /// data exchange between supervised entity interface and PHM daemon
    /// @return VersionInfo&  Reference of the version information set
    ///                       in VersionInfo structure
    VersionInfo& getDataExchangeVersionInfo(void) const;

    /* RULECHECKER_comment(0, 4, check_non_private_non_pod_field, "Supervision data is\
       set to protected scope", true_no_defect) */
    /// Pointer to the structure which contains default data (header for the shared memory)
    SupervisedEntityHeader* const dataExchangeHeader_p;

    /* RULECHECKER_comment(0, 4, check_non_private_non_pod_field, "RingBufferInfo data is\
       set to protected scope", true_no_defect) */
    /// Instance of the RingBufferHelper class (for operations on RingBufferInfo type)
    RingBufferHelper ringBufferHelper;
};

}  // namespace ifappl
}  // namespace saf
}  // namespace vrte
}  // namespace bosch

#endif
