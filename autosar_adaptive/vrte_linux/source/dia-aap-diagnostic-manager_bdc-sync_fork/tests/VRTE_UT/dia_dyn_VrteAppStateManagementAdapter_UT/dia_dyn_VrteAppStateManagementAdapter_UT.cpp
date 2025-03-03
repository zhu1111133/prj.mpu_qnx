/*!
 * \file    dia_dyn_VrteAppStateManagementAdapter_UT.cpp
 *
 * \class   Factory
 *
 * \brief   UT for class dia_dyn_VrteAppStateManagementAdapter
 *
 * \ingroup  test
 *
 * \copyright  (c) 2023 Robert Bosch GmbH
 *
 * The reproduction, distribution and utilization of this file as
 * well as the communication of its contents to others without express
 * authorization is prohibited. Offenders will be held liable for the
 * payment of damages. All rights reserved in the event of the grant
 * of a patent, utility model or design.
 */

#include "gtest/gtest.h"
#include <memory>

#include "dia_dyn_VrteAppStateManagementAdapter.h"

namespace dia {

TEST( Dyn_AppStateManagement_Adapter, Dyn_AppStateManagement_Adapter_ctor_dtor )
{
   auto ptr_Dyn_AppStateManagement_Adapter = new Dyn_AppStateManagement_Adapter();

   ASSERT_TRUE( ptr_Dyn_AppStateManagement_Adapter != nullptr );
   delete ptr_Dyn_AppStateManagement_Adapter;
   ASSERT_TRUE( ptr_Dyn_AppStateManagement_Adapter != nullptr );
}

}
