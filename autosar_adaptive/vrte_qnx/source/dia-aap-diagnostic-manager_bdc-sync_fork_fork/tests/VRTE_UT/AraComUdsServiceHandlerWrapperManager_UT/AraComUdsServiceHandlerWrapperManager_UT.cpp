//! @copyright 2023 ETAS GmbH. All rights reserved.

#include <dia/vrte/rbdiag/diagnosticservices/AraComUdsServiceHandlerWrapper.h>
#define private   public
#include <dia/vrte/rbdiag/diagnosticservices/AraComUdsServiceHandlerWrapperManager.h>
#undef private

#include <gtest/gtest.h>

namespace {

using dia::vrte::rbdiag::diagnosticservices::AraComUdsServiceHandlerWrapperManager;

}

/// Verify getInstance
TEST( AraComUdsServiceHandlerWrapperManager_UT, getInstance )
{
   auto& araComUdsServiceHandlerWrapperManager1 = AraComUdsServiceHandlerWrapperManager::getInstance();
   auto& araComUdsServiceHandlerWrapperManager2 = AraComUdsServiceHandlerWrapperManager::getInstance();

   // check that both instances are the same
   EXPECT_EQ( &araComUdsServiceHandlerWrapperManager1, &araComUdsServiceHandlerWrapperManager2 );
}

/// Verify getProcessProxy
TEST( AraComUdsServiceHandlerWrapperManager_UT, getProcessProxy )
{
   auto& araComUdsServiceHandlerWrapperManager = AraComUdsServiceHandlerWrapperManager::getInstance();

   araComUdsServiceHandlerWrapperManager.m_processProxies.clear();

   EXPECT_EQ( 0U, araComUdsServiceHandlerWrapperManager.m_processProxies.size() );

   auto processProxy1 = araComUdsServiceHandlerWrapperManager.getProcessProxy( "PROCESS1" );

   EXPECT_EQ( 1U, araComUdsServiceHandlerWrapperManager.m_processProxies.size() );

   auto processProxy = araComUdsServiceHandlerWrapperManager.getProcessProxy( "PROCESS1" );

   EXPECT_EQ( 1U, araComUdsServiceHandlerWrapperManager.m_processProxies.size() );
   EXPECT_EQ( processProxy, processProxy1 );

   auto processProxy2 = araComUdsServiceHandlerWrapperManager.getProcessProxy( "PROCESS2" );

   EXPECT_EQ( 2U, araComUdsServiceHandlerWrapperManager.m_processProxies.size() );
   EXPECT_NE( processProxy1, processProxy2 );
}

/// Verify getProcessProxy weak pointer
/// Test destroying the proxy and then getting the same process again is again creating a fresh proxy.
TEST( AraComUdsServiceHandlerWrapperManager_UT, getProcessProxy_weak_pointer )
{
   auto& araComUdsServiceHandlerWrapperManager = AraComUdsServiceHandlerWrapperManager::getInstance();

   araComUdsServiceHandlerWrapperManager.m_processProxies.clear();
   EXPECT_EQ( 0U, araComUdsServiceHandlerWrapperManager.m_processProxies.size() );

   auto processProxy = araComUdsServiceHandlerWrapperManager.getProcessProxy( "PROCESS" );

   EXPECT_EQ( 1U, araComUdsServiceHandlerWrapperManager.m_processProxies.size() );
   EXPECT_EQ( 1U, araComUdsServiceHandlerWrapperManager.m_processProxies["PROCESS"].use_count() );

   processProxy.reset();
   EXPECT_EQ( 0U, araComUdsServiceHandlerWrapperManager.m_processProxies["PROCESS"].use_count() );

   auto processProxyForSameProcess = araComUdsServiceHandlerWrapperManager.getProcessProxy( "PROCESS" );

   EXPECT_NE( processProxyForSameProcess, processProxy );
}
