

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

/// @file         src/app/otaclient/Executable/src/componentsmanager.hpp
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
#include "componentParameterRef.hpp"
#include "driveupdate.hpp"
#include "driveupdaterprovider.hpp"
#include "webprovider.hpp"
#include "securityrequester.hpp"
#include "powerrequeseter.hpp"

namespace bosch
{
namespace bsw
{
namespace recovery
{
using bosch::bsw::swupdate::log::Logger;

class ComponentsManager
{
public:
    using Ptr = std::shared_ptr<ComponentsManager>;

    /// Explicit parameterized constructor
    ComponentsManager(ComponentParameterRef& paraRef);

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
        DriveUpdaterProvider::Ptr driveUpdaterProvider,
        WebProvider::Ptr webProvider,
        SecurityRequester::Ptr securityRequester,
        PowerRequeseter::Ptr powerRequester);

    void stop();

private:
    ComponentParameterRef& m_paraRef;
    SecurityRequester::Ptr m_securityRequseter;

    WebProvider::Ptr m_webProvider;
    FunctionManager::Ptr m_functionManager;
    DriveUpdaterProvider::Ptr m_driveUpdaterProvider;
    PowerRequeseter::Ptr m_powerRequester;
};

}  // namespace recovery
}  // namespace bsw
}  // namespace bosch

#endif  //COMPONENTSMANAGER_HPP
