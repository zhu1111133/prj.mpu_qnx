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
#ifndef IFAPPL_SUPERVISEDENTITYIFDAEMON_HPP_INCLUDED
#define IFAPPL_SUPERVISEDENTITYIFDAEMON_HPP_INCLUDED

#include "ara/core/string.h"
#include "ara/core/vector.h"
#include "bosch/vrte/saf/ifappl/IfAppl_CheckpointObserver.hpp"
#include "bosch/vrte/saf/ifappl/IfAppl_SupervisedEntityIf.hpp"
#include "bosch/vrte/saf/logging/PhmLogger.hpp"
#include "bosch/vrte/saf/timers/Timers_OsClock.hpp"

namespace bosch
{
namespace vrte
{
namespace saf
{
namespace ifexm
{
class ProcessState;
}
namespace supervision
{
class Local;
class Global;
}  // namespace supervision

namespace ifappl
{

/// @brief Supervised Entity Interface for PHM Deamon
/// @details The SupervisedEntityIfDaemon class provides methods to write/read information to the
/// data exchange between PHM daemon and Application, which are only required on PHM Daemon side.
/* RULECHECKER_comment(0, 3, check_multiple_non_interface_bases, "Observable and Observer are tolerated\
    exceptions of this rule.", false) */
class SupervisedEntityIfDaemon : public SupervisedEntityIf, public common::Observer<ifexm::ProcessState>
{
public:
    /// @brief No Default Constructor
    SupervisedEntityIfDaemon() = delete;

    /// @brief No Copy Constructor
    SupervisedEntityIfDaemon(const SupervisedEntityIfDaemon&) = delete;
    /// @brief No Copy Assignment
    SupervisedEntityIfDaemon& operator=(const SupervisedEntityIfDaemon&) = delete;
    /// @brief No Move Assignment
    SupervisedEntityIfDaemon& operator=(SupervisedEntityIfDaemon&&) = delete;

    /// @brief Constructor
    /// @param [in] f_dataExchangeStartLocation_p   Pointer to shared memory of layout:
    ///                                             - SupervisedEntityHeader
    ///                                             - CheckpointRingBuffer[ringBufferSize] (dynamic size)
    /// @param [in] f_interfaceName_p               Interface name
    /// @warning Please ensure that the pointer argument passed to the constructor is always a valid
    /// pointer, as the constructor doesn't check for null pointer access!
    explicit SupervisedEntityIfDaemon(SupervisedEntityHeader* const f_dataExchangeStartLocation_p,
                                      const char* f_interfaceName_p);

    /// @brief Default Move Constructor
    /* RULECHECKER_comment(0, 7, check_min_instructions, "Default constructor is not provided\
       a function body", true_no_defect) */
    /* RULECHECKER_comment(0, 5, check_incomplete_data_member_construction, "Default constructor is not provided\
       the member initializer", false) */
    /* RULECHECKER_comment(0, 3, check_copy_in_move_constructor, "The default move constructor invokes parameterised\
       constructor internally. This invokes ara::core::String copy construction", true_no_defect) */
    SupervisedEntityIfDaemon(SupervisedEntityIfDaemon&&) = default;

    /// @brief Default Destructor
    /* RULECHECKER_comment(0, 3, check_min_instructions, "Default destructor is not provided\
       a function body", true_no_defect) */
    ~SupervisedEntityIfDaemon() override = default;

    /// @brief Get interface Name
    /// @return     Interface name as string
    const ara::core::String& getInterfaceName(void) const;

    /// @brief Write ring buffer size
    /// @details Write given ring buffer size in data exchange
    /// @param [in] f_bufferSize    Checkpoint ring buffer size
    void setCheckpointBufferSize(const uint16_t f_bufferSize) override;

    /// @brief Attach checkpoint
    /// @details Attaches a checkpoint observer to the supervised entity interface
    /// Note: Attached observers will receive updates in case there is new information
    /// @param [in] f_checkpoint_r      CheckpointObserver which is added to the observer array
    void attachCheckpoint(CheckpointObserver& f_checkpoint_r);

    /// @brief Update data received from ProcessState
    /// @param [in]  f_observable_r ProcessState object which has send the update
    void updateData(const ifexm::ProcessState& f_observable_r) noexcept (true) override;

