/*!
 * \file
 *
 * \brief CRbDiagDTCInformationManager class implementation
 *
 * \copyright (c) 2022 Robert Bosch GmbH. All rights reserved.
 */

#include <map>
#include <dia_DemEventMemory.h>
#include <dia_InterfaceManager.h>
#include <dia/vrteplugin/rbdiag/eventmanagement/CRbDiagDTCInformationManager.h>

namespace dia {

namespace vrteplugin {

namespace rbdiag {

namespace eventmanagement {

CRbDiagDTCInformationManager::CRbDiagDTCInformationManager( dia::ukernel::ConfigurationManager const& f_configurationManager )
{
   DIA_TR_SCOPE();

   initDTCInformationManager( f_configurationManager );
}

void CRbDiagDTCInformationManager::initDTCInformationManager( dia::ukernel::ConfigurationManager const& f_configurationManager )
{
   DIA_TR_SCOPE();
   tDiaResult retCode { ukernel::setInterfaceListener<IDemEventStatusListener>( this ) };

   if( retCode != DIA_SUCCESS )
   {
      DIA_TR_ERR( "setInterfaceListener() failed." );

      return;
   }

   std::vector<std::string> daemonConfigPath { "DAEMON_CFG" };
   auto                     daemonConfigItem { f_configurationManager.queryConfigurationItem( daemonConfigPath ) };

   if( nullptr == daemonConfigItem )
   {
      DIA_TR_ERR( "daemonConfigItem is nullptr." );

      return;
   }

   std::shared_ptr<const ARADIAGDFlatBuffer::ARADIAGDEcuCfg> flatBufferPtr;

   (void) daemonConfigItem->getAttributeByID( "FlatBufferPointer", flatBufferPtr );

   if( nullptr == flatBufferPtr )
   {
      DIA_TR_ERR( "flatBufferPtr is nullptr." );

      return;
   }

   auto eventManagement { flatBufferPtr->dia_vrteplugin_rbdiag_eventmanagement() };

   if( nullptr == eventManagement )
   {
      DIA_TR_ERR( "eventManagement is nullptr." );

      return;
   }

   if( nullptr == eventManagement->Get( 0 )->dtcInformations() )
   {
      DIA_TR_DBG( "dtcInformations is nullptr." );

      return;
   }

   for( auto dtcInfo : *eventManagement->Get( 0 )->dtcInformations() )
   {
      auto memoryId { dtcInfo->memoryId() };

      if( nullptr == memoryId )
      {
         DIA_TR_WRN( "dtcInformations memoryId is nullptr." );
         continue;
      }

      uint16_t              memID;
      std::vector<uint32_t> DTCs;

      auto result = collectEventMemoryInformation( *dtcInfo, &memID, &DTCs );

      if( dia::DIA_SUCCESS != result )
      {
         DIA_TR_WRN( "there is no EventMemory named memoryId=%s.", memoryId->str() );
         continue;
      }
      DIA_TR_INF( "create dtcInformations : memoryId is %s(0x%x)", memoryId->str(), memID );

      std::unique_ptr<CRbDiagDTCInformationSkeleton> pDTCInfoSkeleton { std::make_unique<CRbDiagDTCInformationSkeleton>( memoryId->str(), memID, DTCs ) };

      m_dtcInformations.insert( std::pair<uint16_t, std::unique_ptr<CRbDiagDTCInformationSkeleton>>( memID, std::move( pDTCInfoSkeleton ) ) );
   }

   return;
}

tDiaResult CRbDiagDTCInformationManager::collectEventMemoryInformation( const ARADIAGDFlatBuffer::DtcInformation& f_dtcInforCfg, uint16_t* const f_memID, std::vector<uint32_t>* const f_DTCs )
{
   DIA_TR_SCOPE();

   auto memoryKind { f_dtcInforCfg.memoryKind() };

   if( nullptr == memoryKind )
   {
      DIA_TR_WRN( "dtcInformations memoryKind is nullptr." );

      return dia::DIA_FAILED;
   }

   auto     udsMemoryIdCfg { f_dtcInforCfg.udsMemoryId() };
   uint16_t udsMemoryID { dia::dem::DEM_PRIMARY_MEMORY_ID };

   if( dia::dem::DEM_MEMORY_DESTINATION_USER_DEFINED == memoryKind->str() )
   {
      if( dia::dem::DEM_USER_DEFINED_MEMORY_ID <= udsMemoryIdCfg )
      {
         DIA_TR_WRN( "dtcInformations udsMemoryIdCfg is invalid." );

         return dia::DIA_FAILED;
      }

      udsMemoryID = static_cast<uint16_t>( udsMemoryIdCfg | dia::dem::DEM_USER_DEFINED_MEMORY_ID );
   }

   *f_memID = udsMemoryID;

   if( nullptr == f_dtcInforCfg.dtcCodes() )
   {
      DIA_TR_WRN( "dtcInformations dtcCodes is nullptr." );

      return dia::DIA_FAILED;
   }

   for( auto dtcCode : *f_dtcInforCfg.dtcCodes() )
   {
      f_DTCs->push_back( dtcCode->dtc() );
   }

   return dia::DIA_SUCCESS;
}

CRbDiagDTCInformationManager::~CRbDiagDTCInformationManager()
{
   DIA_TR_SCOPE();

   (void) ukernel::unsetInterfaceListener<IDemEventStatusListener>( this );

   m_dtcInformations.clear();
}

dia::tDiaResult CRbDiagDTCInformationManager::activate()
{
   DIA_TR_SCOPE();

   for( auto& item : m_dtcInformations )
   {
      // Collect initial DTC status
      item.second->updateDTCStatus();

      // Offer service
      (void) item.second->OfferService();
      DIA_TR_INF( "offering service for the available instance id's" );
      DIA_TR_INF( "Instances %s", item.second->getInstanceId().c_str() );
   }

   return dia::DIA_SUCCESS;
}

dia::tDiaResult CRbDiagDTCInformationManager::deactivate()
{
   DIA_TR_SCOPE();

   for( auto& item : m_dtcInformations )
   {
      // Stop offer service
      (void) item.second->StopOfferService();
   }

   return dia::DIA_SUCCESS;
}

void CRbDiagDTCInformationManager::onSendChangedEventRecords( uint16_t const f_memID, std::vector<std::shared_ptr<dem::EventRecord>> const& f_changedRecords )
{
   DIA_TR_SCOPE();

   auto iterator { m_dtcInformations.find( f_memID ) };

   if( iterator != m_dtcInformations.end() )
   {
      iterator->second->onDTCStatusChanged( f_changedRecords );
   }
   else
   {
      DIA_TR_WRN( "Unknown memoryID (memID=0x%x).", f_memID );
   }
}

} // namespace eventmanagement

} // namespace rbdiag

} // namespace vrteplugin

} // namespace dia
