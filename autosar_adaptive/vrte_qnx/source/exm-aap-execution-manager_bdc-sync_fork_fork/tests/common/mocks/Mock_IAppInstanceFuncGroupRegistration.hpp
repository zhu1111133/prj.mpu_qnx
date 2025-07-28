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

/// @file       Mock_IAppInstanceFuncGroupRegistration.hpp
/// @brief      Mock for IAppInstanceFuncGroupRegistration
/// @copyright  2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation.
/// @author     Avnish Kasbi

#ifndef MOCKS_MOCK_IAPPINSTANCEFUNCGROUPREGISTER_HPP_INCLUDED
#define MOCKS_MOCK_IAPPINSTANCEFUNCGROUPREGISTER_HPP_INCLUDED

#include <stdint.h>
#include "utils/FuncGroupId.hpp"
#include "utils/FuncGroupStateId.hpp"
#include "utils/AppInstId.hpp"
#include "../../../deliverables/src/ldr/inc/ldr/IAppInstanceFuncGroupRegistration.hpp"
#include "gmock/gmock.h"

namespace exm
{
namespace testing
{

/*! \class    Mock_IAppInstanceFuncGroupRegistration
 *  \brief    Interface to register an Application Instance at a certain FG State.
 */
class Mock_IAppInstanceFuncGroupRegistration : public ldr::IAppInstanceFuncGroupRegistration
{
public:
    /*!Add an application reference to an existing Function Group and Function Group State.
     *
     * \param[in]   fgId         ID of the function group to which the application shall be added.
     * \param[in]   state        ID of the state to which the application shall be added.
     * \param[in]   application  ID of the application to add.
     *
     * \return  OK on success, any other code indicates an error.
     */

    MOCK_METHOD3(AddApplicationToState, StdReturnType(FuncGroupId fgId, FuncGroupStateId state, AppInstId application));
    MOCK_METHOD3(RemoveApplicationFromState, StdReturnType(FuncGroupId fgId, FuncGroupStateId state, AppInstId application));
    MOCK_METHOD1(AllRemoveApplicationFromState, StdReturnType(AppInstId application));
};

} // namespace testing
} // namespace exm

#endif
