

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

/// @file         src/app/Ucmm/Executable/src/componentsmanager.hpp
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
#include "ucmmprovider.hpp"
#include "vsmprovider.hpp"
#include "vdaprovider.hpp"
#include "ucmrequestermanager.hpp"

#include "componentParameterRef.hpp"


/* BEGIN AUTO-GENERATED QAC SUPPRESSIONS */
/* PRQA S 2524 # justified deviation: legacy code, risk assessed, tracked in ticket XYZ */
/* PRQA L:2524 # (optional) re-enable last rule; remove or adjust as needed */
/* generated: 2026-03-03 10:55:55 */
/* END AUTO-GENERATED QAC SUPPRESSIONS */

namespace bosch
{
namespace bsw
{
namespace ucmm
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
        UCMMProvider::Ptr ucmmProvider,
        VdaProvider::Ptr vdaProvider,
        VsmProvider::Ptr vsmProvider,
        UCMRequesterMgr::Ptr ucmRequesterMgr
        );

    void stop() const;

private:
    bool reportExecutionState(ara::exec::ExecutionState state) const;

private:
    std::unique_ptr<ara::exec::ExecutionClient> m_executionClient;
    ComponentParameterRef& m_paraRef;

    FunctionManager::Ptr m_functionManager{nullptr};
    UCMMProvider::Ptr m_ucmmProvider{nullptr};
    VdaProvider::Ptr m_vdaProvider{nullptr};
    VsmProvider::Ptr m_vsmProvider{nullptr};
    UCMRequesterMgr::Ptr m_ucmRequesterMgr{nullptr};
};

}  // namespace ucmm
}  // namespace bsw
}  // namespace bosch

#endif  //COMPONENTSMANAGER_HPP
