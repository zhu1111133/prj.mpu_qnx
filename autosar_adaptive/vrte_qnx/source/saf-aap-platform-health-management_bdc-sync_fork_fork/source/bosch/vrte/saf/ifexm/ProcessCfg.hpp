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
#ifndef PROCESSCFG_HPP_INCLUDED
#define PROCESSCFG_HPP_INCLUDED

#include <cstdint>

#include "ara/core/string_view.h"
#include "ara/core/vector.h"

namespace bosch
{
namespace vrte
{
namespace saf
{
namespace ifexm
{

/* RULECHECKER_comment(0, 18, check_non_private_non_pod_field, "Process configuration is intended to be\
 data class therefore scope is set to public intentionally.", true_no_defect) */
class ProcessCfg final
{
public:
    /// @brief Data type representing the ProcessExecutionError
    using ProcessExecutionError = std::uint32_t;

    /// @brief The default value to be used for ProcessExecutionError
    // coverity[autosar_cpp14_a0_1_1_violation:FALSE] kDefaultProcessExecutionError is used
    static constexpr ifexm::ProcessCfg::ProcessExecutionError kDefaultProcessExecutionError{0U};

    /// @brief Process shortname
    ara::core::StringView processShortName;

    /// @brief Process Id
    int16_t processId{0};

    /// @brief Configured function group state Ids
    ara::core::Vector<int16_t> configuredFunctionGroupStates{};

    /// @brief Configured process execution errors
    /// @details Same index is used for mapping vectors of process execution errors and function group state Ids
    ara::core::Vector<ProcessExecutionError> processExecutionErrors{};

    /// Process configuration constructor
    /* RULECHECKER_comment(0, 3, check_incomplete_data_member_construction, "Member processShortName is initialized \
    using assignment instead of member initializer list.", true_no_defect) */
    ProcessCfg()
    {
        static_cast<void>(0);
    }
};

}  // namespace ifexm
}  // namespace saf
}  // namespace vrte
}  // namespace bosch

#endif
