//===================================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------------
/// @copyright (c) 2020-2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//===================================================================================
#ifndef IFAPPL_SUPERVISEDENTITYIFDAEMON_HPP_INCLUDED
#define IFAPPL_SUPERVISEDENTITYIFDAEMON_HPP_INCLUDED

#include "ara/core/string.h"
#include "ara/core/vector.h"
#include "bosch/vrte/saf/ifappl/IfAppl_CheckpointObserver.hpp"
#include "bosch/vrte/saf/ifappl/IfAppl_DataStructures.hpp"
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
class SupervisedEntityIfDaemon : public common::Observer<ifexm::ProcessState>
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
    /// @param [in] f_ipcServer_r       IPC interface
    /// @param [in] f_interfaceName_p   Interface name
    /// @throws std::bad_alloc in case of insufficient memory for string allocation
    /// @warning Please ensure that the pointer argument passed to the constructor is always a valid
    /// pointer, as the constructor doesn't check for null pointer access!
    explicit SupervisedEntityIfDaemon(CheckpointIpcServer& f_ipcServer_r,
                                      const char* f_interfaceName_p) noexcept(false);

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
    const ara::core::String& getInterfaceName(void) const noexcept(true);

    /// @brief Attach checkpoint
    /// @details Attaches a checkpoint observer to the supervised entity interface
    /// Note: Attached observers will receive updates in case there is new information
    /// @param [in] f_checkpoint_r      CheckpointObserver which is added to the observer array
    /// @throws std::bad_alloc in case of insufficient memory for vector allocation
    void attachCheckpoint(CheckpointObserver& f_checkpoint_r) noexcept(false);

    /// @brief Update data received from ProcessState
    /// @param [in]  f_observable_r ProcessState object which has send the update
    void updateData(const ifexm::ProcessState& f_observable_r) noexcept(true) override;

    /// @brief Check for new data
    /// @details Check supervised entity interface for new data from application side
    /// @param [in]  f_syncTimestamp    Timestamp till data shall be read, newer data will not be considered
    void checkForNewData(const bosch::vrte::saf::timers::NanoSecondType f_syncTimestamp) noexcept(true);

private:
    /// @brief Check if checkpoint ring buffer overflow has occurred
    /// @details The tailing read index (readIndex - 1) is always expected to be 0 (Clearing must be assured).
    /// This acts as a marker, if the marker is written with a timestamp the ring buffer was completely filled
    /// or in worst case completely overwritten.
    /// @return bool        true: Overflow occurred
    ///                     false: No overflow detected.
    bool isBufferOverflowed(void) const;

    /// @brief Push overflow event information to all checkpoint observer
    /// @details Every attached checkpoint observer will be informed that a data loss event in the
    /// supervised entity has occurred
    void pushOverflowInfoToCheckpointObservers(void) const;

    /// @brief Move to kInactiveOverflow state and push overflow event to observers
    void handleOverflow(void);

    /// @brief Push new data to checkpoint observer
    /// @details The checkpoint ring buffer data is pushed to checkpoint specific objects.
    /// @param [in]  f_syncTimestamp        Timestamp till data shall be read, newer data will not be considered
    /// @returns True if reading data from IPC channel and pushing data to observers was successful, else false
    bool pushNewDataToCheckpointObservers(const bosch::vrte::saf::timers::NanoSecondType f_syncTimestamp);

    /// @brief Push a single checkpoint to observers
    /// @param[in] f_elem_r The checkpoint to push to observers
    void pushCheckpointToObservers(CheckpointBufferElement& f_elem_r);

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

    /// @brief IPC connection to application
    CheckpointIpcServer& ipcserver_r;

    /// Logger
    logging::PhmLogger& logger_r;
};

}  // namespace ifappl
}  // namespace saf
}  // namespace vrte
}  // namespace bosch

#endif
