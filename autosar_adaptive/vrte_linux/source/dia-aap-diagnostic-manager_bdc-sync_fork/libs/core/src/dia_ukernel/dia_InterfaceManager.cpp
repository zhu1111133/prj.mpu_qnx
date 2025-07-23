/*!
 * \file
 *
 * \brief      Definition of the facade for the system adapter package.
 *
 * \details    Definition of the facade for the system adapter package. The facade acts as
 *             the single single entrypoint to the set of available system adapters
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore
 *
 * \copyright  (c) 2008-2022 Robert Bosch GmbH. All rights reserved.
 */
// project headers
#include "dia_InterfaceManager.h"

// 3rd library headers

// C++ standard library headers
#include <cstring>


namespace dia {

namespace ukernel {

DIA_IMPL_SINGLETON_WITH_SETUP_AND_TEARDOWN( InterfaceManager )

t_GetInstanceOfInterfaceManagerFP g_getInstanceOfInterfaceManagerFP { InterfaceManager::getInstance };
t_ReleaseInstanceOfInterfaceManagerFP g_releaseInstanceOfInterfaceManagerFP { InterfaceManager::deleteInstance };

// ------------------------------------------------------------------------------------------------

void setInterfaceManagerFunctionPointers(
   t_GetInstanceOfInterfaceManagerFP     getInstanceOfInterfaceManager,
   t_ReleaseInstanceOfInterfaceManagerFP releaseInstanceOfInterfaceManager
   )
{
   g_getInstanceOfInterfaceManagerFP     = getInstanceOfInterfaceManager;
   g_releaseInstanceOfInterfaceManagerFP = releaseInstanceOfInterfaceManager;
}

// ------------------------------------------------------------------------------------------------

InterfaceManager* getInstanceOfInterfaceManager()
{
   return g_getInstanceOfInterfaceManagerFP();
}

void releaseInstanceOfInterfaceManager()
{
   return g_releaseInstanceOfInterfaceManagerFP();
}

// ------------------------------------------------------------------------------------------------

InterfaceManager::InterfaceManager()
   : m_syncObjInterfaces( "dia::InterfaceManager_Interface_LK" ),
     m_syncObjListeners( "dia::InterfaceManager_Listener_LK" )
{
   DIA_TR_SCOPE();
}

// ------------------------------------------------------------------------------------------------

InterfaceManager::~InterfaceManager() noexcept
{
   DIA_TR_SCOPE();
   // empty
}

// ------------------------------------------------------------------------------------------------

tDiaResult InterfaceManager::setup()
{
   return DIA_SUCCESS;
}

// ------------------------------------------------------------------------------------------------

tDiaResult InterfaceManager::tearDown()
{
   DIA_TR_SCOPE();

   {
      LockScope scopeLock( m_syncObjInterfaces );
      m_interfaceRep.clear();
   }

   {
      LockScope scopeLock( m_syncObjListeners );
      m_listenerRep.clear();

      if( !m_notifierRep.empty() )
      {
         for( auto iter = m_notifierRep.begin(); iter != m_notifierRep.end(); ++iter )
         {
            delete iter->second;
            iter->second = nullptr;
         }
         m_notifierRep.clear();
      }
   }

   return DIA_SUCCESS;
}

} // namespace ukernel

} // namespace dia
