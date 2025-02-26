/*!
 * \file
 *
 * \brief      UT for ContextManager
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore_UT
 *
 * \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */

// project headers
#include <dia_ContextManager.h>
#include <dia_error.h>
#include <dia_Logger.h>

// 3rd library headers
#include "gtest/gtest.h"
#include "gmock/gmock.h" // Brings in Google Mock.

// C++ standard library headers

namespace dia {

namespace ukernel {

// the following classes are needed to mock static functions
class EntityIf
{
public:
   virtual ~EntityIf()
   {
   }

   virtual tDiaResult removeFunction()                   = 0;
   virtual std::shared_ptr<Configuration> loadFunction() = 0;
};

class FakeEntity
   : public EntityIf
{
public:
   tDiaResult removeFunction() override
   {
      DIA_TR_SCOPE();

      return DIA_SUCCESS;
   }

   std::shared_ptr<Configuration> loadFunction() override
   {
      DIA_TR_SCOPE();

      std::string const              testConfigurationName { "FakeEntity_TestConfig" };
      std::shared_ptr<Configuration> testConfiguration { std::make_shared<Configuration>( testConfigurationName ) };

      return testConfiguration;
   }
};

class staticFakeEntity
{
public:
   static EntityIf* s_implementation_p;

   static tDiaResult removeFunction()
   {
      if( nullptr != s_implementation_p )
      {
         return s_implementation_p->removeFunction();
      }

      return DIA_FAILED;
   }

