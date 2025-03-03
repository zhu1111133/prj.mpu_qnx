//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#include <gtest/gtest.h>
#include <gmock/gmock.h>

using ::testing::_;
using ::testing::Test;

#include <dia_DemOperationCycleManager.h>
#define private   public
#include <dia/vrteplugin/rbdiag/eventmanagement/CRbDiagOperationCycleSkeleton.h>
#undef private

bool glb_returnInstanceOfOpCycMngr { false };
dia::dem::DemOperationCycleManager* dia::dem::DemOperationCycleManager::mpInstance = nullptr;
dia::dem::DemOperationCycleManager* dia::dem::getInstanceOfDemOperationCycleManager()
{
   if( glb_returnInstanceOfOpCycMngr )
   {
      return dia::dem::DemOperationCycleManager::getInstance();
   }
   else
   {
      return nullptr;
   }
}

void dia::dem::releaseInstanceOfDemOperationCycleManager()
{
   return dia::dem::DemOperationCycleManager::deleteInstance();
}

namespace dia {

namespace vrteplugin {

namespace rbdiag {

namespace eventmanagement {

class CRbDiagOperationCycleSkeleton_UT
   : public Test
{
public:
   virtual ~CRbDiagOperationCycleSkeleton_UT()
   {
   }

protected:
   virtual void SetUp()
   {
      std::string opCycName { "id" };
      dia::UID    uid { 0 };

      // aquire DemOperationCycleManager
      glb_returnInstanceOfOpCycMngr = true;
      demOpCycMgr                   = dia::dem::getInstanceOfDemOperationCycleManager();

      opCycSkeleton = new CRbDiagOperationCycleSkeleton( uid, opCycName );
      ASSERT_NE( nullptr, opCycSkeleton );
   }

   virtual void TearDown()
   {
      dia::dem::releaseInstanceOfDemOperationCycleManager();

      delete opCycSkeleton;
   }

   CRbDiagOperationCycleSkeleton*      opCycSkeleton;
   dia::dem::DemOperationCycleManager* demOpCycMgr;
};

/// Description:
///    Call constructor on this Plugin.
///
/// Expected result:
///    CRbDiagOperationCycleSkeleton class members are properly initialized.
TEST_F( CRbDiagOperationCycleSkeleton_UT, CRbDiagOperationCycleSkeleton_UT_constructor )
{
   // constructor is called
   ASSERT_EQ( 0, opCycSkeleton->m_uid );
   ASSERT_EQ( "id", opCycSkeleton->m_operationCycleName );
}

/// Description:
///    Call onOperationStateChange on this Pluginwhen m_statePromise is valid
///
/// Expected result:
///    future.is_ready() is true.
///    future.get() is kStart.
TEST_F( CRbDiagOperationCycleSkeleton_UT, CRbDiagOperationCycleSkeleton_UT_onOperationStateChange_statePromiseIsNotNull )
{
   OperationCycleStateKeyType state { OperationCycleStateKeyType::kStart };

   opCycSkeleton->m_statePromise = std::make_unique<ara::core::Promise<OperationCycleStateKeyType>>();
   auto future { opCycSkeleton->m_statePromise->get_future() };

   ASSERT_FALSE( future.is_ready() );

   // call onOperationStateChange
   opCycSkeleton->onOperationStateChange( state );

   ASSERT_TRUE( future.is_ready() );
   ASSERT_EQ( OperationCycleStateKeyType::kStart, future.get() );
}

/// Description:
///    Call onOperationStateChange on this Pluginwhen m_statePromise is not valid
///
/// Expected result:
///    m_state.Update() is called.
TEST_F( CRbDiagOperationCycleSkeleton_UT, CRbDiagOperationCycleSkeleton_UT_onOperationStateChange_statePromiseIsNull )
{
   OperationCycleStateKeyType state { OperationCycleStateKeyType::kStart };

   ASSERT_EQ( nullptr, opCycSkeleton->m_statePromise );
   EXPECT_CALL( opCycSkeleton->m_state, Update( _ ) ).Times( 1 );

   // call onOperationStateChange
   opCycSkeleton->onOperationStateChange( state );
}

/// Description:
///    Call setHandler on this Plugin with KStart and DemOperationCycleManager is available
///
/// Expected result:
///    m_pDemOpCycMgr->operationCycleStart() is called.
///    future.is_ready() is false.
///    m_statePromise is not nullptr.
TEST_F( CRbDiagOperationCycleSkeleton_UT, CRbDiagOperationCycleSkeleton_UT_setHandler_KStart_DemOperationCycleManagerIsAvailable )
{
   OperationCycleStateKeyType state { OperationCycleStateKeyType::kStart };

   EXPECT_CALL( *demOpCycMgr, operationCycleStart( 0, dem::Notify::Start ) ).Times( 1 );

   // call setHandler
   auto future { opCycSkeleton->setHandler( state ) };

   ASSERT_FALSE( future.is_ready() );
   ASSERT_NE( nullptr, opCycSkeleton->m_statePromise );
}

/// Description:
///    Call setHandler on this Plugin with KStart and DemOperationCycleManager is not available
///
/// Expected result:
///    m_pDemOpCycMgr->operationCycleStart() is not called.
///    future.is_ready() is true.
///    future.get() is kStart.
///    m_statePromise is nullptr.
TEST_F( CRbDiagOperationCycleSkeleton_UT, CRbDiagOperationCycleSkeleton_UT_setHandler_KStart_DemOperationCycleManagerIsNotAvailable )
{
   dem::DemOperationCycleManager* pDemOpCycMgr { opCycSkeleton->m_pDemOpCycMgr };

   opCycSkeleton->m_pDemOpCycMgr = nullptr;

   OperationCycleStateKeyType state { OperationCycleStateKeyType::kStart };

   EXPECT_CALL( *demOpCycMgr, operationCycleStart( _, _ ) ).Times( 0 );

   // call setHandler
   auto future { opCycSkeleton->setHandler( state ) };

   ASSERT_TRUE( future.is_ready() );
   ASSERT_EQ( OperationCycleStateKeyType::kStart, future.get() );
   ASSERT_EQ( nullptr, opCycSkeleton->m_statePromise );

   opCycSkeleton->m_pDemOpCycMgr = pDemOpCycMgr;
}

/// Description:
///    Call setHandler on this Plugin with KEnd and DemOperationCycleManager is available
///
/// Expected result:
///    m_pDemOpCycMgr->operationCycleStart() is not called.
///    future.is_ready() is true.
///    future.get() is kEnd.
///    m_statePromise is nullptr.
TEST_F( CRbDiagOperationCycleSkeleton_UT, CRbDiagOperationCycleSkeleton_UT_setHandler_KEnd_DemOperationCycleManagerIsAvailable )
{
   OperationCycleStateKeyType state { OperationCycleStateKeyType::kEnd };

   EXPECT_CALL( *demOpCycMgr, operationCycleStart( _, _ ) ).Times( 0 );

   // call setHandler
   auto future { opCycSkeleton->setHandler( state ) };

   ASSERT_TRUE( future.is_ready() );
   ASSERT_EQ( OperationCycleStateKeyType::kEnd, future.get() );
   ASSERT_EQ( nullptr, opCycSkeleton->m_statePromise );
}

/// Description:
///    Call getOperationCycleName on this Plugin
///
/// Expected result:
///    Return OperationCycle name.
TEST_F( CRbDiagOperationCycleSkeleton_UT, CRbDiagOperationCycleSkeleton_UT_getOperationCycleName )
{
   // call getOperationCycleName
   auto opCycName { opCycSkeleton->getOperationCycleName() };

   EXPECT_STREQ( "id", opCycName.c_str() );
}

} // namespace eventmanagement

} // namespace rbdiag

} // namespace vrteplugin

} // namespace dia
