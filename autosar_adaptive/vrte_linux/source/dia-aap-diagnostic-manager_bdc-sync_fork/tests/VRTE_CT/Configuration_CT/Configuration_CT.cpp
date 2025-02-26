//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//! @file Configuration_CT.cpp
//! @copyright 2022 Robert Bosch GmbH. All rights reserved.

#include <dia/vrte/flatcfg/dia_ConfigParserVrteFlatCfg.h>
#include <dia/vrteplugin/rbdiag/udsservices/AraComUdsServiceFactory.h>
#include <dia/vrteplugin/rbdiag/udsservices/ServiceCreator.h>
#include <dia_Configuration.h>
#include <dia_ConfigurationManager.h>
#include <dia_DemExtendedDataCollectionStrategyVRTE.h>
#include <dia_DemSnapshotDataCollectionStrategyVRTE.h>
#include <dia_EngineConfig.h>
#include <gtest/gtest.h>
#include <udd_DriverFacade.h>
#include <dia_DemEventMemoryManager.h>

namespace dia {

namespace dem {

SnapshotDataCollectionStrategyVRTE* getInstanceOfSnapshotDataCollectionStrategyVRTE()
{
   return nullptr;
}

ExtendedDataCollectionStrategyVRTE* getInstanceOfExtendedDataCollectionStrategyVRTE()
{
   return nullptr;
}

} // namespace dem
namespace udd {

DriverFacade* getInstanceOfFacadeUDD()
{
   return nullptr;
}

} // namespace udd

class Configuration_CTFixture
   : public ::testing::Test
{
public:
   void SetUp() override
   {
      m_pConfigurationManager = ukernel::getInstanceOfConfigurationManager();
      ASSERT_NE( nullptr, m_pConfigurationManager );
   }

   void TearDown() override
   {
      ukernel::releaseInstanceOfConfigurationManager();
      m_pConfigurationManager = nullptr;
   }

   std::vector<std::string> m_dcmSessionPath  = { "DCM", "SessionParams" };
   std::vector<std::string> m_dcmCommomProps  = { "DCM", "SessionParams" };
   std::vector<std::string> m_dcmServiceTable = { "DCM", "SessionParams" };
   std::vector<std::string> m_dcmCoreEngine   = { "DCM", "SessionParams" };

   ukernel::ConfigurationManager* m_pConfigurationManager;
};

///@verbatim embed:rst:leading-slashes
///.. test_spec:: Configuration_CT::loadSuccess
///    :id: TS_CT_Configuration_CT_loadSuccess
///    :status: accepted
///    :tests: SC_dia_vrte_flatcfg, SC_dia_vrte_logger, SWS_AUTOSAR_DIAGNOSTICS_EXT_00029, SWS_AUTOSAR_DIAGNOSTICS_EXT_00027
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test the ConfigParserVrteFlatCfg class to check that configurations are properly read from flatcfg and loaded to core config tree.
///    SEQ_dia_vrte_flatcfg_createCoreConfigurationTree and SEQ_dia_vrte_flatcfg_getFlatConfigPointer are tested with this CT.
///
///    Procedure
///    ~~~~~~~~~
///
///    Create an instance of ConfigParserVrteFlatCfg and provide it to ConfigurationManager of core that handles the loading of configurations once its loadConfigurations method is called.
///    ConfigurationManager then calls the parseConfiguration method of ConfigParserVrteFlatCfg to initiate the creation of the core config tree (in memory) from flatcfg.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    It is verified that the call to loadConfigurations method of the ConfigurationManager returns SUCCESS.
///    This means that all the internal handling of loading the configurations to core config tree by ConfigParserVrteFlatCfg has been successful.
///
///    Test Steps
///    ----------
///
///    1. Set the LogLevel to Debug mode to get all the debug prints.
///    2. Create an instance of ConfigParserVrteFlatCfg.
///    3. Add the pointer to the instance of ConfigParserVrteFlatCfg to the ConfigurationParser list handled by ConfigurationManager.
///    4. Call the loadConfigurations method of ConfigurationManager to check if all the configurations are added to core configuration tree.
///    5. Verify that loadConfigurations method has returned DIA_SUCCESS
///@endverbatim
TEST( Configuration_CT, loadSuccess )
{
   ukernel::Logger::setLoggerMode( true );
   ukernel::Logger::setLogLevel( ukernel::LogLevel::Debug );

   //Adding parser for flatbuffers configuration
   auto configParserVrteFlatCfg { std::make_shared<dia::vrte::flatcfg::ConfigParserVrteFlatCfg>( "FlatCfgParser" ) };

   EXPECT_TRUE( ukernel::ConfigurationManager::addConfigurationParser( configParserVrteFlatCfg ) );

   // for Configuration handling
   auto pConfigurationManager = ukernel::getInstanceOfConfigurationManager();

   EXPECT_NE( nullptr, pConfigurationManager );

   EXPECT_EQ( DIA_SUCCESS, pConfigurationManager->loadConfigurations() );
}

} // namespace dia
