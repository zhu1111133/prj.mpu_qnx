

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

/// @file         src/app/otaclient/Executable/src/componentsmanager.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#include "componentsmanager.hpp"

namespace bosch
{
namespace bsw
{
namespace recovery
{
ComponentsManager::ComponentsManager(ComponentParameterRef& paraRef)
    : m_paraRef{paraRef}
{
}

void ComponentsManager::stop()
{
    m_webProvider->stop();
    m_driveUpdaterProvider->stop();
    m_functionManager->stop();
    m_driveUpdaterProvider->stop();
    m_securityRequseter->stop();
    m_powerRequester->stop();
}
void ComponentsManager::start(FunctionManager::Ptr functionManager, DriveUpdaterProvider::Ptr driveUpdaterProvider, WebProvider::Ptr webProvider, SecurityRequester::Ptr securityRequester, PowerRequeseter::Ptr powerRequester)
{
    m_functionManager = std::move(functionManager);
    m_functionManager->start();

    m_webProvider = std::move(webProvider);
    m_webProvider->start();

    m_driveUpdaterProvider = std::move(driveUpdaterProvider);
    m_driveUpdaterProvider->start();

    m_securityRequseter = std::move(securityRequester);
    m_securityRequseter->start();

    m_powerRequester = std::move(powerRequester);
    m_powerRequester->start();
}

}  // namespace recovery
}  // namespace bsw
}  // namespace bosch