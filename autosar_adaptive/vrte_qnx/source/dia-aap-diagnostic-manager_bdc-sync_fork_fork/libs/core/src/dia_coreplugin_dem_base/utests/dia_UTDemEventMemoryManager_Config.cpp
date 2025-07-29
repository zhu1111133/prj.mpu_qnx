/*!
 * \file
 *
 * \brief
 *
 * \details    Contains Example Configurations for class dia::dem::EventMemoryManager
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_dem_base_UT
 *
 * \copyright  (c) 2020-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */

#include "gtest/gtest.h"
#include "gmock/gmock.h"

// #include <dia_MockDemEventMemory.h>
#include <dia_MockDemEventMemoryManager.h>
// #include "dia_MockPropertyManager.h"

#include "dia_UTDemEventMemoryManager_ConfigCreator.h"
#include "dia_ConfigurationManager.h"

namespace dia {

namespace dem {

class UTDemEventMemoryManagerConfig
   : public ::testing::Test
{
public:
   UTDemEventMemoryManagerConfig()
   {
   }

protected:
   void SetUp() override;
   void TearDown() override;

protected:
   EventMemoryManager* mTestObj = nullptr;
   // std::shared_ptr<MockDemEventMemory> mMockEventMemory;

   // std::unique_ptr<MockDemEventMemoryConfiguration> mpConfig;

   // props::MockPropertyManager* mpPropertyManager = nullptr;

   ukernel::ConfigurationManager*    mpConfigurationMgr;
   UTEventMemoryManagerConfigCreator mpConfigCreator;
};

void UTDemEventMemoryManagerConfig::SetUp()
{
   mpConfigurationMgr = ukernel::getInstanceOfConfigurationManager();
}

void UTDemEventMemoryManagerConfig::TearDown()
{
   ukernel::releaseInstanceOfConfigurationManager();
   mpConfigurationMgr = nullptr;
}

TEST_F( UTDemEventMemoryManagerConfig, readConfig_0 )
{
   MockDemEventMemoryManager::useMockSingleton = true;

   mTestObj = getInstanceOfEventMemoryManager();

   std::vector<std::string> pathStr { "" };

   ASSERT_EQ( DIA_E_NOT_FOUND, mTestObj->readConfig( pathStr ) );

   releaseInstanceOfEventMemoryManager();
   MockDemEventMemoryManager::useMockSingleton = false;
   mTestObj                                    = nullptr;
}

TEST_F( UTDemEventMemoryManagerConfig, readConfig_1 )
{
   MockDemEventMemoryManager::useMockSingleton = true;
   std::unique_ptr<ukernel::Configuration> pConfig1 = mpConfigCreator.getConfiguration_1();

   mpConfigurationMgr->addConfiguration( "Conf1", std::move( pConfig1 ) );

   mTestObj = getInstanceOfEventMemoryManager();

   std::vector<std::string> pathStr { "DEM" };

   ASSERT_EQ( DIA_E_NOT_FOUND, mTestObj->readConfig( pathStr ) );

   releaseInstanceOfEventMemoryManager();
   MockDemEventMemoryManager::useMockSingleton = false;
   mTestObj                                    = nullptr;
}

TEST_F( UTDemEventMemoryManagerConfig, readConfig_2 )
{
   mTestObj = getInstanceOfEventMemoryManager();
   std::unique_ptr<ukernel::Configuration> pConfig2 = mpConfigCreator.getConfiguration_2();

   mpConfigurationMgr->addConfiguration( "Conf2", std::move( pConfig2 ) );

   std::vector<std::string> pathStr { "DEM" };

   ASSERT_EQ( DIA_E_NOT_FOUND, mTestObj->readConfig( pathStr ) );

   releaseInstanceOfEventMemoryManager();
   mTestObj = nullptr;
}

TEST_F( UTDemEventMemoryManagerConfig, readConfig_3 )
{
   mTestObj = getInstanceOfEventMemoryManager();
   std::unique_ptr<ukernel::Configuration> pConfig3 = mpConfigCreator.getConfiguration_3();

   mpConfigurationMgr->addConfiguration( "Conf3", std::move( pConfig3 ) );

   std::vector<std::string> pathStr { "DEM" };

   ASSERT_EQ( DIA_SUCCESS, mTestObj->readConfig( pathStr ) );

   releaseInstanceOfEventMemoryManager();
   mTestObj = nullptr;
}

TEST_F( UTDemEventMemoryManagerConfig, readConfig_4 )
{
   mTestObj = getInstanceOfEventMemoryManager();
   std::unique_ptr<ukernel::Configuration> pConfig4 = mpConfigCreator.getConfiguration_4();

   mpConfigurationMgr->addConfiguration( "Conf4", std::move( pConfig4 ) );

   std::vector<std::string> pathStr { "DEM" };

   ASSERT_EQ( DIA_SUCCESS, mTestObj->readConfig( pathStr ) );

   releaseInstanceOfEventMemoryManager();
   mTestObj = nullptr;
}

TEST_F( UTDemEventMemoryManagerConfig, readConfig_5 )
{
   mTestObj = getInstanceOfEventMemoryManager();
   std::unique_ptr<ukernel::Configuration> pConfig5 = mpConfigCreator.getConfiguration_5();

   mpConfigurationMgr->addConfiguration( "Conf5", std::move( pConfig5 ) );

   std::vector<std::string> pathStr { "DEM" };

   ASSERT_EQ( DIA_SUCCESS, mTestObj->readConfig( pathStr ) );

   releaseInstanceOfEventMemoryManager();
   mTestObj = nullptr;
}

TEST_F( UTDemEventMemoryManagerConfig, readConfig_6 )
{
   mTestObj = getInstanceOfEventMemoryManager();
   std::unique_ptr<ukernel::Configuration> config6_up { mpConfigCreator.getConfiguration_6() };

   mpConfigurationMgr->addConfiguration( "Conf6", std::move( config6_up ) );

   std::vector<std::string> pathStr { "DEM" };

   ASSERT_EQ( DIA_SUCCESS, mTestObj->readConfig( pathStr ) );

   releaseInstanceOfEventMemoryManager();
   mTestObj = nullptr;
}

TEST_F( UTDemEventMemoryManagerConfig, readDebounceStrategy )
{
   mTestObj = getInstanceOfEventMemoryManager();

   std::shared_ptr<DebounceStrategy> debounceStrategy { nullptr };

   ASSERT_EQ( DIA_E_INVALID_POINTER, mTestObj->readDebounceStrategy( nullptr, debounceStrategy ) );

   releaseInstanceOfEventMemoryManager();
   mTestObj = nullptr;
}

} // namespace dem

} // namespace dia
