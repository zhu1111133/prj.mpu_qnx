/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine
 *
 * \copyright  (c) 2014-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */

#include "dia_NRCGenerator.h"
#include "dia_EngineManager.h"
#include "dia_Factory.h"
#include "dia_defsUds.h"

#include <dia_MicroCore.h>

namespace dia {

namespace engine {

std::map<uint8_t, NRCGenerator*> NRCGenerator::mGeneratorRep;

t_getInstanceOfNRCGeneratorFP     g_getInstanceOfNRCGeneratorFP     = NRCGenerator::getInstance;
t_releaseInstanceOfNRCGeneratorFP g_releaseInstanceOfNRCGeneratorFP = NRCGenerator::deleteInstance;

void setNRCGeneratorFunctionPointers
(
   t_getInstanceOfNRCGeneratorFP     getInstanceOfNRCGenerator,
   t_releaseInstanceOfNRCGeneratorFP releaseInstanceOfNRCGenerator
)
{
   g_getInstanceOfNRCGeneratorFP     = getInstanceOfNRCGenerator;
   g_releaseInstanceOfNRCGeneratorFP = releaseInstanceOfNRCGenerator;
}

ServiceHandler* getInstanceOfNRCGenerator( tDiaResult errorCode )
{
   //DIA_TR_INF("getInstanceOfNRCGenerator for error code 0x%08x",errorCode);
   return g_getInstanceOfNRCGeneratorFP( errorCode );
}

void releaseInstanceOfNRCGenerator( tDiaResult errorCode )
{
   g_releaseInstanceOfNRCGeneratorFP( errorCode );
}

// not mocked
void releaseInstancesOfNRCGenerator()
{
   NRCGenerator::deleteInstances();
}

//-----------------------------------------------------------------------------

ServiceHandler* NRCGenerator::getInstance( tDiaResult f_errorCode )
{
   DIA_TR_SCOPE();
   DIA_DBG_TR_INF( "NRCGenerator::getInstance errorCode=0x%08X", f_errorCode );

   auto micoCore_p { ukernel::getInstanceOfMicroCore() };

   if( nullptr == micoCore_p )
   {
      DIA_TR_ERR( "UNABLE TO RETRIEVE POINTER TO MICROCORE" );

      return nullptr;
   }

   uint8_t nrc { micoCore_p->getFactoryRef().makeNRC( f_errorCode ) };

   // check for existing instance and return its address if instance is found
   std::map<uint8_t, NRCGenerator*>::iterator iter = mGeneratorRep.find( nrc );

   if( iter != mGeneratorRep.end() )
   {
      return iter->second;
   }

   NRCGenerator* handler_p { new NRCGenerator( nrc ) };

   mGeneratorRep[nrc] = handler_p;

   return handler_p;
}

//-----------------------------------------------------------------------------

void NRCGenerator::deleteInstance( tDiaResult f_errorCode )
{
   DIA_TR_SCOPE();
   DIA_DBG_TR_INF( "NRCGenerator::deleteInstance errorCode=0x%08X", f_errorCode );

   auto micoCore_p { ukernel::getInstanceOfMicroCore() };

   if( nullptr == micoCore_p )
   {
      DIA_TR_ERR( "UNABLE TO RETRIEVE POINTER TO MICROCORE" );

      return;
   }

   uint8_t nrc { micoCore_p->getFactoryRef().makeNRC( f_errorCode ) };

   // check for existing instance and return its address if instance is found
   std::map<uint8_t, NRCGenerator*>::iterator iter { mGeneratorRep.find( nrc ) };

   if( iter != mGeneratorRep.end() )
   {
      NRCGenerator* obj_p { iter->second };
      mGeneratorRep.erase( iter );
      delete obj_p;
   }
}

//-----------------------------------------------------------------------------

void NRCGenerator::deleteInstances( void )
{
   std::map<uint8_t, NRCGenerator*>::iterator iter = mGeneratorRep.begin();

   for( ; iter != mGeneratorRep.end(); iter++ )
   {
      delete iter->second;
   }
   mGeneratorRep.clear();
}

//-----------------------------------------------------------------------------

NRCGenerator::NRCGenerator( uint8_t nrc )
   : ukernel::Object(),
     ServiceHandlerUDS( "DIA_UDS_NRC_GENERATOR" ),
     mNRC( nrc )
{
   DIA_TR_INF( "NRCGenerator::NRCGenerator(nrc=0x%02X)", nrc );
}

//-----------------------------------------------------------------------------

NRCGenerator::~NRCGenerator( void )
{
   DIA_TR_INF( "NRCGenerator::~NRCGenerator(nrc=0x%02X)", mNRC );
}

//-----------------------------------------------------------------------------
void NRCGenerator::vProcessRequest( const std::vector<tArgsType>& /*vecArgs*/ )
{
   DIA_TR_SCOPE();

   mpEngine = nullptr;

   if( getInstanceOfEngineManager()->queryEngineServer( DIA_UID_ENGINE_CUSTOMER_UDS, &mpEngine ) != DIA_SUCCESS )
   {
      DIA_TR_ERR( "UNABLE TO RETRIEVE POINTER TO CUSTOMER DIAGNOSIS ENGINE" );

      return;
   }

   // assemble neg response in buffer
   oDiagMsgBuffer().vSetNegResp( mNRC );
   DIA_TR_INF( "SET NEGATIVE RESPONSE CODE 0x%02x", mNRC );

   // emit ResReadyAndQuit
   vResReadyAndQuit();
}

} // namespace engine

} // namespace dia
