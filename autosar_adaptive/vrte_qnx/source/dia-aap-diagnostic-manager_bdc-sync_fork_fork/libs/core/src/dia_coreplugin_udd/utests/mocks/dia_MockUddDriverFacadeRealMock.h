/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    mocks
 *
 * \copyright  (c) 2020-2022 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_PLUGIN_UDD_UTESTS_MOCKS_DIA_MOCK_UDD_DRIVER_FACADE_REAL_MOCK_H_INCLUDED
#define DIA_PLUGIN_UDD_UTESTS_MOCKS_DIA_MOCK_UDD_DRIVER_FACADE_REAL_MOCK_H_INCLUDED

#include "gmock/gmock.h"
#include <udd_DriverFacade.h>

using namespace dia::udd;
using namespace dia;

class MockDriverFacade
   : public DriverFacade
{
public:
   //mock methods
   MOCK_METHOD2( addCommChannel, tDiaResult( UID, CommChannel& ) );
   MOCK_METHOD2( queryCommChannel, tDiaResult( UID, CommChannel * * ) );
   MOCK_METHOD0( getInstanceOfFacadeUDD, DriverFacade * ( ) );
   MOCK_METHOD0( releaseInstanceOfFacadeUDD, void() );
   MOCK_METHOD2( setDriverFacadeFunctionPointers, void (t_DriverFacadeFP, t_voidFP) );
};

MockDriverFacade* mockDriverFacade_p = nullptr;

namespace dia {

namespace udd {

tDiaResult DriverFacade::addCommChannel( UID f_UID, CommChannel& f_Channel )
{
   if( nullptr == mockDriverFacade_p )
   {
      DIA_TR_ERR( "Initialize mockDriverFacade_p" );

      return DIA_E_ERROR;
   }

   return mockDriverFacade_p->addCommChannel( f_UID, f_Channel );
}

tDiaResult DriverFacade::queryCommChannel( UID f_UID, CommChannel** f_pChannel )
{
   if( nullptr == mockDriverFacade_p )
   {
      DIA_TR_ERR( "Initialize mockDriverFacade_p" );

      return DIA_E_ERROR;
   }

   return mockDriverFacade_p->queryCommChannel( f_UID, f_pChannel );
}

DriverFacade* getInstanceOfFacadeUDD()
{
   if( nullptr == mockDriverFacade_p )
   {
      DIA_TR_ERR( "Initialize mockDriverFacade_p" );

      return nullptr;
   }

   return mockDriverFacade_p->getInstanceOfFacadeUDD();
}

void releaseInstanceOfFacadeUDD()
{
   if( nullptr == mockDriverFacade_p )
   {
      DIA_TR_ERR( "Initialize mockDriverFacade_p" );
   }
   mockDriverFacade_p->releaseInstanceOfFacadeUDD();
}

void setDriverFacadeFunctionPointers( t_DriverFacadeFP getInstanceOfFacadeUDD, t_voidFP releaseInstanceOfFacadeUDD )
{
   if( nullptr == mockDriverFacade_p )
   {
      DIA_TR_ERR( "Initialize mockDriverFacade_p" );
   }
   mockDriverFacade_p->setDriverFacadeFunctionPointers( getInstanceOfFacadeUDD, releaseInstanceOfFacadeUDD );
}

} // udd

} // dia

#endif // DIA_PLUGIN_UDD_UTESTS_MOCKS_DIA_MOCK_UDD_DRIVER_FACADE_REAL_MOCK_H_INCLUDED
