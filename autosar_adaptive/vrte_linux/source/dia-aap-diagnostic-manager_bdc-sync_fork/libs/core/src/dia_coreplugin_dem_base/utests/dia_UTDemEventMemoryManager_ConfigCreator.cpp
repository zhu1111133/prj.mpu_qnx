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
 * \copyright  (c) 2020 Robert Bosch GmbH. All rights reserved.
 */

#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include <dia_MockDemEventMemory.h>

#include "dia_UTDemEventMemoryManager_ConfigCreator.h"
#include "dia_ConfigurationManager.h"

namespace dia {

namespace dem {

std::unique_ptr<ukernel::Configuration> UTEventMemoryManagerConfigCreator::getConfiguration_1()
{
   std::string const                       configName { "ROOT_Config1" };
   std::unique_ptr<ukernel::Configuration> configuration { std::make_unique<ukernel::Configuration>( configName ) };

   return configuration;
};

std::unique_ptr<ukernel::Configuration> UTEventMemoryManagerConfigCreator::getConfiguration_2()
{
   std::string const                       configName { "ROOT_Config2" };
   std::unique_ptr<ukernel::Configuration> configuration { std::make_unique<ukernel::Configuration>( configName ) };

   std::unique_ptr<ukernel::ConfigurationItem> configurationItemDEM { std::make_unique<ukernel::ConfigurationItem>( "DEM" ) };

   configuration->addConfigItem( configurationItemDEM );

   return configuration;
}

std::unique_ptr<ukernel::Configuration> UTEventMemoryManagerConfigCreator::getConfiguration_3()
{
   std::string const                       configName { "ROOT_Config3" };
   std::unique_ptr<ukernel::Configuration> configuration { std::make_unique<ukernel::Configuration>( configName ) };

   std::unique_ptr<ukernel::ConfigurationItem> configurationItemDEM { std::make_unique<ukernel::ConfigurationItem>( "DEM" ) };

   // empty memory
   std::unique_ptr<ukernel::ConfigurationItem> configurationItemEventMemoryConfig { std::make_unique<ukernel::ConfigurationItem>(
                                                                                       "EventMemoryConfigurationData" ) };

   configurationItemDEM->addChild( configurationItemEventMemoryConfig );

   configuration->addConfigItem( configurationItemDEM );

   return configuration;
}

std::unique_ptr<ukernel::Configuration> UTEventMemoryManagerConfigCreator::getConfiguration_4()
{
   std::string const                       configName { "ROOT_Config4" };
   std::unique_ptr<ukernel::Configuration> configuration { std::make_unique<ukernel::Configuration>( configName ) };

   std::unique_ptr<ukernel::ConfigurationItem> configurationItemDEM { std::make_unique<ukernel::ConfigurationItem>( "DEM" ) };

   // empty memory
   std::unique_ptr<ukernel::ConfigurationItem> configurationItemEventMemoryConfig { std::make_unique<ukernel::ConfigurationItem>(
                                                                                       "EventMemoryConfigurationData" ) };

   std::unique_ptr<ukernel::ConfigurationItem> configurationItemMemory1 { std::make_unique<ukernel::ConfigurationItem>( "Memory1" ) };

   configurationItemMemory1->setAttributeByID( "MemoryID", std::string( "TestEventMemory" ) );
   configurationItemMemory1->setAttributeByID( "UdsMemoryID", static_cast<uint8_t>( 0x01U ) );
   configurationItemMemory1->setAttributeByID( "ProtocolID", static_cast<uint8_t>( 0x01U ) );
   configurationItemMemory1->setAttributeByID( "StatusAvailabilityMask", static_cast<uint8_t>( 0x7FU ) );
   configurationItemMemory1->setAttributeByID( "FileName", std::string( "/diaglog.log" ) );

   configurationItemEventMemoryConfig->addChild( configurationItemMemory1 );

   configurationItemDEM->addChild( configurationItemEventMemoryConfig );

   configuration->addConfigItem( configurationItemDEM );

   return configuration;
}

std::unique_ptr<ukernel::Configuration> UTEventMemoryManagerConfigCreator::getConfiguration_5()
{
   std::string const                       configName { "ROOT_Config5" };
   std::unique_ptr<ukernel::Configuration> configuration { std::make_unique<ukernel::Configuration>( configName ) };

   std::unique_ptr<ukernel::ConfigurationItem> configurationItemDEM { std::make_unique<ukernel::ConfigurationItem>( "DEM" ) };

   // Records
   std::unique_ptr<ukernel::ConfigurationItem> configurationItemRecordData { std::make_unique<ukernel::ConfigurationItem>( "EventRecordData" ) };

   for( auto const& value : m_MemoryData.m_MockEventRecordDefinitionTable )
   {
      std::unique_ptr<ukernel::ConfigurationItem> tmp_record { std::make_unique<ukernel::ConfigurationItem>( std::to_string( value.getITC() ) ) };
      tmp_record->setAttributeByID( "ITC", value.getITC() );
      tmp_record->setAttributeByID( "DTC", value.getDTC() );
      tmp_record->setAttributeByID( "TripCounterAlgorithm", value.getTripCounterAlgorithm() );
      tmp_record->setAttributeByID( "TripCounter", static_cast<uint8_t>( value.getTripCounterThreshold() ) );
      tmp_record->setAttributeByID( "OperationCycle", value.getOperationCycle() );
      // tmp_record->setAttributeByID( "DebounceStrategy", value.getDebounceStrategy() );

      std::unique_ptr<ukernel::ConfigurationItem> tmp_debounceStrategy { std::make_unique<ukernel::ConfigurationItem>( std::string( "DebounceStrategy" ) ) };

      tmp_debounceStrategy->setAttributeByID( "Type", std::string( "CounterBased" ) );
      tmp_debounceStrategy->setAttributeByID( "CounterFailedThreshold", static_cast<int8_t>( 10 ) );
      tmp_debounceStrategy->setAttributeByID( "CounterPassedThreshold", static_cast<int8_t>( -10 ) );
      tmp_record->addChild( tmp_debounceStrategy );

      configurationItemRecordData->addChild( tmp_record );
   }

   // empty memory
   std::unique_ptr<ukernel::ConfigurationItem> configurationItemEventMemoryConfig { std::make_unique<ukernel::ConfigurationItem>(
                                                                                       "EventMemoryConfigurationData" ) };

   std::unique_ptr<ukernel::ConfigurationItem> configurationItemMemory1 { std::make_unique<ukernel::ConfigurationItem>( "Memory1" ) };

   configurationItemMemory1->setAttributeByID( "MemoryID", std::string( "TestEventMemory" ) );
   configurationItemMemory1->setAttributeByID( "UdsMemoryID", static_cast<uint8_t>( 0x01U ) );
   configurationItemMemory1->setAttributeByID( "ProtocolID", static_cast<uint8_t>( 0x01U ) );
   configurationItemMemory1->setAttributeByID( "StatusAvailabilityMask", static_cast<uint8_t>( 0x7FU ) );
   configurationItemMemory1->setAttributeByID( "FileName", std::string( "/diaglog.log" ) );

   configurationItemMemory1->addChild( configurationItemRecordData );

   configurationItemEventMemoryConfig->addChild( configurationItemMemory1 );

   configurationItemDEM->addChild( configurationItemEventMemoryConfig );

   configuration->addConfigItem( configurationItemDEM );

   return configuration;
}

} // namespace dem

} // namespace dia
