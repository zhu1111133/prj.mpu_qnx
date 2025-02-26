/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_props_UT
 *
 * \copyright  (c) 2019-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
// project headers
#include "dia_CorePluginProperties.h"
#include "dia_ContextManager.h"
#include <dia_MockMicroCore.h>
#include <dia_MockFactory.h>

// 3rd library headers
#include "gtest/gtest.h"
#include "gmock/gmock.h"

// C++ standard library headers
#include <thread>

using namespace ::testing;

namespace dia {

namespace props {

class CorePluginPropertiesTest
   : public CorePluginProperties
{
public:
   CorePluginPropertiesTest()
      : CorePluginProperties( "dia_coreplugin_props_UT" )
   {
   }

   virtual ~CorePluginPropertiesTest()
   {
   }

   tDiaResult factoryMethodInstall( UID f_ctxtId ) override
   {
      return CorePluginProperties::factoryMethodInstall( f_ctxtId );
   }

   tDiaResult factoryMethodActivate( UID f_ctxtId ) override
   {
      return CorePluginProperties::factoryMethodActivate( f_ctxtId );
   }

   tDiaResult factoryMethodDeactivate( UID f_ctxtId ) override
   {
      return CorePluginProperties::factoryMethodDeactivate( f_ctxtId );
   }

   tDiaResult factoryMethodDeinstall( UID f_ctxtId ) override
   {
      return CorePluginProperties::factoryMethodDeinstall( f_ctxtId );
   }
};


class UTCorePluginProperties
   : public ::testing::Test
{
protected:
   void SetUp() override;
   void TearDown() override;

protected:

   std::shared_ptr<CorePluginPropertiesTest> m_testObj_sp;
};

// ----------------------------------------------------------------------------------------------------------------- //

void UTCorePluginProperties::SetUp()
{
   m_testObj_sp = std::make_shared<CorePluginPropertiesTest>();
   ASSERT_NE( nullptr, m_testObj_sp );
}

// ----------------------------------------------------------------------------------------------------------------- //

void UTCorePluginProperties::TearDown()
{
   m_testObj_sp = nullptr;

   // cleanup ContextManager
   ukernel::releaseInstanceOfContextManager();
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTCorePluginProperties, setup )
{
   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->setup() );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTCorePluginProperties, shutdown )
{
   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->shutdown() );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTCorePluginProperties, installWithInvalidMicroCore )
{
   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->install() );
   UID ctxtId { 0U };

   ASSERT_EQ( DIA_E_INVALID_POINTER, m_testObj_sp->factoryMethodInstall( ctxtId ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTCorePluginProperties, installWithValidMicroCore )
{
   dia::ukernel::Factory* factory_p { dia::ukernel::getInstanceOfFactory() };

   ASSERT_NE( nullptr, factory_p );
   dia::ukernel::MicroCore* microCore_p = dia::ukernel::createInstanceOfMicroCore( *factory_p );

   ASSERT_NE( nullptr, microCore_p );

   // uCore needs some time to startup, otherwise a fast shutdown will cause errors
   std::this_thread::sleep_for( std::chrono::milliseconds( 250 ) );

   dia::ukernel::Factory* microCoreFactory_p = microCore_p->getFactory();

   ASSERT_NE( nullptr, microCoreFactory_p );

   //dia::ukernel::createInstanceOfMicroCore( *factory_p );
   auto factoryMethodMakeProperties = [microCoreFactory_p](std::vector<std::string> const&) -> tDiaResult
                                      {
                                         return microCoreFactory_p->makeProperties();
                                      };

   microCoreFactory_p->addFactoryMethod( "makeProperties", factoryMethodMakeProperties );

   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->install() );
   UID ctxtId { 0U };

   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->factoryMethodInstall( ctxtId ) );

   ukernel::releaseInstanceOfMicroCore();
   ukernel::releaseInstanceOfFactory();
   microCore_p = nullptr;
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTCorePluginProperties, installWithValidMicroCore_and_invalidFactoryMethod )
{
   dia::ukernel::Factory* factory_p { dia::ukernel::getInstanceOfFactory() };

   ASSERT_NE( nullptr, factory_p );
   dia::ukernel::MicroCore* microCore_p = dia::ukernel::createInstanceOfMicroCore( *factory_p );

   ASSERT_NE( nullptr, microCore_p );

   // uCore needs some time to startup, otherwise a fast shutdown will cause errors
   std::this_thread::sleep_for( std::chrono::milliseconds( 250 ) );

   dia::ukernel::Factory* microCoreFactory_p = microCore_p->getFactory();

   ASSERT_NE( nullptr, microCoreFactory_p );

   microCoreFactory_p->addFactoryMethod( "makeProperties", nullptr );

   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->install() );
   UID ctxtId { 0U };

   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->factoryMethodInstall( ctxtId ) );

   ukernel::releaseInstanceOfMicroCore();
   ukernel::releaseInstanceOfFactory();
   microCore_p = nullptr;
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTCorePluginProperties, deinstall )
{
   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->deinstall() );
   UID ctxtId { 0U };

   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->factoryMethodDeinstall( ctxtId ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTCorePluginProperties, activate )
{
   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->activate() );
   UID ctxtId { 0U };

   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->factoryMethodActivate( ctxtId ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTCorePluginProperties, deactivate )
{
   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->deactivate() );
   UID ctxtId { 0U };

   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->factoryMethodDeactivate( ctxtId ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

} // namespace props

} // namespace dia
