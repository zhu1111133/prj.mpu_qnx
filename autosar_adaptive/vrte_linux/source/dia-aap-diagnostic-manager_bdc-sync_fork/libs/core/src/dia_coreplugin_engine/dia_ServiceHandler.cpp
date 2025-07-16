/*!
 * \file
 *
 * \brief      This file contains the definition of the base class for all kinds of
 *             service handlers
 *
 * \details    This file contains the definition of the base class for all kinds of
 *             service handlers
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine
 *
 * \copyright  (c) 2012-2022 Robert Bosch GmbH. All rights reserved.
 */
// project headers
#include <dia_core.h>
#include <dia_ServiceHandler.h>
#include <dia_LookupKey.h>
#include <dia_EngineServer.h>
#include <dia_MicroCore.h>
#include <dia_PropertyManager.h>
#include <dia_ConfigurationManager.h>

// 3rd library headers

// C++ standard library headers
#include <memory>


namespace dia {

namespace engine {

//! Processing time per Session set in [ms]
uint32_t ServiceHandler::mMaxProcessingTime { DIA_DEFAULT_MAX_PROCESSING_TIME_SERVICE_U32 };

//-----------------------------------------------------------------------------

ServiceHandler::ServiceHandler()
   : ukernel::Object(),
     m_name_p( nullptr )
{
   getProcessingTimeFromConfigTree();
}

//-----------------------------------------------------------------------------

ServiceHandler::ServiceHandler( const char* f_name_p )
   : ukernel::Object(),
     m_name_p( f_name_p )
{
   getProcessingTimeFromConfigTree();
}

//-----------------------------------------------------------------------------

ServiceHandler::ServiceHandler( const char* f_name_p, uint32_t f_timeoutValue )
   : ukernel::Object(),
     m_hasSpecificProcessingTimeoutValue( true ),
     m_specificProcessingTimeoutValue( f_timeoutValue ),
     m_name_p( f_name_p )
{
}

//-----------------------------------------------------------------------------

ServiceHandler::~ServiceHandler()
{
   m_name_p = nullptr;
   mpEngine = nullptr;
   DIA_IMPL_VECTOR_REPOSITORY_TEAR_DOWN( LookupKey, mLookupKeys )
   m_hasSpecificProcessingTimeoutValue = false;
   m_specificProcessingTimeoutValue    = DIA_DEFAULT_MAX_PROCESSING_TIME_SERVICE_U32;
}

//-----------------------------------------------------------------------------

void ServiceHandler::getProcessingTimeFromConfigTree()
{
   DIA_TR_SCOPE();

   // Try to overwrite default thread prio and scheduler policy by values from ConfigItem
   //  - if no values are provided we will use default values defined for all threads
   ukernel::ConfigurationManager const* const configurationManager_p { ukernel::getInstanceOfConfigurationManager() };

   if( nullptr != configurationManager_p )
   {
      // Path to ConfigItem
      std::vector<std::string> searchPathMemoryConfig { "UDS", "ServiceHandler" };

      // query configuration item
      auto const srvHandler_ConfigItem_sp { configurationManager_p->queryConfigurationItem( searchPathMemoryConfig ) };

      if( nullptr != srvHandler_ConfigItem_sp )
      {
         if( DIA_SUCCESS == srvHandler_ConfigItem_sp->getAttributeByID( "MaxProcessingTime", m_specificProcessingTimeoutValue ) )
         {
            m_hasSpecificProcessingTimeoutValue = true;
         }
         DIA_TR_INF( "Service m_specificProcessingTimeoutValue  == %u", m_specificProcessingTimeoutValue );
      }
   }
}

//-----------------------------------------------------------------------------

uint32_t ServiceHandler::getProcessingTimeoutValue() const
{
   DIA_TR_SCOPE();
   // Initialize it with Processing time of the session
   uint32_t processingTimeoutValue { mMaxProcessingTime };

   // If service handler has its own specific time, this should be returned
   if( m_hasSpecificProcessingTimeoutValue )
   {
      processingTimeoutValue = m_specificProcessingTimeoutValue;
   }

   return processingTimeoutValue;
}

//-----------------------------------------------------------------------------

void ServiceHandler::setSpecificProcessingTimeoutValue( uint32_t f_value )
{
   DIA_TR_SCOPE();
   m_specificProcessingTimeoutValue    = f_value;
   m_hasSpecificProcessingTimeoutValue = true;
}

//-----------------------------------------------------------------------------

tDiaResult ServiceHandler::setEngine( EngineServer& f_engine )
{
   DIA_DBG_TR_INF( "ServiceHandler::setEngine pEngineServer=0x%08X", &f_engine );

   mpEngine = &f_engine;

   return DIA_SUCCESS;
}

//-----------------------------------------------------------------------------

void ServiceHandler::vProcessRequest( const std::vector<tArgsType>& f_vecArgs )
{
   DIA_TR_SCOPE();

   if( !f_vecArgs.size() )
   {
      DIA_TR_INF( "### NO PARAMETERS AVAILABLE: CALLING DEPRECATED vOnReqRx METHOD ###" );
      vOnReqRx();
   }
}

//-----------------------------------------------------------------------------

const char* ServiceHandler::getName() const
{
   return m_name_p;
}

//-----------------------------------------------------------------------------

tDiaResult ServiceHandler::setName( const char* f_name_p )
{
   m_name_p = f_name_p;

   return DIA_SUCCESS;
}

//-----------------------------------------------------------------------------

void ServiceHandler::vOnReqRx()
{
   DIA_TR_INF( "### DEPRECATED METHOD NOT IMPLEMENTED: ServiceHandler::vOnReqRx() ###" );
}

//-----------------------------------------------------------------------------

void ServiceHandler::vOnCompRes( amt_tclServiceData* /*msg*/ )
{
   DIA_TR_INF( "### DEPRECATED METHOD NOT IMPLEMENTED: ServiceHandler::vOnCompRes() ###" );
}

//-----------------------------------------------------------------------------

void ServiceHandler::vOnCallBack( uint8_t /*u8MsgBuffer*/[], const uint16_t /*u16MsgLength*/ )
{
   DIA_TR_INF( "### DEPRECATED METHOD NOT IMPLEMENTED: ServiceHandler::vOnCallBack() ###" );
}

//-----------------------------------------------------------------------------

bool ServiceHandler::bOnNewReq( uint8_t* /*pu8Buffer*/, uint16_t /*u16MsgLen*/ )
{
   DIA_TR_INF( "### DEPRECATED METHOD NOT IMPLEMENTED: ServiceHandler::bOnNewReq() ###" );

   return false;
}

//-----------------------------------------------------------------------------

void ServiceHandler::vOnBeginPpg()
{
   DIA_TR_INF( "### DEPRECATED METHOD NOT IMPLEMENTED: ServiceHandler::vOnBeginPpg() ###" );
}

//-----------------------------------------------------------------------------

const ukernel::Factory* ServiceHandler::getFactory() const
{
   ukernel::Factory* returnValue_p { nullptr };

   if( nullptr != m_factory_p )
   {
      returnValue_p = m_factory_p;
   }
   else
   {
      auto const microCore_p { ukernel::getInstanceOfMicroCore() };

      if( nullptr != microCore_p )
      {
         returnValue_p = microCore_p->getFactory();
      }
   }

   return returnValue_p;
}

//-----------------------------------------------------------------------------

void ServiceHandler::setFactory( ukernel::Factory* f_factory_p )
{
   m_factory_p = f_factory_p;
}

//-----------------------------------------------------------------------------

uint32_t ServiceHandler::u32MaxPpgTime() const
{
   DIA_TR_INF( "### DEPRECATED METHOD NOT IMPLEMENTED: ServiceHandler::u32MaxPpgTime() ###" );

   return getProcessingTimeoutValue();
}

//-----------------------------------------------------------------------------

void ServiceHandler::calculateAndSetProcessingTimeoutValue( uint32_t f_p2ExtValueReducedByThreshold )
{
   DIA_TR_SCOPE();
   tDiaResult retCode { DIA_FAILED };

   using p2CounterType = uint64_t;

   p2CounterType           p2CounterMax { defsUds::DIA_C_U16_P2_COUNTER_DEFAULT }; // Default p2CounterMax is set before being overwritten with config specific value
   props::PropertyManager* propMgr_p { props::getInstanceOfPropertyManager() };

   if( nullptr != propMgr_p )
   {
      retCode = propMgr_p->getProperty( dia::props::DIA_PROP_MAX_RESPONSE_PENDING_NRC, p2CounterMax );

      if( DIA_SUCCESS != retCode )
      {
         DIA_TR_WRN( "Failed to retrieve DIA_PROP_MAX_RESPONSE_PENDING_NRC (errCode = 0x%08X)", retCode );
      }
   }

   //if p2CounterMax is not set from config, default value will be taken
   if( 0xFFU <= p2CounterMax )
   {
      mMaxProcessingTime = 0U; // 0xFF means infinite response pending , hence processing time is invalid
   }
   else
   {
      // Formula used: MaxProcessingTime = maxCounterP2 * (P2*-P2*Offset)
      // we have to convert a single value to uint64_t to detect an overflow
      uint64_t calculatedTimeout { static_cast<uint64_t>( p2CounterMax ) * static_cast<uint64_t>( f_p2ExtValueReducedByThreshold ) };

      if( UINT32_MAX >= calculatedTimeout ) // checking for overflow
      {
         mMaxProcessingTime = static_cast<uint32_t>( calculatedTimeout );
      }
      else
      {
         DIA_TR_ERR( "(p2CounterMax * f_p2ExtValueReducedByThreshold) overflow detected" );
         // Reset to default value
         mMaxProcessingTime = DIA_DEFAULT_MAX_PROCESSING_TIME_SERVICE_U32;
      }
   }

   DIA_TR_INF( " p2CounterMax :%u f_p2ExtValueReducedByThreshold:%u ", p2CounterMax, f_p2ExtValueReducedByThreshold );
   DIA_TR_INF( " mMaxProcessingTime set for the active session :%u ", mMaxProcessingTime );
}

//-----------------------------------------------------------------------------

void ServiceHandler::vPreProcessRequest()
{
   DIA_TR_SCOPE();
}

//-----------------------------------------------------------------------------

void ServiceHandler::postProcessRequest()
{
   DIA_TR_SCOPE();
}

//-----------------------------------------------------------------------------

} // namespace engine

} // namespace dia
