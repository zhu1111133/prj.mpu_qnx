//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2024 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      src/bosch/vrte/stm/eh/externalinterfacefactory.cpp
/// @brief     Class to create stm external interfaces objects (implementation)
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

#define STM_LOG_CONTEXT EH
#include "bosch/vrte/stm/logging.hpp"

#include "bosch/vrte/stm/eh/externalinterfacefactory.hpp"
#include "bosch/vrte/stm/eh/ieventhandler.hpp"

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace eh
{
/// Constructor of interface factory
CExternalInterfacesFactory::CExternalInterfacesFactory(CIEventHandler& eh)
    : CIExternalInterfacesFactory()
    , m_eh(eh)
{
    static_cast<void>(LOG_DEBUG());
}

/// Destroy the stmInterface factory object
CExternalInterfacesFactory::~CExternalInterfacesFactory()
{
    static_cast<void>(LOG_DEBUG());
}

/// Create interface objects
void CExternalInterfacesFactory::create() {}

/// start factory by calling all the necessary methods
void CExternalInterfacesFactory::start()
{

    create();
}

}  // namespace eh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
