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
#ifndef DIA_UKERNEL_MOCK_MICROCORE_REAL_MOCK_H
#define DIA_UKERNEL_MOCK_MICROCORE_REAL_MOCK_H

#include "gmock/gmock.h"
#include <dia_MicroCore.h>
#include "dia_MockFactoryRealMock.h"

using namespace dia::ukernel;
using namespace dia;

class MockMicroCore
   : public MicroCore
{
public:
   //mock methods
   MockMicroCore()
      : MicroCore( m_obj )
   {
   }

   MOCK_METHOD0( getInstance, MicroCore * ( ) );
   MOCK_METHOD1( createInstance, MicroCore * ( Factory & f_Factory ) );
   MOCK_METHOD0( deleteInstance, void() );
   MOCK_METHOD1( postEvent, tDiaResult( std::shared_ptr<Event> & ) );
   MOCK_METHOD2( evaluateCommandLineArguments, bool ( int argc, char* argv[] ) );
   MOCK_METHOD0( vThreadEntrypointObject, void() );
   MOCK_METHOD0( join, void() );
   MOCK_METHOD1( handleEvent, tDiaResult( std::shared_ptr<Event> ) );
   MOCK_METHOD0( setup, tDiaResult() );
   MOCK_METHOD0( tearDown, tDiaResult() );
   MOCK_METHOD2( acceptEvent, void ( dia_uCoreFSM::FsmEvent, void* ) );
   MOCK_METHOD1( setAppStateAdapter, tDiaResult( ApplicationStateManagementAdapter* ) );
   MOCK_METHOD0( getInstanceOfMicroCore, MicroCore * ( ) );
   MOCK_METHOD1( createInstanceOfMicroCore, MicroCore * ( Factory & ) );
   MOCK_METHOD0( releaseInstanceOfMicroCore, void() );
   MOCK_METHOD0( getFactory, Factory * ( ) );
   MockFactory m_obj;
};

MockMicroCore* mockMicroCore_p = nullptr;

namespace dia {

namespace ukernel {

MicroCore::MicroCore( Factory& f_Factory )
   : ActiveObject( "MainEventLoop" ),
     EventHandler( "MainEventHandler" ),
     mSyncObj( "MainLK" )
{
   (void) f_Factory;
}

MicroCore::~MicroCore()
{
}

MicroCore* MicroCore::getInstance()
{
   if( nullptr == mockMicroCore_p )
   {
      DIA_TR_ERR( "Initialize mockMicroCore_p" );

      return nullptr;
   }

   return mockMicroCore_p->getInstance();
}

MicroCore* MicroCore::createInstance( Factory& f_Factory )
{
   if( nullptr == mockMicroCore_p )
   {
      DIA_TR_ERR( "Initialize mockMicroCore_p" );

      return nullptr;
   }

   return mockMicroCore_p->createInstance( f_Factory );
}

void MicroCore::deleteInstance()
{
   if( nullptr == mockMicroCore_p )
   {
      DIA_TR_ERR( "Initialize mockMicroCore_p" );
   }
   mockMicroCore_p->deleteInstance();
}

tDiaResult MicroCore::postEvent( std::shared_ptr<Event>& f_pEvent )
{
   if( nullptr == mockMicroCore_p )
   {
      DIA_TR_ERR( "Initialize mockMicroCore_p" );

      return DIA_E_ERROR;
   }

   return mockMicroCore_p->postEvent( f_pEvent );
}

bool MicroCore::evaluateCommandLineArguments( int argc, char* argv[] )
{
   if( nullptr == mockMicroCore_p )
   {
      DIA_TR_ERR( "Initialize mockMicroCore_p" );

      return false;
   }

   return mockMicroCore_p->evaluateCommandLineArguments( argc, argv );
}

void MicroCore::vThreadEntrypointObject()
{
   if( nullptr == mockMicroCore_p )
   {
      DIA_TR_ERR( "Initialize mockMicroCore_p" );
   }
   mockMicroCore_p->vThreadEntrypointObject();
}

void MicroCore::join()
{
   if( nullptr == mockMicroCore_p )
   {
      DIA_TR_ERR( "Initialize mockMicroCore_p" );
   }
   mockMicroCore_p->join();
}

tDiaResult MicroCore::handleEvent( std::shared_ptr<Event> f_pEvent )
{
   if( nullptr == mockMicroCore_p )
   {
      DIA_TR_ERR( "Initialize mockMicroCore_p" );

      return DIA_E_ERROR;
   }

   return mockMicroCore_p->handleEvent( f_pEvent );
}

tDiaResult MicroCore::setup()
{
   if( nullptr == mockMicroCore_p )
   {
      DIA_TR_ERR( "Initialize mockMicroCore_p" );

      return DIA_E_ERROR;
   }

   return mockMicroCore_p->setup();
}

tDiaResult MicroCore::tearDown()
{
   if( nullptr == mockMicroCore_p )
   {
      DIA_TR_ERR( "Initialize mockMicroCore_p" );

      return DIA_E_ERROR;
   }

   return mockMicroCore_p->tearDown();
}

void MicroCore::acceptEvent( dia_uCoreFSM::FsmEvent event, void* pArg )
{
   if( nullptr == mockMicroCore_p )
   {
      DIA_TR_ERR( "Initialize mockMicroCore_p" );
   }
   mockMicroCore_p->acceptEvent( event, pArg );
}

tDiaResult MicroCore::setAppStateAdapter( std::unique_ptr<ApplicationStateManagementAdapter> f_pAdapter )
{
   if( nullptr == mockMicroCore_p )
   {
      DIA_TR_ERR( "Initialize mockMicroCore_p" );

      return DIA_E_ERROR;
   }

   return mockMicroCore_p->setAppStateAdapter( f_pAdapter.get() );
}

MicroCore* getInstanceOfMicroCore()
{
   if( nullptr == mockMicroCore_p )
   {
      DIA_TR_ERR( "Initialize mockMicroCore_p" );

      return nullptr;
   }

   return mockMicroCore_p->getInstanceOfMicroCore();
}

MicroCore* createInstanceOfMicroCore( Factory& f_Factory )
{
   if( nullptr == mockMicroCore_p )
   {
      DIA_TR_ERR( "Initialize mockMicroCore_p" );

      return nullptr;
   }

   return mockMicroCore_p->createInstanceOfMicroCore( f_Factory );
}

void releaseInstanceOfMicroCore()
{
   if( nullptr == mockMicroCore_p )
   {
      DIA_TR_ERR( "Initialize mockMicroCore_p" );
   }
   mockMicroCore_p->releaseInstanceOfMicroCore();
}

Factory* MicroCore::getFactory()
{
   if( nullptr == mockMicroCore_p )
   {
      DIA_TR_ERR( "Initialize mockMicroCore_p" );

      return nullptr;
   }

   return mockMicroCore_p->getFactory();
}

} // ukernel

} // dia

#endif // DIA_UKERNEL_MOCK_MICROCORE_REAL_MOCK_H
