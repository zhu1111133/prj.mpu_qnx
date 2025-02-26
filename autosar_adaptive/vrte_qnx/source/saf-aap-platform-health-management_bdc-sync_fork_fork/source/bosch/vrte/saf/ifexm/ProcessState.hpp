//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// \copyright (c) 2022-2024, Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================
#ifndef PROCESSSTATE_HPP_INCLUDED
#define PROCESSSTATE_HPP_INCLUDED

#include "ara/core/string.h"
#include "bosch/vrte/saf/common/Observer.hpp"
#include "bosch/vrte/saf/ifexm/ProcessCfg.hpp"
#include "bosch/vrte/saf/timers/Timers_OsClock.hpp"
#include "exm/psc/common.hpp"

namespace bosch
{
namespace vrte
{
namespace saf
{
namespace ifexm
{

/// @brief Process State
/// @details The Process State class dispatches process state changes to the attached observers.
class ProcessState : public saf::common::Observable<ProcessState>
{
public:
    /// @brief No Default Constructor.
    ProcessState() = delete;

    /// @brief Constructor
    /// @param [in] f_processCfg_r   Process configuration structure
    explicit ProcessState(const ProcessCfg& f_processCfg_r) noexcept(false);

    /// @brief Default Move Constructor
    /* RULECHECKER_comment(0, 7, check_min_instructions, "Default constructor is not provided\
       a function body", true_no_defect) */
    /* RULECHECKER_comment(0, 5, check_incomplete_data_member_construction, "Default constructor is not provided\
       the member initializer", false) */
    /* RULECHECKER_comment(0, 3, check_copy_in_move_constructor, "The default move constructor invokes parameterised\
       constructor internally. This invokes ara::core::String copy construction", true_no_defect) */
    ProcessState(ProcessState&&) = default;

    /// @brief No Copy Constructor
    ProcessState(const ProcessState&) = delete;
    /// @brief No Copy Assignment
    ProcessState& operator=(const ProcessState&) = delete;
    /// @brief No Move Assignment
    ProcessState& operator=(ProcessState&&) = delete;

    /// @brief Default Destructor
    /* RULECHECKER_comment(0, 5, check_min_instructions, "Default destructor is not provided\
       a function body", true_no_defect) */
    ~ProcessState() override = default;

    /// @brief Get configured process name
    /// @return     Returns configured process name
    ara::core::StringView getConfigName() const noexcept;

    /// @brief Get process ID
    /// @return     Returns process ID
    int16_t getProcessId(void) const noexcept;

    /// @brief Enumeration of process states
    enum class EProcState : uint8_t
    {
        idle = static_cast<uint8_t>(exm::apl::State::IDLE),
        starting = static_cast<uint8_t>(exm::apl::State::STARTING),
        init = static_cast<uint8_t>(exm::apl::State::INITIALIZING),
        running = static_cast<uint8_t>(exm::apl::State::RUNNING),
        sigterm = static_cast<uint8_t>(exm::apl::State::TERMINATING),
        off = static_cast<uint8_t>(exm::apl::State::TERMINATED)
    };

    /// @brief Get Process State
    /// @return     Returns Process State
    EProcState getState() const noexcept;

    /// @brief Set process state
    /// @param [in] f_processStateId   Process state id
    void setState(ProcessState::EProcState f_processStateId) noexcept;

    /// @brief Get Function Group State
    /// @return     Return active Function Group State ID
    int16_t getFunctionGroupState() const noexcept;

    /// @brief Set function group state
    /// @param [in] f_funcGroupStateId    Function group state id
    void setFunctionGroupState(int16_t f_funcGroupStateId) noexcept;

    /// @brief Get Timestamp for current event
    /// @return     Timestamp of current event
    timers::NanoSecondType getTimestamp() const noexcept;

    /// @brief Set timestamp of process state
    /// @param [in] f_timestamp  timestamp of process state
    void setTimestamp(timers::NanoSecondType f_timestamp) noexcept;

    /// @brief Get the process execution error for the current FG state
    /// @return     Process Execution Error
    ProcessCfg::ProcessExecutionError getProcessExecutionError() const noexcept;

    /// @brief Push Data
    /// @details Push process state related information, which shall be distribute to observers.
    void pushData(void) noexcept;

private:
    /// @brief Process short name
    const ara::core::String k_processShortName;

    /// @brief Process id
    const int16_t k_processId;

    /// @brief Current function group state
    int16_t functionGroupState{0};

    /// @brief Current process state
    EProcState eProcState{ProcessState::EProcState::idle};

    /// @brief Configured function group state Ids
    ara::core::Vector<int16_t> configuredFunctionGroupStates{};

    /// @brief Configured process execution errors
    /// @details Same index is used for mapping vectors of process execution errors and function group state Ids
    ara::core::Vector<ProcessCfg::ProcessExecutionError> processExecutionErrors{};

    /// @brief Current timestamp of process
    timers::NanoSecondType timestamp{UINT64_MAX};
};

}  // namespace ifexm
}  // namespace saf
}  // namespace vrte
}  // namespace bosch

#endif
