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
#ifndef PROCESSCFG_HPP_INCLUDED
#define PROCESSCFG_HPP_INCLUDED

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
    /// Process shortname
    ara::core::StringView processShortName;
    /// Process Id
    int16_t processId{0};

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
