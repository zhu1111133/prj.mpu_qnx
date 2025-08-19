/*!
 * \file
 *
 * \brief      Mock for MicroCore
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore_UT
 *
 * \copyright  (c) 2021-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#ifndef DIA_UKERNEL_MOCK_MICROCORE_H_INCLUDED
#define DIA_UKERNEL_MOCK_MICROCORE_H_INCLUDED

#include "gmock/gmock.h" // Brings in Google Mock.
#include <dia_MicroCore.h>

#include <dia_MockFactory.h>
#include <dia_MockPluginManager.h>
#include <dia_MockThreadMonitor.h>
#include <dia_MockAdapterManager.h>
#include <dia_MockApplicationStateManager.h>
#include <dia_MockConfigurationManager.h>
#include <dia_MockInterfaceManager.h>

namespace dia {

namespace ukernel {

class MockMicroCore
   : public MicroCore
{
public:
   MockMicroCore() = delete;

   MockMicroCore( const MockMicroCore& ) = delete;

   MockMicroCore& operator=( const MockMicroCore& ) = delete;

   MockMicroCore( Factory& f_pFactory )
      : MicroCore( f_pFactory )
   {
   }

   virtual ~MockMicroCore() = default;

   MOCK_METHOD1( postEvent, tDiaResult( std::shared_ptr<Event>& ) );
   MOCK_METHOD0( getFactory, Factory * ( ) );

   static bool preventSingletonCreation;
   static bool useMockSingleton;
};

class MockMicroCoreHelper
{
public:

   void initNecessaryMocks()
   {
      m_prevMockMicroCoreUseMockSingleton = MockMicroCore::useMockSingleton;
      MockMicroCore::useMockSingleton     = true;

      m_prevMockThreadMonitorUseMockSingleton = MockThreadMonitor::useMockSingleton;
      MockThreadMonitor::useMockSingleton     = true;

      m_prevMockInterfaceManagerUseMockSingleton = MockInterfaceManager::useMockSingleton;
      MockInterfaceManager::useMockSingleton     = true;

      m_prevMockAdapterManagerUseMockSingleton = MockAdapterManager::useMockSingleton;
      MockAdapterManager::useMockSingleton     = true;

      m_prevMockApplicationStateManagerUseMockSingleton = MockApplicationStateManager::useMockSingleton;
      MockApplicationStateManager::useMockSingleton     = true;

      m_prevMockConfigurationManagerUseMockSingleton = MockConfigurationManager::useMockSingleton;
      MockConfigurationManager::useMockSingleton     = true;

      m_prevMockPluginManagerUseMockSingleton = MockPluginManager::useMockSingleton;
      MockPluginManager::useMockSingleton     = true;
   }

   void restoreNecessaryMocks()
   {
      MockMicroCore::useMockSingleton        = m_prevMockMicroCoreUseMockSingleton;
      MockThreadMonitor::useMockSingleton    = m_prevMockThreadMonitorUseMockSingleton;
      MockInterfaceManager::useMockSingleton = m_prevMockInterfaceManagerUseMockSingleton;

      MockAdapterManager::useMockSingleton          = m_prevMockAdapterManagerUseMockSingleton;
      MockApplicationStateManager::useMockSingleton = m_prevMockApplicationStateManagerUseMockSingleton;
      MockConfigurationManager::useMockSingleton    = m_prevMockConfigurationManagerUseMockSingleton;
      MockPluginManager::useMockSingleton           = m_prevMockPluginManagerUseMockSingleton;
   }

   void initExpectCalls()
   {
      // ApplicationStateManager-Mock
      MockApplicationStateManager* mockApplicationStateManager_p { static_cast<MockApplicationStateManager*>( getInstanceOfApplicationStateManager() ) };

      EXPECT_CALL( *mockApplicationStateManager_p, start() ).WillRepeatedly( Return() );

      EXPECT_CALL( *mockApplicationStateManager_p, setAdapter( An<std::unique_ptr<ApplicationStateManagementAdapter>>() ) ).WillRepeatedly( Return( DIA_SUCCESS ) );

      // ThreadMonitor-Mock
      MockThreadMonitor* mockThreadMonitor_p { (MockThreadMonitor*) getInstanceOfThreadMonitor() };

      ASSERT_NE( nullptr, mockThreadMonitor_p );
      EXPECT_CALL( *mockThreadMonitor_p, registerThread( An<const std::string&>() ) ).WillRepeatedly( Return( DIA_SUCCESS ) );

      // Factory-Mock
      MockFactory* mockFactory_p = (ukernel::MockFactory*) getInstanceOfFactory();

      ASSERT_NE( nullptr, mockFactory_p );
      EXPECT_CALL( *mockFactory_p, makeConfigurations() ).WillRepeatedly( Return( DIA_SUCCESS ) );
      EXPECT_CALL( *mockFactory_p, makeAdapters() ).WillRepeatedly( Return( DIA_SUCCESS ) );
      EXPECT_CALL( *mockFactory_p, makePlugins() ).WillRepeatedly( Return( DIA_SUCCESS ) );
      EXPECT_CALL( *mockFactory_p, makeEvents() ).WillRepeatedly( Return( DIA_SUCCESS ) );
      EXPECT_CALL( *mockFactory_p, makeServiceHandlers() ).WillRepeatedly( Return( DIA_SUCCESS ) );

      // AdapterManagerMock
      MockAdapterManager* mockAdapterManager_p { (MockAdapterManager*) getInstanceOfAdapterManager() };

      ASSERT_NE( nullptr, mockAdapterManager_p );
      EXPECT_CALL( *mockAdapterManager_p, addAdapters( An<std::list<std::shared_ptr<Adapter>> const&>() ) ).WillRepeatedly( Return( DIA_SUCCESS ) );
      EXPECT_CALL( *mockAdapterManager_p, installAdapters() ).WillRepeatedly( Return( DIA_SUCCESS ) );

      // PluginManager-Mock
      MockPluginManager* mockPluginManager_p { (MockPluginManager*) getInstanceOfPluginManager() };

      ASSERT_NE( nullptr, mockPluginManager_p );
      EXPECT_CALL( *mockPluginManager_p, addPlugins( An<std::list<std::shared_ptr<Plugin>> const&>() ) ).WillRepeatedly( Return( DIA_SUCCESS ) );
      EXPECT_CALL( *mockPluginManager_p, addNewRegisteredPlugins() ).WillRepeatedly( Return( DIA_SUCCESS ) );
      EXPECT_CALL( *mockPluginManager_p, setupPlugins() ).WillRepeatedly( Return( DIA_SUCCESS ) );
      EXPECT_CALL( *mockPluginManager_p, installPlugins() ).WillRepeatedly( Return( DIA_SUCCESS ) );
      EXPECT_CALL( *mockPluginManager_p, activatePlugins() ).WillRepeatedly( Return( DIA_SUCCESS ) );
   }

   void cleanupExpectCalls()
   {
      releaseInstanceOfPluginManager();
      releaseInstanceOfAdapterManager();
      releaseInstanceOfFactory();
      releaseInstanceOfThreadMonitor();
      releaseInstanceOfApplicationStateManager();
   }

private:
   bool m_prevMockMicroCoreUseMockSingleton { false };
   bool m_prevMockThreadMonitorUseMockSingleton { false };
   bool m_prevMockInterfaceManagerUseMockSingleton { false };
   bool m_prevMockAdapterManagerUseMockSingleton { false };
   bool m_prevMockApplicationStateManagerUseMockSingleton { false };
   bool m_prevMockConfigurationManagerUseMockSingleton { false };
   bool m_prevMockPluginManagerUseMockSingleton { false };
};

extern MicroCore* UTcreateInstanceOfMicroCore( Factory& );
extern MicroCore* UTgetInstanceOfMicroCore();
extern void UTreleaseInstanceOfMicroCore();

extern MicroCore* UTgetInstanceOfMicroCoreNullptr();

} // namespace ukernel

} // namespace dia

#endif // DIA_UKERNEL_MOCK_MICROCORE_H_INCLUDED
