/*!
 * \file
 *
 * \brief      Handler to write out general information for the DEM
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_dem_base
 *
 * \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
 */

#include <dia_GeneralDemInformationHandler.h>
#include <dia_utilities.h>
#include <dia_DemOperationCycleManager.h>


namespace dia {

namespace dem {

tDiaResult GeneralDemInformationHandler::writeDemInfoFile()
{
   return persistence::PersistenceManager::getInstance()->save( shared_from_this(), m_GeneralDemInformationFilename, true );
}

// ----------------------------------------------------------------------------

void GeneralDemInformationHandler::save( std::vector<uint8_t>& f_db )
{
   DIA_TR_SCOPE();

   // VERSION INFO
   std::vector<uint8_t> versionStrVec { ukernel::utils::string2vector( m_DemPersistenceLayoutVersion ) };

   // Version:
   // --> size value (64 Bit)
   // --> data value (size * 8 Bit)
   persistence::IPersistentObject::serialise( f_db, versionStrVec );
   DIA_TR_INF( "Version String:       %s ", m_DemPersistenceLayoutVersion );

   // OperationCycle
   auto                                              opManager = getInstanceOfDemOperationCycleManager();
   std::map<UID, std::shared_ptr<DemOperationCycle>> repoOpCycles;

   if( nullptr != opManager )
   {
      repoOpCycles = opManager->getPlugins();
   }
   else
   {
      DIA_TR_WRN( "getInstanceOfDemOperationCycleManager() failed." );
   }

   char        buffer[80U] {};
   std::time_t rawtime { std::time( nullptr ) };

   if( static_cast<std::time_t>( -1 ) == rawtime )
   {
      DIA_TR_ERR( "rawtime is invalid." );
   }
   std::tm* timeinfo_p { std::localtime( &rawtime ) };

   if( nullptr != timeinfo_p )
   {
      (void) std::strftime( buffer, sizeof( buffer ), "%Y-%m-%d-%H-%M-%S", timeinfo_p );
   }
   else
   {
      DIA_TR_ERR( "timeinfo_p is nullptr" );
   }

   std::string          timestampStr( buffer );
   std::vector<uint8_t> timestampStrVec { ukernel::utils::string2vector( timestampStr ) };

   // Timestamp:
   // --> size value (64 Bit)
   // --> data value (size * 8 Bit)
   persistence::IPersistentObject::serialise( f_db, timestampStrVec );
   DIA_TR_INF( " Timestamp            %s ", timestampStr );

   persistence::IPersistentObject::serialise( f_db, getDemPersistenceState() );
   DIA_TR_INF( " Write Code           %u ", getDemPersistenceState() );

   // Number of OpCycles:
   // --> size value (64 Bit)
   persistence::IPersistentObject::serialise( f_db, repoOpCycles.size() );
   DIA_TR_INF( " #OpCycles            %zu ", repoOpCycles.size() );

   for( auto const& item : repoOpCycles )
   {
      DIA_TR_INF( " -----------------------" );
      // Operation Cycle UID
      // --> uint32_t
      persistence::IPersistentObject::serialise( f_db, item.second->getUID() );
      DIA_TR_INF( "   UID                  %u ", item.second->getUID() );
      DIA_TR_INF( "   Name (not stored)    %s ", item.second->getName() );
      DIA_TR_INF( "   Is Active            %u ", static_cast<uint32_t>( item.second->operationCycleIsActive() ) );
      // Operation Cycle Status
      // --> uint8_t
      persistence::IPersistentObject::serialise( f_db, static_cast<uint8_t>( item.second->operationCycleIsActive() ) );
   }
}

// ----------------------------------------------------------------------------

tDiaResult GeneralDemInformationHandler::clearDemInfoFile()
{
   tDiaResult res { DIA_FAILED };
   auto       persistManager = persistence::getInstanceOfPersistenceManager();

   if( nullptr != persistManager )
   {
      std::vector<uint8_t> writeToFile;
      res = persistManager->save( writeToFile, m_GeneralDemInformationFilename );
   }
   else
   {
      DIA_TR_WRN( "getInstanceOfPersistenceManager() failed." );
   }

   return res;
}

// ----------------------------------------------------------------------------

tDiaResult GeneralDemInformationHandler::loadDemInfoFile()
{
   DIA_TR_SCOPE();

   return persistence::getInstanceOfPersistenceManager()->load( shared_from_this(), m_GeneralDemInformationFilename );
}

// ----------------------------------------------------------------------------

std::vector<uint8_t>::iterator GeneralDemInformationHandler::load( std::vector<uint8_t>& f_source, std::vector<uint8_t>::iterator f_it )
{
   DIA_TR_SCOPE();

   if( !f_source.empty() )
   {
      std::vector<uint8_t> versionByte;
      f_it = persistence::IPersistentObject::deserialise( versionByte, f_source, f_it );
      DIA_TR_INF( "Version byte length %u", versionByte.size() );

      std::string versionStr = ukernel::utils::vector2string( versionByte );
      DIA_TR_INF( "Version: %s", versionStr );

      std::vector<uint8_t> timestampByte;
      f_it = persistence::IPersistentObject::deserialise( timestampByte, f_source, f_it );
      DIA_TR_INF( "Timestamp byte length %u", timestampByte.size() );

      std::string timestampStr = ukernel::utils::vector2string( timestampByte );
      DIA_TR_INF( "Timestamp: %s", timestampStr );

      tDiaResult demPersistenceCode { DIA_FAILED };
      f_it = persistence::IPersistentObject::deserialise( demPersistenceCode, f_source, f_it );
      DIA_TR_INF( "#Write Status:     %u", demPersistenceCode );
      setDemPersistenceState( demPersistenceCode );

      size_t numOpCycles { 0U };
      f_it = persistence::IPersistentObject::deserialise( numOpCycles, f_source, f_it );
      DIA_TR_INF( "#OperationCycles:     %zu", numOpCycles );

      auto opManager = getInstanceOfDemOperationCycleManager();

      for( size_t i { 0U }; i < numOpCycles; ++i)
      {
         UID opUID { 0U };
         f_it = persistence::IPersistentObject::deserialise( opUID, f_source, f_it );
         DIA_TR_INF( "  UID:       0x%x (%u)", opUID, opUID );
         uint8_t opState { 0U };
         f_it = persistence::IPersistentObject::deserialise( opState, f_source, f_it );
         DIA_TR_INF( "  Is Active  %u ", static_cast<uint32_t>( opState ) );

         if( f_source.end() == f_it )
         {
            DIA_TR_WRN( "source buffer was not big enough to load %lu operation cycles. We stopped loading after %lu cylces", numOpCycles, i );
            break;
         }

         if( opState )
         {
            /* Mark the operation cycle as active instead of starting the operation cycle
               because operation cycle start leads to change the status in event memory entries */
            DIA_TR_INF( "  Setting operation cycle active 0x%x (%u)", opUID, opUID );
            opManager->setOperationCycleActive( opUID );
         }
      }
   }
   else
   {
      DIA_TR_INF( "loading empty string" );
   }

   return f_it;
}

} // namespace dem

} // namespace dia
