//! @copyright 2023-2024 ETAS GmbH. All rights reserved.

#include "SnapshotDataCollectionStrategyVrte.h"
#include <dia_DemEventMemory.h>

#include <ara/core/promise.h>
#include <bosch/vrte/dia/code_annotation.h>
#include <dia/vrte/rbdiag/diagnosticservices/AraComUdsServiceHandlerWrapperManager.h>
#include <dia/vrte/rbdiag/diagnosticservices/DataIdentifierProxy.h>
#include <dia/vrte/rbdiag/diagnosticservices/DataElementProxy.h>

namespace dia {

namespace dem {

// Anonymous namespace
namespace {

using bosch::vrte::dia::rb_diag_udsservices::ServiceResponse;
using bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode;
using dia::vrte::rbdiag::diagnosticservices::AraComUdsServiceHandlerWrapperManager;
using dia::vrte::rbdiag::diagnosticservices::ProcessProxyHandler;
using dia::vrte::rbdiag::diagnosticservices::DataElementProxy;
using dia::vrte::rbdiag::diagnosticservices::DataIdentifierProxy;

} // Anonymous namespace

std::shared_ptr<SnapshotDataCollectionStrategyVrte> SnapshotDataCollectionStrategyVrte::m_instance_sp {};

std::shared_ptr<SnapshotDataCollectionStrategyVrte> SnapshotDataCollectionStrategyVrte::getInstance()
{
   DIA_TR_SCOPE();

   if( !m_instance_sp )
   {
      WRITE_COVERAGE_DATA();
      ara::core::Abort( "SnapshotDataCollectionStrategyVrte object not initialized" );
   }

   return m_instance_sp;
}

std::shared_ptr<SnapshotDataCollectionStrategyVrte> SnapshotDataCollectionStrategyVrte::createInstance( const ARADIAGDFlatBuffer::DiaVrtepluginDem& f_diaVrtepluginDem )
{
   DIA_TR_SCOPE();

   if( nullptr == m_instance_sp )
   {
      m_instance_sp.reset( new SnapshotDataCollectionStrategyVrte( f_diaVrtepluginDem ) );
   }
   else
   {
      DIA_TR_INF( "SnapshotDataCollectionStrategyVrte::createInstance called twice" );
   }

   return m_instance_sp;
}

/// @brief Constructor for SnapshotDataCollectionStrategyVrte.
/// Initializes the SnapshotDataCollectionStrategyVrte and populates the m_dataIdentifierProxyMap.
/// Examples of map entries:
/// +-----------------------------------------------------------------------------------------------------------------+
/// | DID1 -> DataIdentifierProxy(didConfig: { dataIdentifier, minResponseLength, maxResponseLength },                |
/// |                             processProxy, instanceSpecifier)   |
/// +-----------------------------------------------------------------------------------------------------------------+
/// | DID2 -> DataElementProxy(processProxyHandlerList: [ProcessProxyHandler(processProxy, instanceSpecifier,         |
/// |                                             byteOffset, minDataElementLength), ...], maxResponseLength)         |
/// +-----------------------------------------------------------------------------------------------------------------+
/// | ...                                                                                                             |
/// +-----------------------------------------------------------------------------------------------------------------+
/// | DIDN -> DataIdentifierProxy(didConfig: { ... }, processProxy, instanceSpecifier ) or                            |
/// |         DataElementProxy(processProxyHandlerList: [...], maxResponseLength)                                     |
/// +-----------------------------------------------------------------------------------------------------------------+
/// @param f_diaVrtepluginDem An object representing flatbuffers configuration.
SnapshotDataCollectionStrategyVrte::SnapshotDataCollectionStrategyVrte( const ARADIAGDFlatBuffer::DiaVrtepluginDem& f_diaVrtepluginDem )
   : SnapshotDataCollectionStrategy( "SnapshotDataCollectionStrategyVrte" )
{
   DIA_TR_SCOPE();

   auto snapshotdataDids_p = f_diaVrtepluginDem.snapshotDataDids();

   if( nullptr != snapshotdataDids_p )
   {
      for( const auto dataIdentifier_p: *snapshotdataDids_p)
      {
         if( ( nullptr == dataIdentifier_p ) || ( nullptr == dataIdentifier_p->rbdiagProcessIdentifier() ) || ( nullptr == dataIdentifier_p->rbdiagInstanceSpecifier() ) )
         {
            WRITE_COVERAGE_DATA();
            ara::core::Abort( "SnapshotDataCollectionStrategyVrte Invalid configuration: dataIdentifier or rbdiagProcessIdentifier or rbdiagInstanceSpecifier are not configured." );
         }

         auto m_processProxy = AraComUdsServiceHandlerWrapperManager::getInstance().getProcessProxy(
            dataIdentifier_p->rbdiagProcessIdentifier()->str() );

         ara::core::String araDiagInstanceSpecifier {
            static_cast<ara::core::String>( dataIdentifier_p->rbdiagInstanceSpecifier()->str() ) };

         dia::vrte::rbdiag::diagnosticservices::DidConfig didConfig {
            dataIdentifier_p->dataIdentifier(),
            dataIdentifier_p->minResponseLength(),
            dataIdentifier_p->maxResponseLength() };

         m_dataIdentifierProxyMap.emplace(
            didConfig.did,
            std::make_unique<DataIdentifierProxy>( didConfig, std::move( m_processProxy ), std::move( araDiagInstanceSpecifier ) )
            );
      }
   }
   else
   {
      DIA_TR_INF( "SnapshotDataCollectionStrategyVrte snapshotDataDids is nullptr." );
   }

   auto dataByElements_p = f_diaVrtepluginDem.snapshotDataElements();

   if( nullptr != dataByElements_p )
   {
      for( const auto dataElement_p: *dataByElements_p)
      {
         if( ( nullptr == dataElement_p ) )
         {
            WRITE_COVERAGE_DATA();
            ara::core::Abort( "SnapshotDataCollectionStrategyVrte Invalid configuration: dataElement is not configured." );
         }
         ara::core::Vector<ProcessProxyHandler> processProxyHandlerList;
         auto                                   maxResponseLength       = dataElement_p->maxResponseLength();
         auto                                   did                     = dataElement_p->dataIdentifier();
         auto                                   dataElementParameters_p = dataElement_p->dataParameters();

         if( nullptr == dataElementParameters_p )
         {
            DIA_TR_INF( "SnapshotDataCollectionStrategyVrte The dataElementParameters is not configured." );
            continue;
         }

         for( auto dataElementParameter_p : *dataElementParameters_p )
         {
            if( ( nullptr == dataElementParameter_p ) || ( nullptr == dataElementParameter_p->rbdiagProcessIdentifier() ) || ( nullptr == dataElementParameter_p->rbdiagInstanceSpecifier() ) )
            {
               WRITE_COVERAGE_DATA();
               ara::core::Abort( "SnapshotDataCollectionStrategyVrte Invalid configuration: dataElement or rbdiagProcessIdentifier or rbdiagInstanceSpecifier are not configured." );
            }

            processProxyHandlerList.push_back( {
                     AraComUdsServiceHandlerWrapperManager::getInstance().getProcessProxy( static_cast<ara::core::String>( dataElementParameter_p->rbdiagProcessIdentifier()->str() ) ),
                     static_cast<ara::core::String>( dataElementParameter_p->rbdiagInstanceSpecifier()->str() ),
                     dataElementParameter_p->byteOffset(),
                     dataElementParameter_p->minDataElementLength()
                  } );
         }
         m_dataIdentifierProxyMap.emplace(
            did,
            std::make_unique<DataElementProxy>( std::move( processProxyHandlerList ), maxResponseLength )
            );
      }
   }
   else
   {
      DIA_TR_INF( "SnapshotDataCollectionStrategyVrte snapshotDataElements is nullptr." );
   }
}

std::set<std::uint16_t> SnapshotDataCollectionStrategyVrte::getDids( const std::list<std::shared_ptr<SnapshotDataRecord>>& f_snapshotDataRecords )
{
   DIA_TR_SCOPE();

   std::set<std::uint16_t> dids {};

   for(auto const& snapshotDataRecord : f_snapshotDataRecords)
   {
      if( snapshotDataRecord == nullptr )
      {
         DIA_TR_WRN( "snapshotDataRecord is a nullptr." );
         continue;
      }

      for(auto const& snapshotDataRecordEntry : snapshotDataRecord->m_SnapshotDataRepo)
      {
         if( snapshotDataRecordEntry == nullptr )
         {
            DIA_TR_WRN( "snapshotDataRecordEntry is a nullptr." );
            continue;
         }

         dids.insert( snapshotDataRecordEntry->m_DID );
      }
   }

   return dids;
}

void SnapshotDataCollectionStrategyVrte::fillSnapshotDataFromResponse( std::uint16_t f_did, std::list<std::shared_ptr<SnapshotDataRecord>> f_snapshotDataRecords, ara::core::Future<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse> f_response )
{
   DIA_TR_SCOPE();

   auto response = f_response.GetResult().ValueOr( ServiceResponse{ UdsServiceNegativeResponseCode::kGeneralReject } );

   if( response.getResponseCode() != UdsServiceNegativeResponseCode::kPositiveResponse )
   {
      // Should not happen because DataIdentifierProxy::readWithPadding always returns padding in case of error
      DIA_TR_ERR( "Negative response received" );

      return;
   }

   for(auto const& snapshotDataRecord : f_snapshotDataRecords)
   {
      if( snapshotDataRecord == nullptr )
      {
         continue;
      }

      for(auto const& snapshotDataRecordEntry : snapshotDataRecord->m_SnapshotDataRepo)
      {
         if( snapshotDataRecordEntry == nullptr )
         {
            continue;
         }

         if( snapshotDataRecordEntry->m_DID != f_did )
         {
            continue;
         }

         snapshotDataRecordEntry->m_Data = { response.getResponseData().begin(), response.getResponseData().end() };
      }
   }
}

tDiaResult SnapshotDataCollectionStrategyVrte::collectSnapshotData( EventRecord& f_eventRecord, std::list<std::shared_ptr<SnapshotDataRecord>>& f_snapshotDataRecords )
{
   DIA_TR_SCOPE();

   if( f_snapshotDataRecords.empty() )
   {
      DIA_TR_WRN( "Snapshot Data Records list is empty." );

      return DIA_FAILED;
   }

   auto dids = getDids( f_snapshotDataRecords );

   ara::core::Promise<void> snapshotDataReadyPromise {};

   snapshotDataReadyPromise.set_value();

   auto snapshotDataReadyFuture = snapshotDataReadyPromise.get_future();

   for(auto did : dids)
   {
      auto it = m_dataIdentifierProxyMap.find( did );

      if( it == m_dataIdentifierProxyMap.end() )
      {
         DIA_TR_ERR( "DID %u not present in the snapshot data record configuration!", did );
         continue;
      }

      constexpr std::uint8_t kSnapshotDataPadding { 0xFFU };

      auto didDataReadyFuture = it->second->readWithPadding( nullptr, kSnapshotDataPadding );

      snapshotDataReadyFuture = snapshotDataReadyFuture.then(
         [didDataReadyFuture = std::move( didDataReadyFuture ), did, f_snapshotDataRecords] (auto) mutable -> ara::core::Future<void>
            {
               DIA_TR_SCOPE();

               return didDataReadyFuture.then(
                  std::bind(
                     &SnapshotDataCollectionStrategyVrte::fillSnapshotDataFromResponse,
                     did, std::move( f_snapshotDataRecords ), std::placeholders::_1
                     )
                  );
            } );
   }

   snapshotDataReadyFuture.then( [&f_eventRecord](auto) -> void
         {
            DIA_TR_SCOPE();
            std::shared_ptr<EventMemory> mem_sp { f_eventRecord.getEventMemory() };

            if( nullptr != mem_sp )
            {
               mem_sp->snapshotDataCollected();
            }
         } );

   return DIA_SUCCESS;
}

} // namespace dem

} // namespace dia
