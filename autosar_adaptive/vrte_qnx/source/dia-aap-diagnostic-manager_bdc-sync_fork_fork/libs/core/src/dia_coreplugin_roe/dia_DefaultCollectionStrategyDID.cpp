/*!
 * \file       dia_DefaultCollectionStrategyDID.cpp
 *
 * \brief      The daufault DID collection strategy
 *
 * \details    The daufault DID collection strategy
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_roe
 *
 * \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */

#include "dia_DefaultCollectionStrategyDID.h"

#include <dia_EngineManager.h>
#include <dia_defsUds.h>

namespace dia {

namespace roe {

constexpr size_t DIA_C_UDS_RDID_HEADER_SIZE = 3U;

//------------------------------------------------------------------------------

tDiaResult DefaultCollectionStrategyDID::setup()
{
   DIA_TR_SCOPE();

   m_didReadHandler_up = std::make_unique<engine::MultipleReadDataByIDHandler>( std::numeric_limits<uint32_t>::max() );
   ukernel::MicroCore* const microCore_p { ukernel::getInstanceOfMicroCore() };

   if( nullptr == microCore_p )
   {
      DIA_TR_ERR( "Failed to create the microCore!" );

      // TODO: handle
      return DIA_FAILED;
   }

   // get reference to Factory
   ukernel::Factory& factory { microCore_p->getFactoryRef() };

   if( DIA_SUCCESS != factory.addFactoryMethodGeneric( m_customResponseMethodName, DefaultCollectionStrategyDID::onMultipleDidResponseMethod ) )
   {
      DIA_TR_ERR( "Failed to set factory method!" );

      return DIA_FAILED;
   }

   tDiaResult result { m_didReadHandler_up->setCustomResponseMethod( m_customResponseMethodName ) };

   if( DIA_SUCCESS != result )
   {
      DIA_TR_ERR( "Failed to set custom response method!" );

      // TODO: handle
      return DIA_FAILED;
   }

   return DIA_SUCCESS;
}

tDiaResult DefaultCollectionStrategyDID::tearDown()
{
   DIA_TR_SCOPE();

   m_didReadHandler_up.reset( nullptr );

   // uCore
   ukernel::MicroCore* const microCore_p { ukernel::getInstanceOfMicroCore() };

   if( nullptr == microCore_p )
   {
      DIA_TR_ERR( "Failed to get the microCore!" );

      // TODO: handle
      return DIA_FAILED;
   }

   // get reference to Factory
   ukernel::Factory& factory { microCore_p->getFactoryRef() };

   if( false == factory.deleteFactoryMethodGeneric( m_customResponseMethodName ) )
   {
      DIA_TR_ERR( "Failed to get or delete the factory!" );

      return DIA_FAILED;
   }

   return DIA_SUCCESS;
}

//------------------------------------------------------------------------------

tDiaResult DefaultCollectionStrategyDID::collectDIDsAsync( std::vector<uint16_t>&& f_didsToQuery )
{
   DIA_TR_SCOPE();

   std::vector<uint16_t> && didsToQuery { std::move( f_didsToQuery ) };

   if( didsToQuery.empty() )
   {
      DIA_TR_WRN( "No events found for DIDs query!" );

      return DIA_SUCCESS;
   }

   tDiaResult retCode { DIA_E_INVALID_POINTER };

   if( nullptr != m_didReadHandler_up )
   {
      // Single DID
      if( 1U == didsToQuery.size() )
      {
         std::vector<uint8_t> buffer { engine::defsUds::DIA_C_U8_UDS_SID_READ_DATA_BY_IDENTIFIER };

         // since we expect a single did we can use begin()
         buffer.push_back( static_cast<uint8_t>( ( *( didsToQuery.begin() ) >> 8U ) & 0xFFU ) ); // DIDB1 -- dataIdentifier [ byte#1 ] (MSB)
         buffer.push_back( static_cast<uint8_t>( ( *( didsToQuery.begin() ) >> 0U ) & 0xFFU ) ); // DIDB2 -- dataIdentifier [ byte#2 ] (LSB)

         std::shared_ptr<ukernel::Message> msgTx_sp { std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( buffer ) ) };

         // disable checks
         msgTx_sp->setProtocol( std::string( "UDS" ) );
         // RULECHECKER_comment(1, 1, check_cast_pointer_to_integer, "legacy code, to be further analyzed, see PWI #38711", true);
         msgTx_sp->setCookie( tCookieType( this ) );

         // we set message to internal and want to avoid session and security checks
         msgTx_sp->setInternal( true );
         msgTx_sp->setSuppressValidation( true );

         // \todo: message is not processed by the whole message handler queue. It is bypassing the chain of responsibilty of UDS engine.
         retCode = m_didReadHandler_up->handleSingleDIDMessage( msgTx_sp );
      }
      // Multiple DIDs
      else
      {
         std::vector<uint8_t> buffer { engine::defsUds::DIA_C_U8_UDS_SID_READ_DATA_BY_IDENTIFIER };

         // now we create msg to request all DIDs
         for( const uint16_t did : didsToQuery )
         {
            buffer.push_back( static_cast<uint8_t>( ( did >> 8U ) & 0xFFU ) );    // DIDB1 -- dataIdentifier [ byte#1 ] (MSB)
            buffer.push_back( static_cast<uint8_t>( ( did ) & 0xFFU ) );          // DIDB2 -- dataIdentifier [ byte#2 ] (LSB)
         }

         std::shared_ptr<ukernel::Message> message_sp { std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( buffer ) ) };

         message_sp->setProtocol( std::string( "UDS" ) );
         // RULECHECKER_comment(1, 1, check_cast_pointer_to_integer, "legacy code, to be further analyzed, see PWI #38711", true);
         message_sp->setCookie( tCookieType( this ) );

         // we set message to internal and want to avoid session and security checks
         message_sp->setInternal( true );
         message_sp->setSuppressValidation( true );

         // \todo: message is not processed by the whole message handler queue. It is bypassing the chain of responsibilty of UDS engine.
         retCode = m_didReadHandler_up->iterateThroughHandlers( message_sp );
      }
   }
   else
   {
      DIA_TR_ERR( "The DID read handler is null!" );
   }

