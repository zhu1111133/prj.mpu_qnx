//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2019 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file       Mock_IAppInstanceFuncGroupRegistration.hpp
/// @brief      Mock for IAppInstanceFuncGroupRegistration
/// @copyright  Robert Bosch GmbH  2019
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

};

}
}

#endif
