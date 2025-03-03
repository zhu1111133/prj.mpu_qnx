/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine_UT
 *
 * \copyright  (c) 2015-2019 Robert Bosch GmbH. All rights reserved.
 */

#include <limits.h>

#include "dia_MockNRCGenerator.h"
#include <dia_NRCGenerator.h>
#include <dia_MockFactory.h>

namespace dia {

namespace engine {

uint32_t
   cnt_MockNRCGenerator_destructor = 0;

bool
dia_MockNRCGenerator::preventSingletonCreation = false;

bool
dia_MockNRCGenerator::useMockObject = false;


/* Implementation of singleton class with uint8_t parameter */

std::map<uint8_t, dia_MockNRCGenerator*> dia_MockNRCGenerator::mMockGeneratorRep;

dia_MockNRCGenerator* dia_MockNRCGenerator::getInstance( tDiaResult errCode )
{
   DIA_TR_SCOPE();
   DIA_TR_INF( "dia_MockNRCGenerator::getInstance errCode=0x%08X", errCode );
   uint8_t nrc = ukernel::getInstanceOfFactory()->makeNRC( errCode );

   // check for existing instance and return its address if instance is found
   std::map<uint8_t, dia_MockNRCGenerator*>::iterator iter = mMockGeneratorRep.find( nrc );

   if( iter != mMockGeneratorRep.end() )
   {
      return iter->second;
   }

   dia_MockNRCGenerator* pHandler = new dia_MockNRCGenerator( nrc );

   mMockGeneratorRep[nrc] = pHandler;

   return pHandler;
}

void dia_MockNRCGenerator::deleteInstance( tDiaResult errCode )
{
   DIA_TR_SCOPE();
   DIA_TR_INF( "dia_MockNRCGenerator::deleteInstance errCode=0x%08X", errCode );
   uint8_t nrc = ukernel::getInstanceOfFactory()->makeNRC( errCode );

   // check for existing instance and return its address if instance is found
   std::map<uint8_t, dia_MockNRCGenerator*>::iterator iter = mMockGeneratorRep.find( nrc );

   if( iter != mMockGeneratorRep.end() )
   {
      dia_MockNRCGenerator* pObj = iter->second;
      DIA_TR_INF( "dia_MockNRCGenerator::deleteInstance delete this=0x%08X", pObj );
      mMockGeneratorRep.erase( iter );
      delete pObj;
      pObj = nullptr;
   }
}

ServiceHandler* UTgetInstanceOfNRCGenerator( tDiaResult errCode )
{
   DIA_TR_INF( "getInstanceOfNRCGenerator in dia_MockNRCGenerator.cpp nrc=0x%08X", errCode );

   if( dia_MockNRCGenerator::useMockObject )
   {
      return (dia_MockNRCGenerator::preventSingletonCreation) ? 0 : ( dia_MockNRCGenerator::getInstance( errCode ) );
   }

   return NRCGenerator::getInstance( errCode );
}

void UTreleaseInstanceOfNRCGenerator( tDiaResult errCode )
{
   DIA_TR_INF( "releaseInstanceOfNRCGenerator in dia_MockNRCGenerator.cpp nrc=0x%08X", errCode );

   if( dia_MockNRCGenerator::useMockObject )
   {
      dia_MockNRCGenerator::deleteInstance( errCode );
   }
   else
   {
      NRCGenerator::deleteInstance( errCode );
   }
}

} // namespace engine

} // namespace dia