    /// @brief Check for new data
    /// @details Check supervised entity interface for new data from application side
    /// @param [in]  f_syncTimestamp    Timestamp till data shall be read, newer data will not be considered
    void checkForNewData(const bosch::vrte::saf::timers::NanoSecondType f_syncTimestamp);

    /// @brief Get checkpoint timestamp
    /// @details Get the checkpoint timestamp of the given checkpoint ring buffer element.
    /// @param [in]  f_bufferIndex   Valid ring buffer index between 0 an ringBufferSize
    /// @return NanoSecondType           Timestamp of given ring buffer index in [nano seconds]
    ///                                  0 in case index out of range
    // Since this method is called only when the supervised entity shared memory
    // has not overflown, it can be safely assumed that the checkpoint ring buffer
    // contains a positive valid timestamp.
    bosch::vrte::saf::timers::NanoSecondType getCheckpointTimestamp(const uint16_t f_bufferIndex) const;

    /// @brief Get checkpoint ID
    /// @details Get the checkpoint ID of the given checkpoint ring buffer element.
    /// @param [in]  f_bufferIndex   Valid ring buffer index between 0 an ringBufferSize
    /// @return uint32_t                 ID of given ring buffer index
    ///                                  0 in case index out of range
    // Since this method is called only when the supervised entity shared memory
    // has not overflown, it can be safely assumed that the checkpoint ring buffer
    // contains a positive valid checkpoint ID.
    uint32_t getCheckpointId(const uint16_t f_bufferIndex) const;

protected:
    /// @brief Check if checkpoint ring buffer overflow has occurred
    /// @details The tailing read index (readIndex - 1) is always expected to be 0 (Clearing must be assured).
    /// This acts as a marker, if the marker is written with a timestamp the ring buffer was completely filled
    /// or in worst case completely overwritten.
    /// @return bool        true: Overflow occurred
    ///                     false: No overflow detected.
    bool isBufferOverflowed(void) const;

    /// @brief Set the version of the Data structure used for communication with PHM daemon
    /// @param [in] f_dataExchangeVersionInfo  Version info structure with the version information set
    void setDataExchangeVersionInfo(const VersionInfo f_dataExchangeVersionInfo) const;

    /// @brief Set Instance Specifier Path
    /// @details Set the debug information - Instance Specifier path in the
    /// 'SupervisedEntityHeader' class instance in the shared memory
    /// @param [in] f_instanceSpecifierPath_p  Metamodel path of the Instance specifier
    ///                                        of the connected SE
    void setInstanceSpecifierPath(const char* const f_instanceSpecifierPath_p) const;

    /// @brief Clear the tailing checkpoint ring buffer read element
    /// @details This is used as a marker to enable the checkpoint ring buffer overflow check
    /// It will clear ring buffer element readIndex - 1
    void clearTailingReadElement(void) const;

    /// @brief Push new data to checkpoint observer
    /// @details The checkpoint ring buffer data is pushed to checkpoint specific objects.
    /// @param [in]  f_writeIndexSnapshot   Snapshot of the write index where the application
    ///                                     would write the next data
    /// @param [in]  f_syncTimestamp        Timestamp till data shall be read, newer data will not be considered
    void pushNewDataToCheckpointObservers(const uint16_t f_writeIndexSnapshot,
                                          const bosch::vrte::saf::timers::NanoSecondType f_syncTimestamp);

    /// @brief Push overflow event information to all checkpoint observer
    /// @details Every attached checkpoint observer will be informed that a data loss event in the
    /// supervised entity has occurred
    void pushOverflowInfoToCheckpointObservers(void) const;

private:
    /// Internal states for instances of this class
    enum class EInternalState : std::uint8_t
    {
        kActive,           ///< Interface active
        kInactive,         ///< Interface inactive
        kInactiveOverflow  ///< Interface inactive due to overflow
    };

    /// Current internal state
    EInternalState status{EInternalState::kInactive};

    /// @brief Current Activation request
    bool isActivateRequest{false};

    /// @brief Current Deactivation request
    bool isDeactivateRequest{false};

    /// @brief Process restart status
    bool isProcessRestarted{false};

    /// Interface name
    const ara::core::String k_interfaceName;

    /// Array of checkpoint observers attached to the supervised entity interface
    ara::core::Vector<CheckpointObserver*> checkpointObservers{};

    /// Logger
    logging::PhmLogger& logger_r;
};

}  // namespace ifappl
}  // namespace saf
}  // namespace vrte
}  // namespace bosch

#endif
