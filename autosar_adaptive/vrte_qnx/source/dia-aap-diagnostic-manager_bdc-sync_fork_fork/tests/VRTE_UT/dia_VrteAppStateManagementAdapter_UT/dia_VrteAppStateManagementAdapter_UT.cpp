/*!
 * \file    dia_VrteAppStateManagementAdapter_UT.cpp
 *
 * \class   Factory
 *
 * \brief   UT for class dia_VrteAppStateManagementAdapter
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

#include "dia_VrteAppStateManagementAdapter.h"
#include <dia_MicroCore.h>

namespace dia {

namespace ukernel {

tDiaResult MicroCore::setAppStateAdapter_return = DIA_SUCCESS;

tDiaResult MicroCore::setAppStateAdapter( std::unique_ptr<ApplicationStateManagementAdapterVRTE> )
{
   return setAppStateAdapter_return;
}

} // namespace ukernel

} // namespace dia


namespace dia {

TEST( dia_VrteAppStateManagementAdapter, setup )
{
   dia_VrteAppStateManagementAdapter vrteAppStateManagementAdapter;

   ASSERT_EQ( DIA_SUCCESS, vrteAppStateManagementAdapter.setup() );
}

TEST( dia_VrteAppStateManagementAdapter, shutdown )
{
   dia_VrteAppStateManagementAdapter vrteAppStateManagementAdapter;

   ASSERT_EQ( DIA_SUCCESS, vrteAppStateManagementAdapter.shutdown() );
}

TEST( dia_VrteAppStateManagementAdapter, install )
{
   dia_VrteAppStateManagementAdapter vrteAppStateManagementAdapter;

   ASSERT_EQ( DIA_SUCCESS, vrteAppStateManagementAdapter.install() );
}

TEST( dia_VrteAppStateManagementAdapter, deinstall )
{
   dia_VrteAppStateManagementAdapter vrteAppStateManagementAdapter;

   ASSERT_EQ( DIA_SUCCESS, vrteAppStateManagementAdapter.deinstall() );
}

TEST( dia_VrteAppStateManagementAdapter, activate_ERROR )
{
   dia::ukernel::MicroCore::setAppStateAdapter_return = DIA_E_ERROR;
   dia_VrteAppStateManagementAdapter vrteAppStateManagementAdapter;

   ASSERT_EQ( DIA_E_ERROR, vrteAppStateManagementAdapter.activate() );
}

TEST( dia_VrteAppStateManagementAdapter, activate_SUCCESS )
{
   dia::ukernel::MicroCore::setAppStateAdapter_return = DIA_SUCCESS;
   dia_VrteAppStateManagementAdapter vrteAppStateManagementAdapter;

   ASSERT_EQ( DIA_SUCCESS, vrteAppStateManagementAdapter.activate() );
}

TEST( dia_VrteAppStateManagementAdapter, deactivate )
{
   dia_VrteAppStateManagementAdapter vrteAppStateManagementAdapter;

   ASSERT_EQ( DIA_SUCCESS, vrteAppStateManagementAdapter.deactivate() );
}

}
