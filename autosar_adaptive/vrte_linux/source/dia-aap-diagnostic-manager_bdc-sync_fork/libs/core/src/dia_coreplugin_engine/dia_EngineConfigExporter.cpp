/*!
 * \file
 *
 * \brief      Write engine-confige to fs
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine
 *
 * \copyright  (c) 2012-2021 Robert Bosch GmbH. All rights reserved.
 */

#include <string>
#include <vector>
//#include <fstream>
#include <sstream>
#include <dia_File.h>
#include <dia_EngineServerConfiguration.h>
#include <dia_ServiceAccessInfo.h>
#include "dia_EngineConfigExporter.h"

namespace dia {

namespace engine {

void EngineConfigExporter::convertAccessItem( ServiceAccessInfo const& accessInfo, std::string& res )
{
   DIA_TR_SCOPE();

   res.clear();
   res += std::to_string( accessInfo.getServiceID() ) + " ";
   res += std::to_string( accessInfo.getSubFunctionID() ) + " ";
   res += std::to_string( accessInfo.getSubDIDSize() ) + " ";
   res += std::to_string( accessInfo.getRunLevel() ) + " ";
   std::vector<uint8_t> const& mSessionRep = accessInfo.getSessions();

   res += std::to_string( mSessionRep.size() ) + " ";

   for( auto iter = mSessionRep.begin(); iter != mSessionRep.end(); ++iter )
   {
      res += std::to_string( *iter ) + " ";
   }
   std::vector<UID> const& mSecLevelRep = accessInfo.getSecurityLevels();

   res += std::to_string( mSecLevelRep.size() ) + " ";

   for( auto iter = mSecLevelRep.begin(); iter != mSecLevelRep.end(); ++iter )
   {
      res += std::to_string( *iter ) + " ";
   }
   res += std::to_string( accessInfo.getMinBytes() ) + " ";
   res += std::to_string( accessInfo.getMaxBytes() ) + " ";
   res.pop_back();
}

tDiaResult EngineConfigExporter::exportServices( EngineServerConfiguration const& config, dia::ukernel::File& dstFile )
{
   DIA_TR_SCOPE();
   tDiaResult res = DIA_SUCCESS;

   if( DIA_SUCCESS != dstFile.open( "w" ) )
   {
      return DIA_FAILED;
   }
   std::vector<ServiceAccessInfo const*> accessInfos;

   if( res == DIA_SUCCESS )
   {
      if( DIA_SUCCESS != config.getServiceInfos( accessInfos ) )
      {
         res = DIA_FAILED;
      }
   }

   if( res == DIA_SUCCESS )
   {
      for( auto iter = accessInfos.begin(); iter != accessInfos.end(); ++iter )
      {
         if( nullptr == *iter )
         {
            continue;
         }
         std::string line;
         convertAccessItem( *( *iter ), line );
         DIA_TR_INF( "Exporting service: %s ", line.c_str() );
         dstFile.writeLine( (char*) line.c_str() );
      }
   }
   dstFile.close();

   return res;
}

tDiaResult EngineConfigExporter::exportSubfunctions( EngineServerConfiguration const& config, dia::ukernel::File& dstFile )
{
   DIA_TR_SCOPE();
   tDiaResult res = DIA_SUCCESS;

   DIA_TR_INF( "try open file" );

   if( DIA_SUCCESS != dstFile.open( "w" ) )
   {
      DIA_TR_INF( "open file FAILED" );

      return DIA_FAILED;
   }
   DIA_TR_INF( "open file OK" );
   std::vector<ServiceAccessInfo> accessInfos;

   if( res == DIA_SUCCESS )
   {
      if( DIA_SUCCESS != config.getSubfunctionInfos( accessInfos ) )
      {
         res = DIA_FAILED;
      }
   }

   if( res == DIA_SUCCESS )
   {
      for( auto iter = accessInfos.begin(); iter != accessInfos.end(); ++iter )
      {
         std::string line;
         convertAccessItem( *iter, line );
         DIA_TR_INF( "Exporting subfunction: %s ", line.c_str() );
         dstFile.writeLine( line.c_str() );
      }
   }

   dstFile.close();

   return res;
}

} // engine

} // namespace dia