   static std::shared_ptr<Configuration> loadFunction()
   {
      if( nullptr != s_implementation_p )
      {
         return s_implementation_p->loadFunction();
      }

      return nullptr;
   }
};

// definition of static member
EntityIf* staticFakeEntity::s_implementation_p;

class MockEntity
   : public EntityIf
{
public:
   // mocks for static functions
   MOCK_METHOD0( removeFunction, tDiaResult() );
   MOCK_METHOD0( loadFunction, std::shared_ptr<Configuration>() );
};

// UT start
class UTContextManager
   : public ::testing::Test
{
protected:
   void SetUp() override;
   void TearDown() override;

   MockEntity m_mockEntity;
};

// ----------------------------------------------------------------------------------------------------------------- //

void UTContextManager::SetUp()
{
   // initialization for static mock functions
   staticFakeEntity::s_implementation_p = &m_mockEntity;

   // use real ContextManager
   setContextManagerFunctionPointers( g_getInstanceOfContextManagerFP, g_releaseInstanceOfContextManagerFP );
}

// ----------------------------------------------------------------------------------------------------------------- //

void UTContextManager::TearDown()
{
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTContextManager, testContextItem )
{
   EXPECT_CALL( m_mockEntity, removeFunction() ).Times( 1 ).WillRepeatedly( testing::Return( DIA_SUCCESS ) );
   ContextItem testObject( "testObject", staticFakeEntity::removeFunction );

   EXPECT_STREQ( "testObject", testObject.getItemName().c_str() );
   EXPECT_EQ( DIA_SUCCESS, testObject.clear() );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTContextManager, testContextConfigurationWithMock )
{
   EXPECT_CALL( m_mockEntity, loadFunction() ).Times( 1 ).WillOnce( testing::Return( nullptr ) );

   ContextConfiguration testObject;

   testObject.setConfigurationLoader( staticFakeEntity::loadFunction );
   EXPECT_EQ( DIA_SUCCESS, testObject.load() );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTContextManager, testContextConfigurationWithFakeEntity )
{
   FakeEntity fakeEntity;

   staticFakeEntity::s_implementation_p = &fakeEntity;

   ContextConfiguration testObject;

   testObject.setConfigurationLoader( staticFakeEntity::loadFunction );

   EXPECT_EQ( nullptr, testObject.getConfiguration() );
   EXPECT_EQ( DIA_SUCCESS, testObject.load() );
   EXPECT_NE( nullptr, testObject.getConfiguration() );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTContextManager, testContextConfiguration_load_loadFunctionIsNullptr )
{
   ContextConfiguration testObject;

   EXPECT_EQ( DIA_FAILED, testObject.load() );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTContextManager, testContext )
{
   std::shared_ptr<ContextConfiguration> contextConfiguration_sp { std::make_shared<ContextConfiguration>() };

   ASSERT_NE( nullptr, contextConfiguration_sp );
   contextConfiguration_sp->setConfigurationLoader( staticFakeEntity::loadFunction );

   ContextItem contextItem( "testContextItem", staticFakeEntity::removeFunction );

   Context testObject( "testContext", contextConfiguration_sp );

   testObject.addContextItem( contextItem );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTContextManager, testContext_config_sp_is_nullptr )
{
   Context testObject( "testContext", nullptr );

   EXPECT_EQ( DIA_FAILED, testObject.load() );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTContextManager, testContext_load_clear )
{
   std::shared_ptr<ContextConfiguration> contextConfiguration_sp { std::make_shared<ContextConfiguration>() };

   ASSERT_NE( nullptr, contextConfiguration_sp );
   contextConfiguration_sp->setConfigurationLoader( staticFakeEntity::loadFunction );

   ContextItem contextItem( "testContextItem", staticFakeEntity::removeFunction );

   Context testObject( "testContext", contextConfiguration_sp );

   testObject.addContextItem( contextItem );

   EXPECT_CALL( m_mockEntity, loadFunction() ).Times( 1 ).WillOnce( testing::Return( nullptr ) );
   EXPECT_EQ( DIA_SUCCESS, testObject.load() );

   EXPECT_CALL( m_mockEntity, removeFunction() ).Times( 1 ).WillRepeatedly( testing::Return( DIA_SUCCESS ) );
   EXPECT_EQ( DIA_SUCCESS, testObject.clear() );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTContextManager, testContext_clearFailed )
{
   std::shared_ptr<ContextConfiguration> contextConfiguration_sp { std::make_shared<ContextConfiguration>() };

   ASSERT_NE( nullptr, contextConfiguration_sp );
   auto myRemoveFunction = []()
                           {
                              return DIA_FAILED;
                           };
   ContextItem contextItem( "testContextItem", myRemoveFunction );
   Context     testObject( "testContext", contextConfiguration_sp );

   testObject.addContextItem( contextItem );
   EXPECT_EQ( DIA_FAILED, testObject.clear() );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTContextManager, testContextManager_createContext )
{
   // preparation
   ContextManager* testObject_p { getInstanceOfContextManager() };

   ASSERT_NE( nullptr, testObject_p );

   ObjectWithUID compareObject( "testContext" );
   UID           ctxtId { 0U };

   EXPECT_EQ( DIA_SUCCESS, testObject_p->createContext( "testContext", staticFakeEntity::loadFunction, staticFakeEntity::removeFunction, ctxtId ) );
   ASSERT_NE( 0U, ctxtId );

   EXPECT_EQ( compareObject.getUID(), ctxtId );

   // cleanup
   releaseInstanceOfContextManager();
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTContextManager, testContextManager_createContext_f_loadFunction_fp_is_nullptr )
{
   // preparation
   ContextManager* testObject_p { getInstanceOfContextManager() };

   ASSERT_NE( nullptr, testObject_p );

   UID ctxtId { 0U };

   EXPECT_EQ( DIA_FAILED, testObject_p->createContext( "testContext", nullptr, staticFakeEntity::removeFunction, ctxtId ) );
   ASSERT_EQ( 0U, ctxtId );

   // cleanup
   releaseInstanceOfContextManager();
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTContextManager, testContextManager_createContext_f_removeFunction_fp_is_nullptr )
{
   // preparation
   ContextManager* testObject_p { getInstanceOfContextManager() };

   ASSERT_NE( nullptr, testObject_p );

   UID ctxtId { 0U };

   EXPECT_EQ( DIA_FAILED, testObject_p->createContext( "testContext", staticFakeEntity::loadFunction, nullptr, ctxtId ) );
   ASSERT_EQ( 0U, ctxtId );

   // cleanup
   releaseInstanceOfContextManager();
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTContextManager, testContextManager_createContext_f_name_is_empty )
{
   // preparation
   ContextManager* testObject_p { getInstanceOfContextManager() };

   ASSERT_NE( nullptr, testObject_p );

   UID ctxtId { 0U };

   EXPECT_EQ( DIA_FAILED, testObject_p->createContext( "", staticFakeEntity::loadFunction, staticFakeEntity::removeFunction, ctxtId ) );
   ASSERT_EQ( 0U, ctxtId );

   // cleanup
   releaseInstanceOfContextManager();
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTContextManager, testContextManager_removeContext_ExistingUid )
{
   // preparation
   ContextManager* testObject_p { getInstanceOfContextManager() };

   ASSERT_NE( nullptr, testObject_p );

   UID ctxtId { 0U };

   EXPECT_EQ( DIA_SUCCESS, testObject_p->createContext( "testContext", staticFakeEntity::loadFunction, staticFakeEntity::removeFunction, ctxtId ) );
   ASSERT_NE( 0U, ctxtId );

   // remove context
   EXPECT_EQ( DIA_SUCCESS, testObject_p->removeContext( ctxtId ) );

   // cleanup
   releaseInstanceOfContextManager();
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTContextManager, testContextManager_removeContext_emptyRepo )
{
   // preparation
   ContextManager* testObject_p { getInstanceOfContextManager() };

   ASSERT_NE( nullptr, testObject_p );

   // remove context
   UID ctxtId { 0U };

   EXPECT_EQ( DIA_FAILED, testObject_p->removeContext( ctxtId ) );

   // cleanup
   releaseInstanceOfContextManager();
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTContextManager, testContextManager_removeContext_NonExistingUid )
{
   // preparation
   ContextManager* testObject_p { getInstanceOfContextManager() };

   ASSERT_NE( nullptr, testObject_p );

   UID ctxtId { 0U };

   EXPECT_EQ( DIA_SUCCESS, testObject_p->createContext( "testContext", staticFakeEntity::loadFunction, staticFakeEntity::removeFunction, ctxtId ) );
   ASSERT_NE( 0U, ctxtId );

   // try to remove a context with a UID which does not exist. The only existing UID is ctxtId. I.e. ctxtId+1 will not exist.
   EXPECT_EQ( DIA_FAILED, testObject_p->removeContext( ctxtId + 1 ) );

   // cleanup
   releaseInstanceOfContextManager();
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTContextManager, testContextManager_queryContext_ExistingUid )
{
   // preparation
   ContextManager* testObject_p { getInstanceOfContextManager() };

   ASSERT_NE( nullptr, testObject_p );

   // generate a context
   UID ctxtId { 0U };

   EXPECT_EQ( DIA_SUCCESS, testObject_p->createContext( "testContext", staticFakeEntity::loadFunction, staticFakeEntity::removeFunction, ctxtId ) );
   ASSERT_NE( 0U, ctxtId );

   // query context
   std::shared_ptr<Context> requestedContext_sp { testObject_p->queryContext( ctxtId ) };

   ASSERT_NE( nullptr, requestedContext_sp );

   // compare the ctxtId
   EXPECT_EQ( ctxtId, requestedContext_sp->getUID() );

   // cleanup
   releaseInstanceOfContextManager();
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTContextManager, testContextManager_queryContext_NonExistingUid )
{
   // preparation
   ContextManager* testObject_p { getInstanceOfContextManager() };

   ASSERT_NE( nullptr, testObject_p );

   // generate a context
   UID ctxtId { 0U };

   EXPECT_EQ( DIA_SUCCESS, testObject_p->createContext( "testContext", staticFakeEntity::loadFunction, staticFakeEntity::removeFunction, ctxtId ) );
   ASSERT_NE( 0U, ctxtId );

   // query context with wrong UID. The only existing UID is ctxtId. I.e. ctxtId+1 will not exist.
   std::shared_ptr<Context> requestedContext_sp { testObject_p->queryContext( ctxtId + 1 ) };

   ASSERT_EQ( nullptr, requestedContext_sp );

   // cleanup
   releaseInstanceOfContextManager();
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTContextManager, testContextManager_factoryMethodInstall )
{
   // preparation
   ContextManager* testObject_p { getInstanceOfContextManager() };

   ASSERT_NE( nullptr, testObject_p );
   ASSERT_EQ( DIA_SUCCESS, testObject_p->setup() );


   // generate a lambda function
   auto myTestLambdaFunction = [](UID f_ctxtId) -> tDiaResult
                               {
                                  DIA_TR_SCOPE();
                                  DIA_TR_LAMBDA_INF( "ctxtId = %u", f_ctxtId );

                                  return DIA_SUCCESS;
                               };

   // register factoryMethodInstall
   EXPECT_EQ( DIA_SUCCESS, testObject_p->registerFactoryMethodInstall( "UTContextManager", myTestLambdaFunction ) );

   // generate a context to get the ctxtId
   UID ctxtId { 0U };

   EXPECT_EQ( DIA_SUCCESS, testObject_p->createContext( "testContext", staticFakeEntity::loadFunction, staticFakeEntity::removeFunction, ctxtId ) );
   ASSERT_NE( 0U, ctxtId );

   // perform factory methods
   EXPECT_EQ( DIA_SUCCESS, testObject_p->install() );
   EXPECT_EQ( DIA_E_NO_ERROR, testObject_p->getErrorStatus() );

   // cleanup
   ASSERT_EQ( DIA_SUCCESS, testObject_p->tearDown() );
   releaseInstanceOfContextManager();
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTContextManager, testContextManager_factoryMethodInstallErrorCase )
{
   // preparation
   ContextManager* testObject_p { getInstanceOfContextManager() };

   ASSERT_NE( nullptr, testObject_p );
   ASSERT_EQ( DIA_SUCCESS, testObject_p->setup() );


   // generate a lambda function
   auto myTestLambdaFunction = [](UID f_ctxtId) -> tDiaResult
                               {
                                  DIA_TR_SCOPE();
                                  DIA_TR_LAMBDA_INF( "ctxtId = %u", f_ctxtId );

                                  return DIA_FAILED;
                               };

   // register factoryMethodInstall
   EXPECT_EQ( DIA_SUCCESS, testObject_p->registerFactoryMethodInstall( "UTContextManager", myTestLambdaFunction ) );

   // generate a context to get the ctxtId
   UID ctxtId { 0U };

   EXPECT_EQ( DIA_SUCCESS, testObject_p->createContext( "testContext", staticFakeEntity::loadFunction, staticFakeEntity::removeFunction, ctxtId ) );
   ASSERT_NE( 0U, ctxtId );

   // perform factory methods
   EXPECT_EQ( DIA_SUCCESS, testObject_p->install() );

   // expect failure
   EXPECT_EQ( DIA_FAILED, testObject_p->getErrorStatus() );

   // cleanup
   ASSERT_EQ( DIA_SUCCESS, testObject_p->tearDown() );
   releaseInstanceOfContextManager();
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTContextManager, testContextManager_factoryMethodActivate )
{
   // preparation
   ContextManager* testObject_p { getInstanceOfContextManager() };

   ASSERT_NE( nullptr, testObject_p );
   ASSERT_EQ( DIA_SUCCESS, testObject_p->setup() );


   // generate a lambda function
   auto myTestLambdaFunction = [](UID f_ctxtId) -> tDiaResult
                               {
                                  DIA_TR_SCOPE();
                                  DIA_TR_LAMBDA_INF( "ctxtId = %u", f_ctxtId );

                                  return DIA_SUCCESS;
                               };

   // register factoryMethod (Activate)
   EXPECT_EQ( DIA_SUCCESS, testObject_p->registerFactoryMethodActivate( "UTContextManager", myTestLambdaFunction ) );

   // generate a context to get the ctxtId
   UID ctxtId { 0U };

   EXPECT_EQ( DIA_SUCCESS, testObject_p->createContext( "testContext", staticFakeEntity::loadFunction, staticFakeEntity::removeFunction, ctxtId ) );
   ASSERT_NE( 0U, ctxtId );

   // perform factory methods
   EXPECT_EQ( DIA_SUCCESS, testObject_p->activate() );
   EXPECT_EQ( DIA_E_NO_ERROR, testObject_p->getErrorStatus() );

   // cleanup
   ASSERT_EQ( DIA_SUCCESS, testObject_p->tearDown() );
   releaseInstanceOfContextManager();
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTContextManager, testContextManager_factoryMethodActivateErrorCase )
{
   // preparation
   ContextManager* testObject_p { getInstanceOfContextManager() };

   ASSERT_NE( nullptr, testObject_p );
   ASSERT_EQ( DIA_SUCCESS, testObject_p->setup() );


   // generate a lambda function
   auto myTestLambdaFunction = [](UID f_ctxtId) -> tDiaResult
                               {
                                  DIA_TR_SCOPE();
                                  DIA_TR_LAMBDA_INF( "ctxtId = %u", f_ctxtId );

                                  return DIA_FAILED;
                               };

   // register factoryMethod (Activate)
   EXPECT_EQ( DIA_SUCCESS, testObject_p->registerFactoryMethodActivate( "UTContextManager", myTestLambdaFunction ) );

   // generate a context to get the ctxtId
   UID ctxtId { 0U };

   EXPECT_EQ( DIA_SUCCESS, testObject_p->createContext( "testContext", staticFakeEntity::loadFunction, staticFakeEntity::removeFunction, ctxtId ) );
   ASSERT_NE( 0U, ctxtId );

   // perform factory methods
   EXPECT_EQ( DIA_SUCCESS, testObject_p->activate() );

   // expect failure
   EXPECT_EQ( DIA_FAILED, testObject_p->getErrorStatus() );

   // cleanup
   ASSERT_EQ( DIA_SUCCESS, testObject_p->tearDown() );
   releaseInstanceOfContextManager();
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTContextManager, testContextManager_factoryMethodDeactivate )
{
   // preparation
   ContextManager* testObject_p { getInstanceOfContextManager() };

   ASSERT_NE( nullptr, testObject_p );
   ASSERT_EQ( DIA_SUCCESS, testObject_p->setup() );


   // generate a lambda function
   auto myTestLambdaFunction = [](UID f_ctxtId) -> tDiaResult
                               {
                                  DIA_TR_SCOPE();
                                  DIA_TR_LAMBDA_INF( "ctxtId = %u", f_ctxtId );

                                  return DIA_SUCCESS;
                               };

   // register factoryMethod (Deactivate)
   EXPECT_EQ( DIA_SUCCESS, testObject_p->registerFactoryMethodDeactivate( "UTContextManager", myTestLambdaFunction ) );

   // generate a context to get the ctxtId
   UID ctxtId { 0U };

   EXPECT_EQ( DIA_SUCCESS, testObject_p->createContext( "testContext", staticFakeEntity::loadFunction, staticFakeEntity::removeFunction, ctxtId ) );
   ASSERT_NE( 0U, ctxtId );

   // perform factory methods
   EXPECT_EQ( DIA_SUCCESS, testObject_p->deactivate() );
   EXPECT_EQ( DIA_E_NO_ERROR, testObject_p->getErrorStatus() );

   // cleanup
   ASSERT_EQ( DIA_SUCCESS, testObject_p->tearDown() );
   releaseInstanceOfContextManager();
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTContextManager, testContextManager_factoryMethodDeactivateErrorCase )
{
   // preparation
   ContextManager* testObject_p { getInstanceOfContextManager() };

   ASSERT_NE( nullptr, testObject_p );
   ASSERT_EQ( DIA_SUCCESS, testObject_p->setup() );


   // generate a lambda function
   auto myTestLambdaFunction = [](UID f_ctxtId) -> tDiaResult
                               {
                                  DIA_TR_SCOPE();
                                  DIA_TR_LAMBDA_INF( "ctxtId = %u", f_ctxtId );

                                  return DIA_FAILED;
                               };

   // register factoryMethod (Deactivate)
   EXPECT_EQ( DIA_SUCCESS, testObject_p->registerFactoryMethodDeactivate( "UTContextManager", myTestLambdaFunction ) );

   // generate a context to get the ctxtId
   UID ctxtId { 0U };

   EXPECT_EQ( DIA_SUCCESS, testObject_p->createContext( "testContext", staticFakeEntity::loadFunction, staticFakeEntity::removeFunction, ctxtId ) );
   ASSERT_NE( 0U, ctxtId );

   // perform factory methods
   EXPECT_EQ( DIA_SUCCESS, testObject_p->deactivate() );

   // expect failure
   EXPECT_EQ( DIA_FAILED, testObject_p->getErrorStatus() );

   // cleanup
   ASSERT_EQ( DIA_SUCCESS, testObject_p->tearDown() );
   releaseInstanceOfContextManager();
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTContextManager, testContextManager_factoryMethodDeinstall )
{
   // preparation
   ContextManager* testObject_p { getInstanceOfContextManager() };

   ASSERT_NE( nullptr, testObject_p );
   ASSERT_EQ( DIA_SUCCESS, testObject_p->setup() );


   // generate a lambda function
   auto myTestLambdaFunction = [](UID f_ctxtId) -> tDiaResult
                               {
                                  DIA_TR_SCOPE();
                                  DIA_TR_LAMBDA_INF( "ctxtId = %u", f_ctxtId );

                                  return DIA_SUCCESS;
                               };

   // register factoryMethod (deinstall)
   EXPECT_EQ( DIA_SUCCESS, testObject_p->registerFactoryMethodDeinstall( "UTContextManager", myTestLambdaFunction ) );

   // generate a context to get the ctxtId
   UID ctxtId { 0U };

   EXPECT_EQ( DIA_SUCCESS, testObject_p->createContext( "testContext", staticFakeEntity::loadFunction, staticFakeEntity::removeFunction, ctxtId ) );
   ASSERT_NE( 0U, ctxtId );

   // perform factory methods
   EXPECT_EQ( DIA_SUCCESS, testObject_p->deinstall() );
   EXPECT_EQ( DIA_E_NO_ERROR, testObject_p->getErrorStatus() );

   // cleanup
   ASSERT_EQ( DIA_SUCCESS, testObject_p->tearDown() );
   releaseInstanceOfContextManager();
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTContextManager, testContextManager_factoryMethodDeinstallErrorCase )
{
   // preparation
   ContextManager* testObject_p { getInstanceOfContextManager() };

   ASSERT_NE( nullptr, testObject_p );
   ASSERT_EQ( DIA_SUCCESS, testObject_p->setup() );


   // generate a lambda function
   auto myTestLambdaFunction = [](UID f_ctxtId) -> tDiaResult
                               {
                                  DIA_TR_SCOPE();
                                  DIA_TR_LAMBDA_INF( "ctxtId = %u", f_ctxtId );

                                  return DIA_FAILED;
                               };

   // register factoryMethod (deinstall)
   EXPECT_EQ( DIA_SUCCESS, testObject_p->registerFactoryMethodDeinstall( "UTContextManager", myTestLambdaFunction ) );

   // generate a context to get the ctxtId
   UID ctxtId { 0U };

   EXPECT_EQ( DIA_SUCCESS, testObject_p->createContext( "testContext", staticFakeEntity::loadFunction, staticFakeEntity::removeFunction, ctxtId ) );
   ASSERT_NE( 0U, ctxtId );

   // perform factory methods
   EXPECT_EQ( DIA_SUCCESS, testObject_p->deinstall() );

   // expect failure
   EXPECT_EQ( DIA_FAILED, testObject_p->getErrorStatus() );

   // cleanup
   ASSERT_EQ( DIA_SUCCESS, testObject_p->tearDown() );
   releaseInstanceOfContextManager();
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTContextManager, testContextManager_performFactoryMethods_factoryMethodNullptr )
{
   class MyMockContextManager
      : public ContextManager
   {
public:
      tDiaResult performFactoryMethods( std::vector<FactoryMethod_t>& f_factoryMethods )
      {
         return ContextManager::performFactoryMethods( f_factoryMethods );
      }
   };

   MyMockContextManager* testObject_p { (MyMockContextManager*) getInstanceOfContextManager() };

   ASSERT_NE( nullptr, testObject_p );

   ObjectWithUID compareObject( "testContext" );
   UID           ctxtId { 0U };

   FactoryMethod_t              nullMethod { 3, nullptr };
   std::vector<FactoryMethod_t> factoryMethods { nullMethod };

   EXPECT_EQ( DIA_SUCCESS, testObject_p->createContext( "testContext", staticFakeEntity::loadFunction, staticFakeEntity::removeFunction, ctxtId ) );
   ASSERT_NE( 0U, ctxtId );

   EXPECT_EQ( compareObject.getUID(), ctxtId );

   testObject_p->vFsmResetErrorCode( nullptr );
   testObject_p->performFactoryMethods( factoryMethods );

   EXPECT_EQ( DIA_SUCCESS, testObject_p->getErrorStatus() );

   // cleanup
   releaseInstanceOfContextManager();
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTContextManager, testContextManager_performFactoryMethods_ContextNullptr )
{
   class MyMockContextManager
      : public ContextManager
   {
public:
      tDiaResult performFactoryMethods( std::vector<FactoryMethod_t>& f_factoryMethods )
      {
         return ContextManager::performFactoryMethods( f_factoryMethods );
      }

      void setContextRepoNullptr()
      {
         // get first element of m_contextRepo and set it to nullptr
         if( !m_contextRepo.empty() )
         {
            m_contextRepo.begin()->second = nullptr;
         }
      }
   };

   MyMockContextManager* testObject_p { (MyMockContextManager*) getInstanceOfContextManager() };

   ASSERT_NE( nullptr, testObject_p );

   ASSERT_EQ( DIA_SUCCESS, testObject_p->setup() );

   // generate a lambda function
   auto myTestLambdaFunction = [](UID f_ctxtId) -> tDiaResult
                               {
                                  DIA_TR_SCOPE();
                                  DIA_TR_LAMBDA_INF( "ctxtId = %u", f_ctxtId );

                                  return DIA_FAILED;
                               };

   ObjectWithUID compareObject( "testContext" );
   UID           ctxtId { 0U };

   FactoryMethod_t              nullMethod { 3, myTestLambdaFunction };
   std::vector<FactoryMethod_t> factoryMethods { nullMethod };

   EXPECT_EQ( DIA_SUCCESS, testObject_p->createContext( "testContext", staticFakeEntity::loadFunction, staticFakeEntity::removeFunction, ctxtId ) );
   ASSERT_NE( 0U, ctxtId );

   EXPECT_EQ( compareObject.getUID(), ctxtId );

   testObject_p->vFsmResetErrorCode( nullptr );
   testObject_p->setContextRepoNullptr();
   testObject_p->performFactoryMethods( factoryMethods );

   EXPECT_EQ( DIA_FAILED, testObject_p->getErrorStatus() );

   // cleanup
   releaseInstanceOfContextManager();
}

} // namespace ukernel

} // namespace dia