   return retCode;
}

//------------------------------------------------------------------------------
// RULECHECKER_comment(2, 73, check_max_control_nesting_depth, "legacy code, to be further analyzed, see PWI #38183", true);
// RULECHECKER_comment(1, 73, check_max_cyclomatic_complexity, "legacy code, to be further analyzed, see PWI #38183", true);
tDiaResult DefaultCollectionStrategyDID::onMultipleDidResponseMethod( engine::MultipleReadDataByIDHandler& f_handler, std::shared_ptr<ukernel::Message>& f_message_sp )
{
   DIA_TR_SCOPE();
   DIA_ASSERT( nullptr != f_message_sp->getData() );

   if( dia::engine::defsUds::DIA_C_U8_UDS_SID_NEGATIVE_RESPONSE == f_message_sp->getDataU8( 0U ) ) //is NRC
   {
      DIA_TR_ERR( "Failed to read DIDs!" );

      return DIA_SUCCESS;
   }

   DIA_ASSERT( DIA_C_UDS_RDID_HEADER_SIZE < f_message_sp->getData()->size() );

   std::list<engine::MultipleReadDataByIDHandler::DIDWorkItem*> const& workItems { f_handler.getProcessedWorkItems() };
   std::vector<ROECollectionStrategyDIDItem>                           didDataItems;

   if( false == workItems.empty() )
   {
      didDataItems.reserve( workItems.size() );

      for( auto* item: workItems )
      {
         if( DIA_C_UDS_RDID_HEADER_SIZE < item->m_Response.size() )
         {
            ROECollectionStrategyDIDItem newItem { item->m_DID, {} };
            newItem.reserveData( item->m_Response.size() - DIA_C_UDS_RDID_HEADER_SIZE );

            // copy only the DID data in, skip the UDS header
            for( size_t i = DIA_C_UDS_RDID_HEADER_SIZE; i < item->m_Response.size(); ++i )
            {
               newItem.addDataByte( item->m_Response[i] );
            }

            didDataItems.emplace_back( newItem );
         }
      }
   }

   auto* engineManager_p { engine::getInstanceOfEngineManager() };

   if( nullptr != engineManager_p )
   {
      // RULECHECKER_comment(2, 1, check_cast_integer_to_pointer, "legacy code, to be further analyzed, see PWI #38711", true);
      // RULECHECKER_comment(1, 1, check_reinterpret_cast, "legacy code, to be further analyzed, see PWI #38711", true);
      auto* self_p { reinterpret_cast<DefaultCollectionStrategyDID*>( f_message_sp->getCookie() ) };

      if( nullptr != self_p )
      {
         std::shared_ptr<ukernel::Event> event_sp { std::make_shared<ukernel::Event>( std::string( "EV_ROE_READ_DID_RESPONSE_PROCESS" ),
                                                                                      [self_p, payload = std::move( didDataItems )] () mutable
                  {
                     self_p->onMultipleDidResponseMethodImpl( std::move( payload ) );
                  } ) };

         const tDiaResult result { engineManager_p->postEvent( event_sp ) };

         if( DIA_SUCCESS != result )
         {
            DIA_TR_ERR( "Failed to push new event in the engine manager queue" );
         }
      }
      else
      {
         DIA_TR_ERR( "Invalid cookie!" );
      }
   }
   else
   {
      DIA_TR_ERR( "Failed to get the engine manager!" );
   }

   return DIA_SUCCESS;
}

void DefaultCollectionStrategyDID::onMultipleDidResponseMethodImpl( std::vector<ROECollectionStrategyDIDItem>&& f_dids )
{
   DIA_TR_SCOPE();
   onResponseReady( std::move( f_dids ) );
}

//------------------------------------------------------------------------------

} // roe

} //dia
