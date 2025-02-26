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
/// @file      include/bosch/vrte/stm/eh/externalinterfacefactory.hpp
/// @brief     Class to create stm external interfaces objects
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef BOSCH_VRTE_STM_EH_EXTERNALINTERFACEFACTORY_HPP_INCLUDED
#define BOSCH_VRTE_STM_EH_EXTERNALINTERFACEFACTORY_HPP_INCLUDED

#include "bosch/vrte/stm/eh/iexternalinterfacefactory.hpp"

#include <memory>

namespace bosch
{
namespace vrte
{
namespace stm
{

namespace eh
{

class CIEventHandler;

/// @brief      This class creates external interfaces components
/// @details    It will get a pointer of the EventHandler first, so it can be passed to the external interfaces
///             objects. Without such a pointer, the communication between STM (EH) and the external interfaces
///             wont be possible,
///             After getting the EventHandler pointer, this class will create all the desired interface objects listed
///             inside vCreateComponents method.
///             Once the interface object has been created, it will register at EH if it is interested on receiving STM
///             events
class CExternalInterfacesFactory : public CIExternalInterfacesFactory
{
public:
    /// @brief  Constructor
    CExternalInterfacesFactory(CIEventHandler& eh);
    /// @brief  Destructor
    ~CExternalInterfacesFactory() override;
    /// @brief  Start interfaces
    void start() override;

protected:
    /// @brief      Create external interface object
    void create() override;

protected:
    CIEventHandler& m_eh;
};

}  // namespace eh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // BOSCH_VRTE_STM_EH_EXTERNALINTERFACEFACTORY_HPP_INCLUDED
