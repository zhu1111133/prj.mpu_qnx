//! @copyright 2018-2024 Robert Bosch and ETAS GmbH. All rights reserved.

#include "EventTestAppData_generated.h"
#include <DemTestAppGeneric.h>
#include <fstream>
#include <iostream>

namespace ara {

namespace diag {

namespace test {

std::shared_ptr<DemTestAppOperationCycle> DemTestAppOperationCycle::m_Instance { nullptr };
std::shared_ptr<DemTestAppMonitor>        DemTestAppMonitor::m_Instance { nullptr };
std::shared_ptr<DemTestAppDTCInformation> DemTestAppDTCInformation::m_Instance { nullptr };
std::shared_ptr<DemTestAppEvent>          DemTestAppEvent::m_Instance { nullptr };
std::shared_ptr<DemTestAppCondition>      DemTestAppCondition::m_Instance { nullptr };

void DemTestAppGeneric::setupServiceInterfacewrappers()
{
   // OperationCycle setting
   std::shared_ptr<DemTestAppOperationCycle> ocWrapper = DemTestAppOperationCycle::getInstanceOfDemTestAppOperationCycle();

   for( uint8_t i = 0u; i < m_OcInstIdList.size(); i++ )
   {
      auto instance = ara::core::InstanceSpecifier( m_OcInstIdList[i].instanceId );
      auto opcycle  = std::make_unique<ara::diag::OperationCycle>( instance );

      if( m_OcInstIdList[i].testAppId == 14 )
      {
         opcycle->SetNotifier( onOperationCycleChange14 );
      }
      else if( m_OcInstIdList[i].testAppId == 18 )
      {
         opcycle->SetNotifier( onOperationCycleChange18 );
      }
      else
      {
         // do nothing
      }

      ocWrapper->m_MapOperationCycle.insert(
         std::pair<ocAppIdtype, std::unique_ptr<ara::diag::OperationCycle>>( m_OcInstIdList[i].testAppId, std::move( opcycle ) ) );

      std::cout << "Create OperationCycle Instance " << m_OcInstIdList[i].instanceId.c_str() << std::endl;
   }

   // Monitor setting
   std::shared_ptr<DemTestAppMonitor> monitorWrapper = DemTestAppMonitor::getInstance();

   for( uint8_t i = 0u; i < m_MonitorInstSpecifierList.size(); i++ )
   {
      auto monitor = std::make_unique<MonitorApp>( m_MonitorInstSpecifierList[i].instanceSpecifier );
      monitorWrapper->m_monitors.push_back( std::move( monitor ) );
      std::cout << "Create Monitor Instance " << m_MonitorInstSpecifierList[i].instanceSpecifier.c_str() << std::endl;
   }

   for( uint8_t i = 0u; i < m_MonitorInstIdCounterBasedList.size(); i++ )
   {
      auto monitor_up = std::make_unique<MonitorApp>( m_MonitorInstIdCounterBasedList[i].instanceSpecifier, m_MonitorInstIdCounterBasedList[i].counterBasedDebouncing );
      monitorWrapper->m_monitors.push_back( std::move( monitor_up ) );
      std::cout << "Create Monitor Instance with counter based algorithm " << m_MonitorInstIdCounterBasedList[i].instanceSpecifier.c_str() << std::endl;
   }

   // DtcInformation setting
   std::shared_ptr<DemTestAppDTCInformation> dtcInformationWrapper = DemTestAppDTCInformation::getInstanceOfDemTestAppDTCInformation();

   for( uint8_t i = 0u; i < m_DtcInstIdList.size(); i++ )
   {
      auto instance       = ara::core::InstanceSpecifier( m_DtcInstIdList[i].instanceId );
      auto dtcInformation = std::make_shared<ara::diag::DTCInformation>( instance );

      dtcInformation->SetDTCStatusChangedNotifier( onDTCStatusChange );
      dtcInformationWrapper->m_DtcStatus.wasDTCStatusChangedNotifierCalled = false;
      dtcInformationWrapper->m_MapDtcInformation.insert(
         std::pair<dtcAppIdtype, std::shared_ptr<ara::diag::DTCInformation>>( m_DtcInstIdList[i].testAppId, std::move( dtcInformation ) ) );

      std::cout << "Create DTCInformation Instance " << m_DtcInstIdList[i].instanceId.c_str() << std::endl;
   }

   // Diagevent setting
   std::shared_ptr<DemTestAppEvent> eventWrapper = DemTestAppEvent::getInstanceOfDemTestAppEvent();

   for( uint8_t i = 0u; i < m_EventInstIdList.size(); i++ )
   {
      auto instance = ara::core::InstanceSpecifier( m_EventInstIdList[i].instanceId );
      auto Event    = std::make_shared<ara::diag::Event>( instance );

      Event->SetEventStatusChangedNotifier( onEventStatusChange );

      eventWrapper->m_EventStatus.wasEventStatusChangedNotifierCalled = false;
      eventWrapper->m_MapEventInformation.insert(
         std::pair<eventAppIdtype, std::shared_ptr<ara::diag::Event>>( m_EventInstIdList[i].testAppId, std::move( Event ) ) );

      std::cout << "Create Event Instance " << m_EventInstIdList[i].instanceId.c_str() << std::endl;
   }

   //DiagCondition setting
   std::shared_ptr<DemTestAppCondition> condWrapper = DemTestAppCondition::getInstanceOfDemTestAppCondition();

   for( uint8_t i = 0u; i < m_CondInstIdList.size(); i++ )
   {
      auto instance  = ara::core::InstanceSpecifier( m_CondInstIdList[i].instanceId );
      auto Condition = std::make_unique<ara::diag::Condition>( instance );

      condWrapper->m_ConditionsMap.insert(
         std::pair<condAppIdType, std::unique_ptr<ara::diag::Condition>>( m_CondInstIdList[i].testAppId, std::move( Condition ) ) );

      std::cout << "Create Condition Instance " << m_CondInstIdList[i].instanceId.c_str() << std::endl;
   }
}

void DemTestAppGeneric::deleteServiceInterfacewrappers()
{
   DemTestAppOperationCycle::deleteInstanceOfDemTestAppOperationCycle();
   DemTestAppMonitor::deleteInstanceOfDemTestAppDemTestAppMonitor();
   DemTestAppDTCInformation::deleteInstanceOfDemTestAppDTCInformation();
   DemTestAppEvent::deleteInstanceOfDemTestAppEvent();
   DemTestAppCondition::deleteInstanceOfDemTestAppCondition();
}

void DemTestAppGeneric::parseTestAppConfiguration( std::string testappFilepath, uint32_t& portnum )
{
   try
   {
      std::ifstream input_file( testappFilepath.c_str() );

      if( !input_file.is_open() )
      {
         std::cout << "Cannot read file " << testappFilepath.c_str() << std::endl;

         return;
      }

      auto binfile = std::string( ( std::istreambuf_iterator<char>( input_file ) ), std::istreambuf_iterator<char>() );

      auto eventTestAppData = dia::testappdata::GetEventTestAppData( binfile.c_str() );

      portnum = eventTestAppData->port_number();

      auto operation_cycles = eventTestAppData->operation_cycles();

      if( operation_cycles )
      {
         for(const auto& mapping: *operation_cycles)
         {
            OcInstIdType ocInst;
            ocInst.testAppId  = mapping->test_app_id();
            ocInst.instanceId = mapping->instance_id()->str();
            m_OcInstIdList.push_back( ocInst );
         }
      }

      auto monitors = eventTestAppData->monitors();

      if( monitors )
      {
         for(const auto& mapping: *monitors)
         {
            MonitorInstSpecifierType monitorInst;
            monitorInst.instanceSpecifier = mapping->instance_id()->str();
            std::cout << "monitorInst.instanceSpecifier = " << monitorInst.instanceSpecifier.c_str() << std::endl;
            m_MonitorInstSpecifierList.push_back( monitorInst );
         }
      }

      auto counterBasedMonitors = eventTestAppData->counter_based_monitors();

      if( counterBasedMonitors )
      {
         for(const auto& mapping: *counterBasedMonitors)
         {
            MonitorInstSpecifierTypeCounterBased monitorInstCounterBased;
            monitorInstCounterBased.instanceSpecifier                      = mapping->instance_id()->str();
            monitorInstCounterBased.counterBasedDebouncing.failedThreshold = mapping->counter_based_debouncing()->failedThreshold();
            monitorInstCounterBased.counterBasedDebouncing.passedThreshold = mapping->counter_based_debouncing()->passedThreshold();
            monitorInstCounterBased.counterBasedDebouncing.failedStepsize  = mapping->counter_based_debouncing()->failedStepsize();
            monitorInstCounterBased.counterBasedDebouncing.passedStepsize  = mapping->counter_based_debouncing()->passedStepsize();
            monitorInstCounterBased.counterBasedDebouncing.failedJumpValue = mapping->counter_based_debouncing()->failedJumpValue();
            monitorInstCounterBased.counterBasedDebouncing.passedJumpValue = mapping->counter_based_debouncing()->passedJumpValue();
            monitorInstCounterBased.counterBasedDebouncing.useJumpToFailed = mapping->counter_based_debouncing()->useJumpToFailed();
            monitorInstCounterBased.counterBasedDebouncing.useJumpToPassed = mapping->counter_based_debouncing()->useJumpToPassed();
            std::cout << "monitorInst.instanceSpecifier = " << monitorInstCounterBased.instanceSpecifier.c_str() << std::endl;
            m_MonitorInstIdCounterBasedList.push_back( monitorInstCounterBased );
         }
      }

      auto dtc_informations = eventTestAppData->dtc_informations();

      if( dtc_informations )
      {
         for(const auto& mapping: *dtc_informations)
         {
            DtcInstIdType dtcInst;
            dtcInst.testAppId  = mapping->test_app_id();
            dtcInst.instanceId = mapping->instance_id()->str();
            m_DtcInstIdList.push_back( dtcInst );
         }
      }

      auto events = eventTestAppData->events();

      if( events )
      {
         for(const auto& mapping: *events)
         {
            EventInstIdType eventInst;
            eventInst.testAppId  = mapping->test_app_id();
            eventInst.instanceId = mapping->instance_id()->str();
            m_EventInstIdList.push_back( eventInst );
         }
      }

      auto conditions = eventTestAppData->conditions();

      if( conditions )
      {
         for(const auto& mapping: *conditions)
         {
            CondInstIdType condInst;
            condInst.testAppId  = mapping->test_app_id();
            condInst.instanceId = mapping->instance_id()->str();
            m_CondInstIdList.push_back( condInst );
         }
      }
   }
   catch( const std::exception& exception )
   {
      std::cout << std::endl << "********" << std::endl << "MISSING/Incorrect Configuration!!! Check JSON file" << std::endl << "******" << std::endl << exception.what() << std::endl;
      std::cout << std::endl << " Please ensure that the json file is present at path " << testappFilepath.c_str() << ". Else modify the path to point it to correct location of json file." << std::endl;
      portnum = 0U;   // setting portnum to zero, as there are missing/invalid configuration, caller shall evaluate the value of portnum
   }
}

} // namespace test

} // namespace diag

} // namespace ara
