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
#ifndef ICHECKPOINTSUPERVISION_HPP_INCLUDED
#define ICHECKPOINTSUPERVISION_HPP_INCLUDED

#include <cstdint>

#include "ara/phm/supervised_entity.h"
#include "bosch/vrte/saf/common/Observer.hpp"
#include "bosch/vrte/saf/supervision/ISupervision.hpp"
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
namespace ifappl
{
class CheckpointObserver;
}
namespace supervision
{
/// @brief The pointer is only stored for the identification of a checkpoint observer. It can be further used for
/// accessing const members only.
using CheckpointIdentifier = const bosch::vrte::saf::ifappl::CheckpointObserver*;

/// Time sorted checkpoint element
/// Defines one element of the time sorting checkpoint buffer
struct TimeSortedCheckpointElement final
{
    /// checkpoint observer object
    CheckpointIdentifier checkpoint_p{nullptr};
    /// captured timestamp
    bosch::vrte::saf::timers::NanoSecondType timestamp{0U};
};

/// @brief Checkpoint based supervision
/// @details Declares the common methods for checkpoint based supervisions.
///          All checkpoint based supervision shall comply to the ICheckpointSupervision interface class.
/* RULECHECKER_comment(0, 3, check_multiple_non_interface_bases, "Here Observer is an interface\
 with a pure virtual function, hence the rule is followed.", false) */
class ICheckpointSupervision : public ISupervision,
                               public saf::common::Observer<ifappl::CheckpointObserver>,
                               public saf::common::Observer<ifexm::ProcessState>
{
public:
    /// @brief No default constructor
    ICheckpointSupervision() = delete;

    /// @brief Constructor
    /// @param [in] f_supervisionConfigName_p       Unique name set by configuration
    /// @warning    Constructor may throw std::exceptions
    ICheckpointSupervision(const char* const f_supervisionConfigName_p) noexcept(false);

    /// @brief Destructor
    /* RULECHECKER_comment(0, 3, check_min_instructions, "Default destructor is not provided\
       a function body", true_no_defect) */
    ~ICheckpointSupervision() override = default;

    /// @brief Status enumeration
    /// @details Decouple checkpoint based supervision from direct usage of LocalSupervisionStatus,
    /// to allow for variation.
    enum class EStatus : uint32_t
    {
        deactivated = static_cast<uint32_t>(ara::phm::LocalSupervisionStatus::kDeactivated),
        ok = static_cast<uint32_t>(ara::phm::LocalSupervisionStatus::kOK),
        failed = static_cast<uint32_t>(ara::phm::LocalSupervisionStatus::kFailed),
        expired = static_cast<uint32_t>(ara::phm::LocalSupervisionStatus::kExpired)
    };

    /// @brief Supervision Type Enumeration
    enum class EType : std::uint32_t
    {
        aliveSupervision = 0,
        deadlineSupervision = 1,
        logicalSupervision = 2
    };

    /// @brief Update checkpoint data
    /// @details Checkpoints are pushed into time sorting buffer.
    /// @param [in] f_observable_r     Checkpoint object which has sent the update
    void updateData(const ifappl::CheckpointObserver& f_observable_r) noexcept(true) override = 0;

    /// @brief Update data received for process states
    /// @details Activation event or deactivation event is inserted into buffer if process state and function group
    /// state changed.
    /// @param [in] f_observable_r     Process state object which has sent the update
    void updateData(const ifexm::ProcessState& f_observable_r) noexcept(true) override = 0;

    /// @brief Get Supervision status
    /// @return     Status of Supervision
    virtual EStatus getStatus(void) const = 0;

    /// @brief Get timestamp of supervision event
    /// @return     Timestamp of checkpoint supervision event
    virtual timers::NanoSecondType getTimestamp(void) const noexcept = 0;

protected:
    /// @brief Default Move Constructor
    /* RULECHECKER_comment(0, 7, check_min_instructions, "Default constructor is not provided\
       a function body", true_no_defect) */
    /* RULECHECKER_comment(0, 5, check_incomplete_data_member_construction, "Default constructor is not provided\
       the member initializer", false) */
    /* RULECHECKER_comment(0, 3, check_copy_in_move_constructor, "Default constructor is not provided\
       the member initializer", false) */
    ICheckpointSupervision(ICheckpointSupervision&&) = default;
    /// @brief No Move Assignment
    ICheckpointSupervision& operator=(ICheckpointSupervision&&) = delete;
    /// @brief No Copy Constructor
    ICheckpointSupervision(const ICheckpointSupervision&) = delete;
    /// @brief No Copy Assignment
    ICheckpointSupervision& operator=(const ICheckpointSupervision&) = delete;
};

}  // namespace supervision
}  // namespace saf
}  // namespace vrte
}  // namespace bosch

#endif
