/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore_UT
 *
 * \copyright  (c) 2017-2022 Robert Bosch GmbH. All rights reserved.
 */

#include <limits.h>

#include "dia_MockThreadMonitor.h"
#include <dia_ThreadMonitor.h>


namespace dia {

namespace ukernel {

bool MockThreadMonitor::preventSingletonCreation { false };
bool MockThreadMonitor::useMockSingleton { false };

MockThreadMonitor* MockThreadMonitor::mpInstance { nullptr };

//-----------------------------------------------------------------------------

MockThreadMonitor* MockThreadMonitor::createInstance()
{
   //printf( "MockThreadMonitor::createInstance() \n" );

   ThreadMonitor::mIsShutdown = false;

   return MockThreadMonitor::getInstance();
}

//-----------------------------------------------------------------------------

MockThreadMonitor* MockThreadMonitor::getInstance()
{
   //printf( "MockThreadMonitor::getInstance() \n" );

   if( ThreadMonitor::mIsShutdown )
   {
      //printf( "Shutdown is activated, returning nullptr. \n" );

      return nullptr;
   }

   if( !mpInstance )
   {
      mpInstance = new MockThreadMonitor;
   }

   return mpInstance;
}

//-----------------------------------------------------------------------------

void MockThreadMonitor::deleteInstance()
{
   //printf( "MockThreadMonitor::deleteInstance() \n" );

   if( mpInstance )
   {
      delete mpInstance;
      mpInstance = nullptr;
   }

   ThreadMonitor::mIsShutdown = false;
}

//-----------------------------------------------------------------------------

void MockThreadMonitor::shutdownInstance()
{
   //printf( "MockThreadMonitor::shutdownInstance() \n" );

   ThreadMonitor::mIsShutdown = true;

   MockThreadMonitor::deleteInstance();
}

//-----------------------------------------------------------------------------

ThreadMonitor* UTcreateInstanceOfThreadMonitor()
{
   //printf( "UTcreateInstanceOfThreadMonitor() \n" );

   if( MockThreadMonitor::useMockSingleton )
   {
      return (MockThreadMonitor::preventSingletonCreation) ? nullptr : MockThreadMonitor::createInstance();
   }

   return ThreadMonitor::createInstance();
}

//-----------------------------------------------------------------------------

ThreadMonitor* UTgetInstanceOfThreadMonitor()
{
   //printf( "UTgetInstanceOfThreadMonitor \n" );

   if( MockThreadMonitor::useMockSingleton )
   {
      return (MockThreadMonitor::preventSingletonCreation) ? nullptr : MockThreadMonitor::getInstance();
   }

   return ThreadMonitor::getInstance();
}

//-----------------------------------------------------------------------------

void UTreleaseInstanceOfThreadMonitor()
{
   //printf( "UTreleaseInstanceOfThreadMonitor() \n" );

   ( MockThreadMonitor::useMockSingleton ) ? MockThreadMonitor::deleteInstance() : ThreadMonitor::deleteInstance();
}

//-----------------------------------------------------------------------------

void UTshutdownInstanceOfThreadMonitor()
{
   //printf( "UTshutdownInstanceOfThreadMonitor() \n" );

   ( MockThreadMonitor::useMockSingleton ) ? MockThreadMonitor::shutdownInstance() : ThreadMonitor::shutdownInstance();
}

//-----------------------------------------------------------------------------

#if 0
ThreadMonitor* createInstanceOfThreadMonitor()
{
   //printf( "createInstanceOfThreadMonitor() \n" );

   if( MockThreadMonitor::useMockSingleton )
   {
      return (MockThreadMonitor::preventSingletonCreation) ? 0 : MockThreadMonitor::createInstance();
   }

   return ThreadMonitor::createInstance();
}

//-----------------------------------------------------------------------------

ThreadMonitor* getInstanceOfThreadMonitor()
{
   //printf( "getInstanceOfThreadMonitor() \n" );

   if( MockThreadMonitor::useMockSingleton )
   {
      return (MockThreadMonitor::preventSingletonCreation) ? 0 : MockThreadMonitor::getInstance();
   }

   return ThreadMonitor::getInstance();
}

//-----------------------------------------------------------------------------

void releaseInstanceOfThreadMonitor()
{
   //printf( "releaseInstanceOfThreadMonitor() \n" );

   ( MockThreadMonitor::useMockSingleton ) ? MockThreadMonitor::deleteInstance() : ThreadMonitor::deleteInstance();
}

//-----------------------------------------------------------------------------

void shutdownInstanceOfThreadMonitor()
{
   //printf( "shutdownInstanceOfThreadMonitor() \n" );

   ( MockThreadMonitor::useMockSingleton ) ? MockThreadMonitor::shutdownInstance() : ThreadMonitor::shutdownInstance();
}
#endif

} // namespace ukernel

} // namespace dia
