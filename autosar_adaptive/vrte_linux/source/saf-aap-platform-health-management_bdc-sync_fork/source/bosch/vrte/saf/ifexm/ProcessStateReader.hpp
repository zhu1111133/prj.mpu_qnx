//==============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//==============================================================================
#ifndef PROCESSSTATEREADER_HPP_INCLUDED
#define PROCESSSTATEREADER_HPP_INCLUDED

#include <ara/core/map.h>

#include "bosch/vrte/saf/ifexm/ProcessState.hpp"
#include "bosch/vrte/saf/logging/PhmLogger.hpp"
#include "bosch/vrte/saf/timers/Timers_OsClock.hpp"
#include "xaap/exm/psc/IProcessStateClient.hpp"
#include "xaap/exm/psc/PosixProcess.hpp"

namespace bosch
{
namespace vrte
{
namespace saf
{
namespace ifexm
{

/// @brief Process State reader
/// @details The Process State reader fetches process state updates via the exm library and distributes
/// the information to the Process State classes.
class ProcessStateReader
{
public:
    /// @brief Default Constructor
    ProcessStateReader();

    /// @brief No Copy Constructor
    ProcessStateReader(const ProcessStateReader&) = delete;
    /// @brief No Move Constructor
    ProcessStateReader(ProcessStateReader&&) = delete;
    /// @brief No Copy Assignment
    ProcessStateReader& operator=(const ProcessStateReader&) = delete;
    /// @brief No Move Assignment
    ProcessStateReader& operator=(ProcessStateReader&&) = delete;

    /// @brief Default Destructor
    virtual ~ProcessStateReader() = default;

    /// @brief Initialize Process State Reader
    /// @details Initialize Process State Reader by calling initialization function of EXM-state-client.
    /// @return     true (successful initialization), false (failed initialization)
    bool init(void) noexcept(false);

    /// @brief Register process states for reader
    /// @param [in]  f_processState_r   Process state which is to be registered
    /// @param [in]  f_processId        Process ID
    /// @return     true (registered), false (not registered)
    bool registerProcessState(ProcessState& f_processState_r, const int16_t f_processId) noexcept(false);

    /// @brief Deregister process states from reader
    /// @param [in]  f_processState_r   Process state which is to be deregistered
    /// @param [in]  f_processId        Process ID
    void deregisterProcessState(ProcessState& f_processState_r, const int16_t f_processId) noexcept;

    /// @brief Distribute changes
    /// @details Distribute process state changes to the registered Process State classes
    /// @param [in] f_syncTimestamp   Timestamp for cyclic synchronization
    /// @return     true (successful process state distribution), false (failed process state distribution)
    bool distributeChanges(const timers::NanoSecondType f_syncTimestamp);

private:
    /// @brief Push update for changed registered process
    /// @param [in] f_changedPosixProcess_r   Posix Process for which push update is needed
    /// @param [in] f_syncTimestamp           Timestamp for cyclic synchronization
    /// @return     true (sync timestamp is reached), false (sync timestamp is not yet reached)
    bool pushUpdateTill(const xaap::exm::psc::PosixProcess& f_changedPosixProcess_r,
                        const timers::NanoSecondType f_syncTimestamp);

    /// @brief Translate EXM ApplicationInstance::State to ProcessState::EProcState
    /// @param [in]  f_processStateExm   Process state from EXM
    /// @return     Process state (e.g: idle, running, off)
    static ProcessState::EProcState translateProcessState(
        const xaap::exm::apl::ApplicationInstance::State f_processStateExm) noexcept;

    /// @brief Process state client for PHM daemon
    xaap::exm::psc::IProcessStateClient processStateClientPhm;

    /// @brief Logger
    logging::PhmLogger& logger_r;

    /// @brief Map for process id and process state object
    ara::core::Map<int16_t, ProcessState*> processStateMap{};

    /// @brief Flag for pending pushData from previous distribution of process state changes
    bool isPushPending{false};

    /// @brief Pointer for last changed process for which push update is pending
    ProcessState* lastChangedProcess_p{nullptr};
};

}  // namespace ifexm
}  // namespace saf
}  // namespace vrte
}  // namespace bosch

#endif
