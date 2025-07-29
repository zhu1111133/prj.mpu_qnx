/*!
 * \file
 *
 * \brief      Manager for handling adapters
 *
 * \details    Manager for handling adapters
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore
 *
 * \copyright  (c) 2019-2021 Robert Bosch GmbH. All rights reserved.
 */
// project headers
#include "dia_Logger.h"
#include <dia_MicroCore.h>
#include <dia_AdapterManager.h>

// 3rd library headers

// C++ standard library headers
#include <algorithm>
#include <iterator>


namespace dia {

namespace ukernel {

DIA_IMPL_SINGLETON_WITH_SETUP_AND_TEARDOWN( AdapterManager )

// ------------------------------------------------------------------------------------------------

t_AdapterManagerFP g_getInstanceOfAdapterManagerFP = AdapterManager::getInstance;
t_voidFP g_releaseInstanceOfAdapterManagerFP = AdapterManager::deleteInstance;

// ------------------------------------------------------------------------------------------------

void setAdapterManagerFunctionPointers
(
   t_AdapterManagerFP getInstanceOfAdapterManager,
   t_voidFP           releaseInstanceOfAdapterManager
)
{
   DIA_TR_SCOPE();
   g_getInstanceOfAdapterManagerFP     = getInstanceOfAdapterManager;
   g_releaseInstanceOfAdapterManagerFP = releaseInstanceOfAdapterManager;
}

// ------------------------------------------------------------------------------------------------

AdapterManager* getInstanceOfAdapterManager()
{
   return g_getInstanceOfAdapterManagerFP();
}

// ------------------------------------------------------------------------------------------------

void releaseInstanceOfAdapterManager()
{
   return g_releaseInstanceOfAdapterManagerFP();
}

// ------------------------------------------------------------------------------------------------

AdapterManager::AdapterManager()
   : Object(),
     Manager<Adapter, UID>( "AdapterManager" )
{
   DIA_TR_SCOPE();
}

// ------------------------------------------------------------------------------------------------

AdapterManager::~AdapterManager() noexcept
{
   DIA_TR_SCOPE();
   // empty
}

// ------------------------------------------------------------------------------------------------

tDiaResult AdapterManager::setup()
{
   return DIA_SUCCESS;
}

// ------------------------------------------------------------------------------------------------

tDiaResult AdapterManager::tearDown()
{
   DIA_TR_SCOPE();

   //   LockScope lock(mSyncObj);
   //
   //   mInterfaceRep.clear();
   //   mListenerRep.clear();
   //   DIA_IMPL_MAP_REPOSITORY_TEAR_DOWN(IID,NotifierBase,mNotifierRep);

   return DIA_SUCCESS;
}

// ------------------------------------------------------------------------------------------------

//! Adapters don't have dependencies and therefore, no need for dependency handling.
tDiaResult AdapterManager::addAdapters( std::list<std::shared_ptr<Adapter>> const& f_adapters )
{
   DIA_TR_SCOPE();

   std::list<std::shared_ptr<Adapter>> adapterToBeAdded { f_adapters };

   DIA_TR_INF( "Number of adapters to add = = %d", adapterToBeAdded.size() );

   bool done { false };

   do
   {
      DIA_TR_INF( "Loop ..." );

      size_t numObjectsEvaluated { 0U };

      for( auto listIter : adapterToBeAdded )
      {
         std::shared_ptr<Adapter> currentAdapter_sp { listIter };

         if( nullptr != currentAdapter_sp )
         {
            ++numObjectsEvaluated;
            DIA_TR_INF( "PROCESSING ADAPTER %s", currentAdapter_sp->getName().c_str() );

            if( currentAdapter_sp->isReadyForInstallation() )
            {
               continue;
            }
            DIA_TR_INF( "   ##### Adding Adapter %s for installation #####", currentAdapter_sp->getName().c_str() );
            m_adapterRepoPendingForInstallation.push_back( currentAdapter_sp );
            //  std::shared_ptr<Adapter> pEvent =
            //  std::make_shared<Adapter>(std::string("EV_LOAD_INT_SERVERS"),std::shared_ptr<EventHandler>(this));
            currentAdapter_sp->readyForInstallation();
         }
         else
         {
            DIA_TR_ERR( "currentAdapter_sp is a nullptr." );
         }
      }

      if( numObjectsEvaluated == adapterToBeAdded.size() /*!objectsFound*/ )
      {
         done = true;
      }
   } while( !done );

   return DIA_SUCCESS;
}

// ------------------------------------------------------------------------------------------------

tDiaResult AdapterManager::installAdapters()
{
   DIA_TR_SCOPE();

   for( auto listIter = m_adapterRepoPendingForInstallation.begin(); listIter != m_adapterRepoPendingForInstallation.end(); ++listIter )
   {
      DIA_TR_INF( "   ##### Installing Adapter %s #####", ( *listIter )->getName().c_str() );
      tDiaResult const returnValue { ( *listIter )->install() };
      DIA_TR_INF( "   ##### Installation %s !!!#####", ( returnValue == DIA_SUCCESS ) ? "SUCCESSFUL" : "FAILED" );

      if( returnValue == DIA_SUCCESS )
      {
         DIA_TR_INF( "   ##### Adding Adapter %s for activation #####", ( *listIter )->getName().c_str() );
         m_adapterRepoPendingForActivation.push_back( *listIter );
      }
   }
   m_adapterRepoPendingForInstallation.clear();

   return DIA_SUCCESS;
}

// ------------------------------------------------------------------------------------------------

tDiaResult AdapterManager::deinstallAdapters()
{
   DIA_TR_SCOPE();

   for( auto listIter = m_adapterRepo.rbegin(); listIter != m_adapterRepo.rend(); ++listIter )
   {
      DIA_TR_INF( "   ##### Deinstalling Adapter %s #####", listIter->second->getName().c_str() );
      tDiaResult returnValue { listIter->second->deinstall() };
      DIA_TR_INF( "   ##### Deinstallion %s !!!#####", ( returnValue == DIA_SUCCESS ) ? "SUCCESSFUL" : "FAILED" );
   }

   return DIA_SUCCESS;
}

// ------------------------------------------------------------------------------------------------

tDiaResult AdapterManager::activateAdapters()
{
   DIA_TR_SCOPE();

   for( auto listIter = m_adapterRepoPendingForActivation.begin(); listIter != m_adapterRepoPendingForActivation.end(); ++listIter )
   {
      DIA_TR_INF( "   ##### Activating Adapter %s #####", ( *listIter )->getName().c_str() );
      tDiaResult returnValue { ( *listIter )->activate() };
      m_adapterRepo[( *listIter )->getUID()] = ( *listIter );
      DIA_TR_INF( "   ##### Activation %s !!!#####", ( returnValue == DIA_SUCCESS ) ? "SUCCESSFUL" : "FAILED" );
   }
   m_adapterRepoPendingForActivation.clear();

   return DIA_SUCCESS;
}

// ------------------------------------------------------------------------------------------------

tDiaResult AdapterManager::deactivateAdapters()
{
   DIA_TR_SCOPE();

   auto listIter = m_adapterRepo.rbegin();

   for( ; listIter != m_adapterRepo.rend(); ++listIter )
   {
      DIA_TR_INF( "   ##### Deactivating Adapter %s #####", listIter->second->getName().c_str() );
      tDiaResult returnValue { listIter->second->deactivate() };
      DIA_TR_INF( "   ##### Deactivation %s !!!#####", ( returnValue == DIA_SUCCESS ) ? "SUCCESSFUL" : "FAILED" );
   }

   return DIA_SUCCESS;
}

// ------------------------------------------------------------------------------------------------

} // namespace ukernel

} // namespace dia
