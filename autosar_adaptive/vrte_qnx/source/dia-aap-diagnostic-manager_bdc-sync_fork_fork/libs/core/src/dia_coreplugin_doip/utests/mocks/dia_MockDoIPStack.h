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
#ifndef DIA_COREPLUGIN_DOIP_UTESTS_MOCKS_DOIP_STACK_H_
#define DIA_COREPLUGIN_DOIP_UTESTS_MOCKS_DOIP_STACK_H_

#include "gmock/gmock.h"
#include "dia_DoIPStack.h"

using namespace dia::doip;
using namespace dia;

class MockDoIPStack;

MockDoIPStack* mockDoIPStack_p = nullptr;

class MockDoIPStack
   : public DoIPStack
{
public:
   MockDoIPStack()
   {
   }

   ~MockDoIPStack()
   {
   }

   //mock methods
   MOCK_METHOD1( mock_setup, tDiaResult( DoIPCfg const& ) );
   tDiaResult setup( DoIPCfg const& f_Cfg )
   {
      if( nullptr == mockDoIPStack_p )
      {
         DIA_TR_ERR( "Initialize mockDoIPStack_p" );

         return DIA_E_ERROR;
      }

      return mockDoIPStack_p->mock_setup( f_Cfg );
   }

   MOCK_METHOD1( mock_setup1, tDiaResult( DoIPConfig const& ) );
   tDiaResult setup( DoIPConfig const& f_Cfg )
   {
      if( nullptr == mockDoIPStack_p )
      {
         DIA_TR_ERR( "Initialize mockDoIPStack_p" );

         return DIA_E_ERROR;
      }

      return mockDoIPStack_p->mock_setup1( f_Cfg );
   }

   MOCK_METHOD0( mock_shutdown, tDiaResult() );
   tDiaResult shutdown()
   {
      if( nullptr == mockDoIPStack_p )
      {
         DIA_TR_ERR( "Initialize mockDoIPStack_p" );

         return DIA_E_ERROR;
      }

      return mockDoIPStack_p->mock_shutdown();
   }

   MOCK_METHOD0( mock_install, tDiaResult() );
   tDiaResult install()
   {
      if( nullptr == mockDoIPStack_p )
      {
         DIA_TR_ERR( "Initialize mockDoIPStack_p" );

         return DIA_E_ERROR;
      }

      return mockDoIPStack_p->mock_install();
   }

   MOCK_METHOD0( mock_deinstall, tDiaResult() );
   tDiaResult deinstall()
   {
      if( nullptr == mockDoIPStack_p )
      {
         DIA_TR_ERR( "Initialize mockDoIPStack_p" );

         return DIA_E_ERROR;
      }

      return mockDoIPStack_p->deinstall();
   }

   MOCK_METHOD0( mock_activate, tDiaResult() );
   tDiaResult activate()
   {
      if( nullptr == mockDoIPStack_p )
      {
         DIA_TR_ERR( "Initialize mockDoIPStack_p" );

         return DIA_E_ERROR;
      }

      return mockDoIPStack_p->mock_activate();
   }

   MOCK_METHOD0( mock_deactivate, tDiaResult() );
   tDiaResult deactivate()
   {
      if( nullptr == mockDoIPStack_p )
      {
         DIA_TR_ERR( "Initialize mockDoIPStack_p" );

         return DIA_E_ERROR;
      }

      return mockDoIPStack_p->mock_deactivate();
   }
};

#endif // DIA_COREPLUGIN_DOIP_UTESTS_MOCKS_DOIP_STACK_H_
