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
 * \copyright  (c) 2017-2020 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_UCORE_DIA_MOCK_THREAD_MONITOR_H_INCLUDED
#define DIA_UCORE_DIA_MOCK_THREAD_MONITOR_H_INCLUDED

#include "gmock/gmock.h"  // Brings in Google Mock.
#include <dia_ThreadMonitor.h>

namespace dia {

namespace ukernel {

class MockThreadMonitor
   : public ThreadMonitor
{
//   DECL_SINGLETON_CONSTRUCTOR_AND_DESTRUCTOR(MockThreadMonitor);

public:
   static MockThreadMonitor* createInstance( void );
   static MockThreadMonitor* getInstance( void );
   static void deleteInstance( void );
   static void shutdownInstance( void );

   MOCK_METHOD0( setup, tDiaResult() );
   MOCK_METHOD0( shutdown, tDiaResult() );

   MOCK_METHOD1( registerThread, tDiaResult( const char* name ) );
   MOCK_METHOD1( registerThread, tDiaResult( const std::string& name ) );
   MOCK_METHOD2( registerThread, tDiaResult( const std::string& name, const std::string& shortName ) );
   MOCK_METHOD0( unregisterThread, tDiaResult() );
   MOCK_METHOD1( unregisterThread, tDiaResult( const std::string& name ) );

   static bool preventSingletonCreation;
   static bool useMockSingleton;

   tDiaResult mock_setup( void )
   {
      return ThreadMonitor::setup();
   }

   tDiaResult mock_teardown( void )
   {
      return ThreadMonitor::tearDown();
   }

protected:
   MockThreadMonitor( void )
   {
   }

   virtual ~MockThreadMonitor()
   {
   }

protected:
   static MockThreadMonitor* mpInstance;
};

ThreadMonitor* UTcreateInstanceOfThreadMonitor();
ThreadMonitor* UTgetInstanceOfThreadMonitor();
void UTreleaseInstanceOfThreadMonitor();
void UTshutdownInstanceOfThreadMonitor();

} // namespace ukernel

} // namespace dia
#endif // DIA_UCORE_DIA_MOCK_THREAD_MONITOR_H_INCLUDED
