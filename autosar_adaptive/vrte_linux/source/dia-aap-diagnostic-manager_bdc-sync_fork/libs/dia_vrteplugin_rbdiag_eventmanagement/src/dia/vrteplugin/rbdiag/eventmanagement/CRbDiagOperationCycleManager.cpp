/*!
 * \file
 *
 * \brief CRbDiagOperationCycleManager class implementation
 *
 * \copyright (c) 2022 Robert Bosch GmbH. All rights reserved.
 */

#include <dia_DemOperationCycle.h>
#include <bosch/vrte/dia/rb_diag_eventmanagement/ara_com/operationcycle/crbdiagoperationcycle_skeleton.h>
#include <dia/vrteplugin/rbdiag/eventmanagement/CRbDiagOperationCycleManager.h>
#include <aradiagd_flatcfg_generated.h>

namespace dia {

namespace vrteplugin {

namespace rbdiag {

namespace eventmanagement {

CRbDiagOperationCycleManager::CRbDiagOperationCycleManager( dia::ukernel::ConfigurationManager& f_configurationManager )
   : ukernel::Object(),
     ukernel::Listener(),
     dem::IDemOperationCycleListener(),
     m_pDemOpCycMgr{ dem::getInstanceOfDemOperationCycleManager() }
{
   DIA_TR_SCOPE();

   initOperationCycleManager( f_configurationManager );
}

void CRbDiagOperationCycleManager::initOperationCycleManager( dia::ukernel::ConfigurationManager& f_configurationManager )
{
   DIA_TR_SCOPE();
   tDiaResult retCode { DIA_FAILED };

   if( nullptr == m_pDemOpCycMgr )
   {
      DIA_TR_ERR( "m_pDemOpCycMgr is nullptr." );

      return;
   }

   (void) m_pDemOpCycMgr->addListener( this );

   std::vector<std::string>                                  daemonConfigPath { "DAEMON_CFG" };
   auto                                                      daemonConfigItem { f_configurationManager.queryConfigurationItem( daemonConfigPath ) };
   std::shared_ptr<const ARADIAGDFlatBuffer::ARADIAGDEcuCfg> flatBufferPtr;

   if( nullptr == daemonConfigItem )
   {
      DIA_TR_ERR( "daemonConfigItem is nullptr." );

      return;
   }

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

   if( nullptr == eventManagement->Get( 0 )->operationCycles() )
   {
      DIA_TR_ERR( "operationCycles is nullptr." );

      return;
   }

   for( auto opcycle : *eventManagement->Get( 0 )->operationCycles() )
   {
      auto opcycname { opcycle->operationCycleName() };

      if( nullptr != opcycname )
      {
         std::shared_ptr<dem::DemOperationCycle>        pDemOpCyc { std::make_shared<dem::DemOperationCycle>( opcycname->str() ) };
         UID                                            uid { pDemOpCyc->getUID() };
         std::unique_ptr<CRbDiagOperationCycleSkeleton> pOpCycSkeleton = std::make_unique<CRbDiagOperationCycleSkeleton>( uid, opcycname->str() );

         m_operationCycles.insert( std::pair<UID, std::unique_ptr<CRbDiagOperationCycleSkeleton>>( uid, std::move( pOpCycSkeleton ) ) );

         retCode = m_pDemOpCycMgr->addOperationCycle( pDemOpCyc );

         if( DIA_SUCCESS == retCode )
         {
            m_pDemOpCycMgr->setOperationCycleActive( uid );
         }
      }
      else
      {
         DIA_TR_ERR( "opcycname is nullptr." );
      }
   }
}

CRbDiagOperationCycleManager::~CRbDiagOperationCycleManager()
{
   DIA_TR_SCOPE();

   if( nullptr == m_pDemOpCycMgr )
   {
      DIA_TR_ERR( "m_pDemOpCycMgr is nullptr." );
   }
   else
   {
      (void) m_pDemOpCycMgr->removeListener( this );

      for( auto& item : m_operationCycles )
      {
         (void) m_pDemOpCycMgr->removeOperationCycle( item.first );
      }

      m_operationCycles.clear();
   }
}

dia::tDiaResult CRbDiagOperationCycleManager::activate()
{
   DIA_TR_SCOPE();

   for( auto& item : m_operationCycles )
   {
      (void) item.second->OfferService();
      DIA_TR_INF( "offering service for the available instance id's" );
      DIA_TR_INF( "Instances %s", item.second->getOperationCycleName().c_str() );
   }

   return dia::DIA_SUCCESS;
}

dia::tDiaResult CRbDiagOperationCycleManager::deactivate()
{
   DIA_TR_SCOPE();

   for( auto& item : m_operationCycles )
   {
      (void) item.second->StopOfferService();
   }

   return dia::DIA_SUCCESS;
}

void CRbDiagOperationCycleManager::onOperationStateChange( const UID /*f_uid*/, const uint8_t /*f_state*/ )
{
   DIA_TR_SCOPE();
   /* Notification handling via Start listeners */
}

void CRbDiagOperationCycleManager::onOperationCycleStart( const UID f_uid )
{
   DIA_TR_SCOPE();

   /*Operation cycle started at core*/
   auto iterator { m_operationCycles.find( f_uid ) };

   if( iterator != m_operationCycles.end() )
   {
      OperationCycleStateKeyType state { OperationCycleStateKeyType::kStart };
      iterator->second->onOperationStateChange( state );
   }
   else
   {
      DIA_TR_WRN( "Unknown UID: 0x%x (%u)", f_uid, f_uid );
   }
}

void CRbDiagOperationCycleManager::onOperationCycleEnd( const UID /*f_uid*/ )
{
   DIA_TR_SCOPE();
   /*Operation cycle ended at core*/
}

} // namespace eventmanagement

} // namespace rbdiag

} // namespace vrteplugin

} // namespace dia
