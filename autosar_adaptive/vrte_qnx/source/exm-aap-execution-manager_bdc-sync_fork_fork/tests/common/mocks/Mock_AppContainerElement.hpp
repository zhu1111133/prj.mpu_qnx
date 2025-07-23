//====================================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------------
// © 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//====================================================================================
/// @file      Mock_AppContainerElement.hpp
/// @brief     Mock for AppContainerElement
/// @author    Arnaud Riess
//====================================================================================

#ifndef MOCK_MOCK_APPCONTAINERELEMENT_HPP_INCLUDED
#define MOCK_MOCK_APPCONTAINERELEMENT_HPP_INCLUDED

#include "gmock/gmock.h"
#include <stdint.h>
#include "utils/AppContainer.hpp"

namespace exm
{
namespace testing
{

/*! \class    Mock_AppContainerElement
 *  \brief    Mock for AppContainerElement
 */
class Mock_AppContainerElement : public utils::AppContainerElement
{
public:
    /// @brief Is this object corresponding to an application ID
    /// @param[in] app_id_ Application Id to match with.
    /// @return  bool
    ///      TRUE :if app_id_ matches to this object
    ///      FALSE :if app_id_ not match
    MOCK_METHOD1(isMatching, bool(const AppInstId app_id_));

    /// @brief Sets this object to an application ID
    /// @param[in] app_id_ Application Id to set.
    MOCK_METHOD1(setAppId, void(const AppInstId app_id_));
};

} // namespace testing
} // namespace exm

#endif
