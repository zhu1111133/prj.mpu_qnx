//! @copyright 2023-2024 ETAS GmbH. All rights reserved.

#include <dia_DemEventMemory.h>
#include "ExtendedDataCollectionStrategyVrte.h"
#include <dia/vrte/rbdiag/diagnosticservices/AraComUdsServiceHandlerWrapperManager.h>
#include <bosch/vrte/dia/code_annotation.h>

namespace dia {

namespace dem {

// Anonymous namespace
namespace {

using bosch::vrte::dia::rb_diag_udsservices::ServiceResponse;
using bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode;
using dia::vrte::rbdiag::diagnosticservices::ProcessProxyHandler;
using dia::vrte::rbdiag::diagnosticservices::AraComUdsServiceHandlerWrapperManager;

} // Anonymous namespace

// RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "analyzed with PWI #35645", true);
std::shared_ptr<ExtendedDataCollectionStrategyVrte> ExtendedDataCollectionStrategyVrte::m_instance_sp { nullptr };

std::shared_ptr<ExtendedDataCollectionStrategyVrte> ExtendedDataCollectionStrategyVrte::getInstance()
{
   if( !m_instance_sp )
   {
      WRITE_COVERAGE_DATA();
      ara::core::Abort( "ExtendedDataCollectionStrategyVrte object not initialized" );
   }

   return m_instance_sp;
}

std::shared_ptr<ExtendedDataCollectionStrategyVrte> ExtendedDataCollectionStrategyVrte::createInstance( const ARADIAGDFlatBuffer::DiaVrtepluginDem& f_diaVrtepluginDem )
{
   if( nullptr == m_instance_sp )
   {
      m_instance_sp.reset( new ExtendedDataCollectionStrategyVrte( f_diaVrtepluginDem ) );
   }
   else
   {
      DIA_TR_INF( "ExtendedDataCollectionStrategyVrte::createInstance called twice" );
   }

   return m_instance_sp;
}

ExtendedDataCollectionStrategyVrte::ExtendedDataCollectionStrategyVrte( const ARADIAGDFlatBuffer::DiaVrtepluginDem& f_diaVrtepluginDem )
   : ExtendedDataCollectionStrategy( "ExtendedDataCollectionStrategyVrte" )
{
   auto readExtDataRecordByDataElements = f_diaVrtepluginDem.readExtDataRecordByDataElements();

   if( nullptr != readExtDataRecordByDataElements )
   {
      for( const auto readExtDataRecordByDataElement: *readExtDataRecordByDataElements)
      {
         std::vector<ProcessProxyHandler> processProxyHandlerList;
         auto                             recordNumber      = readExtDataRecordByDataElement->recordNumber();
         auto                             maxResponseLength = readExtDataRecordByDataElement->maxResponseLength();
         auto                             dataElements      = readExtDataRecordByDataElement->dataParameters();

         if( nullptr == dataElements )
         {
            DIA_TR_ERR( "There are no dataElements configured for RecordNumber: 0x%x.", recordNumber );
            continue;
         }

         for( auto dataElement_p : *dataElements )
         {
            if( ( nullptr == dataElement_p ) || ( nullptr == dataElement_p->rbdiagProcessIdentifier() ) || ( nullptr == dataElement_p->rbdiagInstanceSpecifier() ) )
            {
               WRITE_COVERAGE_DATA();
               ara::core::Abort( "ExtendedDataCollectionStrategyVrte Invalid configuration: dataElement or rbdiagProcessIdentifier or rbdiagInstanceSpecifier are not configured." );
            }

            ProcessProxyHandler processProxyHandler {
               AraComUdsServiceHandlerWrapperManager::getInstance().getProcessProxy( static_cast<ara::core::String>( dataElement_p->rbdiagProcessIdentifier()->str() ) ),
               static_cast<ara::core::String>( dataElement_p->rbdiagInstanceSpecifier()->str() ),
               dataElement_p->byteOffset(),
               dataElement_p->minDataElementLength()
            };
            processProxyHandlerList.push_back( processProxyHandler );
         }
         m_dataElementProxyMap.emplace(
            std::piecewise_construct,
            std::forward_as_tuple( recordNumber ),
            std::forward_as_tuple( std::move( processProxyHandlerList ), maxResponseLength )
            );
      }
   }
   else
   {
      DIA_TR_INF( "ExtendedDataCollectionStrategyVrte readExtDataRecordByDataElements is nullptr." );
   }
}

std::set<std::uint8_t> ExtendedDataCollectionStrategyVrte::getRecordNumbers( const std::list<std::shared_ptr<ExtendedDataRecord>>& f_extendedDataRecords )
{
   DIA_TR_SCOPE();

   std::set<std::uint8_t> recordNumbers {};

   for(auto const& extendedDataRecord : f_extendedDataRecords)
   {
      if( extendedDataRecord == nullptr )
      {
         DIA_TR_WRN( "extendedDataRecord is a nullptr." );
         continue;
      }

      recordNumbers.insert( extendedDataRecord->getExtendedRecordNumber() );
   }

   return recordNumbers;
}

void ExtendedDataCollectionStrategyVrte::fillExtendedDataFromResponse( std::uint32_t f_recordNumber, std::list<std::shared_ptr<ExtendedDataRecord>> f_extendedDataRecords, ara::core::Future<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse> f_response )
{
   auto response = f_response.GetResult().ValueOr( ServiceResponse{ UdsServiceNegativeResponseCode::kGeneralReject } );

   if( response.getResponseCode() != UdsServiceNegativeResponseCode::kPositiveResponse )
   {
      DIA_TR_ERR( "Negative response received" );

      return;
   }

   for(const auto& extendedDataRecord : f_extendedDataRecords)
   {
      if( nullptr == extendedDataRecord )
      {
         continue;
      }

      if( f_recordNumber != extendedDataRecord->getExtendedRecordNumber() )
      {
         continue;
      }

      if( ( extendedDataRecord->m_ExtendedDataRepo.empty() ) || ( nullptr == extendedDataRecord->m_ExtendedDataRepo[0U] ) )
      {
         continue;
      }
      extendedDataRecord->m_ExtendedDataRepo[0U]->m_Data = { response.getResponseData().begin(), response.getResponseData().end() };
      break;
   }
}

tDiaResult ExtendedDataCollectionStrategyVrte::collectExtendedData( EventRecord& f_eventRecord, std::list<std::shared_ptr<ExtendedDataRecord>>& f_extendedDataRecords )
{
   DIA_TR_SCOPE();

   if( f_extendedDataRecords.empty() )
   {
      DIA_TR_WRN( "Extended data record list is empty." );

      return DIA_FAILED;
   }

   auto recordNumbers = getRecordNumbers( f_extendedDataRecords );

   ara::core::Promise<void> extendedDataReadyPromise {};

   extendedDataReadyPromise.set_value();

   auto extendedDataReadyFuture = extendedDataReadyPromise.get_future();

   for(auto recordNumber : recordNumbers)
   {
      auto it = m_dataElementProxyMap.find( recordNumber );

      if( it == m_dataElementProxyMap.end() )
      {
         DIA_TR_ERR( "record number %u not present in the extended data record configuration!", recordNumber );
         continue;
      }

      constexpr std::uint8_t kExtendedDataPadding { 0xFFU };

      auto dataElementReadyFuture = it->second.readWithPadding( nullptr, kExtendedDataPadding );

      extendedDataReadyFuture = extendedDataReadyFuture.then(
         [dataElementReadyFuture = std::move( dataElementReadyFuture ), recordNumber, f_extendedDataRecords] (auto) mutable -> ara::core::Future<void>
            {
               DIA_TR_SCOPE();

               return dataElementReadyFuture.then(
                  std::bind(
                     &ExtendedDataCollectionStrategyVrte::fillExtendedDataFromResponse,
                     recordNumber, std::move( f_extendedDataRecords ), std::placeholders::_1
                     )
                  );
            }
         );
   }

   extendedDataReadyFuture.then( [&f_eventRecord](auto) -> void
         {
            DIA_TR_SCOPE();
            std::shared_ptr<EventMemory> mem_sp { f_eventRecord.getEventMemory() };

            if( nullptr != mem_sp )
            {
               mem_sp->extendedDataCollected();
            }
         } );

   return DIA_SUCCESS;
}

} // namespace dem

} // namespace dia
