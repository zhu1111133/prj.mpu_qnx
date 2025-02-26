//===================================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------------
/// @copyright (c) 2021-2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//===================================================================================
#ifndef IFAPPL_CHECKPOINTOBSERVER_HPP_INCLUDED
#define IFAPPL_CHECKPOINTOBSERVER_HPP_INCLUDED

#include <ara/core/string.h>

#include <cstdint>

#include "bosch/vrte/saf/common/Observer.hpp"
#include "bosch/vrte/saf/ifexm/ProcessState.hpp"
#include "bosch/vrte/saf/timers/Timers_OsClock.hpp"

namespace bosch
{
namespace vrte
{
namespace saf
{
namespace ifappl
{

/// @brief Checkpoint Observer
/// @details The checkpoint observer class acts as a distributor between a supervised entity interface
/// and a Supervision. It forwards only those checkpoint informations which are required for the
/// attached supervisions.
class CheckpointObserver : public saf::common::Observable<CheckpointObserver>
{
public:
    /// @brief No Default Constructor.
    CheckpointObserver() = delete;

    /// @brief No Copy Constructor
    CheckpointObserver(const CheckpointObserver&) = delete;
    /// @brief No Copy Assignment
    CheckpointObserver& operator=(const CheckpointObserver&) = delete;
    /// @brief No Move Assignment
    CheckpointObserver& operator=(CheckpointObserver&&) = delete;

    /// @brief Constructor
    /// @param [in] f_checkpointCfgName_p       Name of the corresponding configured supervision checkpoint container
    /// @param [in] f_checkpointId              ID of checkpoint
    /// @param [in] f_processState_p            The process that is reporting this checkpoint
    /// @throws std::bad_alloc in case of insufficient memory for string allocation
    CheckpointObserver(const char* const f_checkpointCfgName_p, const uint32_t f_checkpointId,
                       const ifexm::ProcessState* f_processState_p) noexcept(false);

    /// @brief Default Move Constructor
    /// Cannot be noexcept, since the base class move constructor is not noexcept
    /* RULECHECKER_comment(0, 7, check_min_instructions, "Default constructor is not provided\
       a function body", true_no_defect) */
    /* RULECHECKER_comment(0, 5, check_incomplete_data_member_construction, "Default constructor is not provided\
       the member initializer", false) */
    /* RULECHECKER_comment(0, 3, check_copy_in_move_constructor, "The default move constructor invokes parameterised\
       constructor internally. This invokes ara::core::String copy construction", true_no_defect) */
    CheckpointObserver(CheckpointObserver&&) = default;

    /// @brief Default Destructor
    ~CheckpointObserver() override = default;

    /// @brief Get checkpoint ID
    /// @return uint32_t    ID of checkpoint
    uint32_t getId(void) const noexcept(true);

    /// @brief Get timestamp
    /// @return NanoSecondType  Timestamp value of the reported checkpoint in [nano seconds]
    bosch::vrte::saf::timers::NanoSecondType getTimestamp(void) const noexcept(true);

    /// @brief Push data to checkpoint observer
    /// @details Push the checkpoint timestamp to the checkpoint observer to notify it was reported
    /// @param [in] f_timestamp     Timestamp value captured when the checkpoint was reported in [nano seconds]
    void pushData(const bosch::vrte::saf::timers::NanoSecondType f_timestamp) noexcept(true);

    /// @brief Set data loss event
    /// @details Set data loss event in the checkpoint observer
    /// @param [in] f_isDataLossEvent   set data loss event marker
    void setDataLossEvent(const bool f_isDataLossEvent) noexcept(true);

    /// @brief Is Data loss event
    /// @return     Data loss event occurred (true)
    bool getDataLossEvent(void) const noexcept(true);

    /// @brief Get the configuration name of the corresponding SupervisionCheckpoint
    /// @return     Name of the corresponding SupervisionCheckpoint (configuration element)
    const char* getConfigName(void) const noexcept(true);

    /// @brief Return the process that is reporting this checkpoint
    /// @return process state
    const ifexm::ProcessState* getProcess(void) const noexcept(true);

private:
    /// @brief Name of the corresponding configured SupervisionCheckpoint
    const ara::core::String k_configName;

    /// @brief Checkpoint identification
    const uint32_t k_checkpointId;

    /// @brief The process that is reporting this checkpoint
    const ifexm::ProcessState* processState;

    /// @brief Data loss event marker
    bool isDataLossEvent;

    /// @brief Timestamp value in [nano seconds]
    bosch::vrte::saf::timers::NanoSecondType timestamp;
};

}  // namespace ifappl
}  // namespace saf
}  // namespace vrte
}  // namespace bosch

#endif
