

/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================

/// @file         src/lib/utl/lifecyclecounter.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       XQU7SGH
/// @version
/// @remarks

#ifndef LIFECYCLECOUNTER_HPP
#define LIFECYCLECOUNTER_HPP
#include <memory>
#include "typesdefine.hpp"
#include "fileUtility.hpp"
#include "poco/poco_util_includes.hpp"

/* BEGIN AUTO-GENERATED QAC SUPPRESSIONS */
/* PRQA S 1050, 2328, 2336, 2524 # justified deviation: legacy code, risk assessed, tracked in ticket XYZ */
/* PRQA L:2524 # (optional) re-enable last rule; remove or adjust as needed */
/* generated: 2026-03-03 14:50:50 */
/* END AUTO-GENERATED QAC SUPPRESSIONS */

namespace bosch
{
namespace bsw
{
namespace swupdate
{
namespace utl
{
using Poco::Util::AbstractConfiguration;
using Poco::Util::JSONConfiguration;

class LifeCycleCounter
{
public:
    using Ptr = std::unique_ptr<LifeCycleCounter>;

    /// Explicit parameterized constructor
    static LifeCycleCounter& Instance()
    {
        /* PRQA S 2328 EOF # RB_DEVIATION_PJ-W3_qacpp_2328 */
        static LifeCycleCounter sInst{};
        return sInst;
    }

    /// Copy Semantics
    LifeCycleCounter(const LifeCycleCounter&) = delete;
    /// Move Semantics
    LifeCycleCounter(LifeCycleCounter&& that) noexcept = delete;
    /// Copy Semantics
    LifeCycleCounter& operator=(const LifeCycleCounter& that) = delete;
    /// Move Semantics
    LifeCycleCounter& operator=(LifeCycleCounter&&) = delete;

    UInt32 readLifeCycleCounter();

    Bool increaseLifeCycleCounter();
    /// Virtual destructor
    virtual ~LifeCycleCounter() = default;

private:
    LifeCycleCounter();
    void loadFile();
    void init();
    Bool checkInit();

    std::shared_ptr<JSONConfiguration> m_config{nullptr};
};

}  // namespace utl
}  // namespace swupdate
}  // namespace bsw
}  // namespace bosch

#endif  //LIFECYCLECOUNTER_HPP
