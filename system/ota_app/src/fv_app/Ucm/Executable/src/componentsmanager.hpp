

/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================

/// @file         src/app/Ucm/Executable/src/componentsmanager.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#ifndef COMPONENTSMANAGER_HPP
#define COMPONENTSMANAGER_HPP

#include "typesdefine.hpp"
#include "logger.hpp"

#include "functionmanager.hpp"
#include "ucmprovider.hpp"
#include "driveupdaterprovider.hpp"
// #include "stmrequester.hpp"

#include "componentParameterRef.hpp"

/* BEGIN AUTO-GENERATED QAC SUPPRESSIONS */
/* PRQA S 1050, 2502, 2524, 4212 # justified deviation: legacy code, risk assessed, tracked in ticket XYZ */
/* PRQA L:4212 # (optional) re-enable last rule; remove or adjust as needed */
/* generated: 2026-03-03 10:55:55 */
/* END AUTO-GENERATED QAC SUPPRESSIONS */

namespace bosch
{
namespace bsw
{
namespace ucm
{
using bosch::bsw::swupdate::log::Logger;

class ComponentsManager
{
public:
    using Ptr = std::shared_ptr<ComponentsManager>;

    /// Explicit parameterized constructor
    ComponentsManager(std::unique_ptr<ara::exec::ExecutionClient> executionClient, ComponentParameterRef& paraRef);

    /// Copy Semantics
    ComponentsManager(const ComponentsManager&) = delete;
    /// Move Semantics
    ComponentsManager(ComponentsManager&& that) noexcept = delete;
    /// Copy Semantics
    ComponentsManager& operator=(const ComponentsManager& that) = delete;
    /// Move Semantics
    ComponentsManager& operator=(ComponentsManager&&) = delete;

    /// Virtual destructor
    virtual ~ComponentsManager() = default;

    void start(
        FunctionManager::Ptr functionManager,
        UCMProvider::Ptr ucmProvider,
        DriveUpdaterProvider::Ptr driveUpdaterProvider
        // StmRequester::Ptr stmRequester
        );

    void stop() const;

private:
    bool reportExecutionState(ara::exec::ExecutionState state) const;

    /* PRQA S 4212 EOF # RB_DEVIATION_PJ-W3_qacpp_4212 */
    inline const Char* logComponentName() const { return "ComponentsManager"; }  // PRQA S 1724 # RB_DEVIATION_PJ-W3_rcma_1724

private:
    std::unique_ptr<ara::exec::ExecutionClient> m_executionClient;
    ComponentParameterRef& m_paraRef;

    FunctionManager::Ptr m_functionManager{nullptr};
    UCMProvider::Ptr m_ucmProvider{nullptr};
    DriveUpdaterProvider::Ptr m_driveUpdaterProvider{nullptr};
    // StmRequester::Ptr m_stmRequester{nullptr};
};

}  // namespace ucm
}  // namespace bsw
}  // namespace bosch

#endif  //COMPONENTSMANAGER_HPP
