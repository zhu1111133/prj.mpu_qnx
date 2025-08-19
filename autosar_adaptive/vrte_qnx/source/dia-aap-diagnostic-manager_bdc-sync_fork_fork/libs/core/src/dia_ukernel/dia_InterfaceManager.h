/*!
 * \file
 *
 * \brief
 *
 * \details    Responsibility:
 *             Manages available interfaces and listener interfaces in the application. Interfaces can be registered or unregistered at the manager.
 *             Also it is possible to query for a certain interface. If no interface pointer is available a null pointer will be returned.
 *
 *             Example:
 *
 *             Hash code generated from GUID {7893E4CA-89F1-4D52-A1DE-660257CE9626} is 0x5f390864

 * \component  Diagnostics
 *
 * \ingroup    dia_ucore
 *
 * \copyright  (c) 2008-2022 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_UCORE_INTERFACE_MANAGER_H_INCLUDED
#define DIA_UCORE_INTERFACE_MANAGER_H_INCLUDED

// project headers
#include <dia_core.h>
#include <dia_Lock.h>
#include <dia_LockScope.h>
#include <dia_Notifier.h>

// 3rd library headers

// C++ standard library headers
#include <map>


namespace dia {

namespace ukernel {

// \todo check if 0 is the proper default value or if we better should use MAX_UINT32 instead
constexpr UID SWCL_DEFAULT_UID { 0U };

/**
 *
 *  \class InterfaceManager
 *
 *  \brief
 *
 *  \details
 *
 *  \component  Diagnostics
 *
 *  \ingroup    dia_ucore
 */
class InterfaceManager
{
   DECL_SINGLETON_CONSTRUCTOR_AND_DESTRUCTOR_WITH_SETUP_AND_TEARDOWN( InterfaceManager );

public:
   //! retrieve an interface pointer via the facade
   template<class _T> tDiaResult queryInterface( _T** f_interface_pp, UID f_swclUid = SWCL_DEFAULT_UID );

   //! uncouple the interface from the provided implementation
   template<class _T> tDiaResult unsetInterface( _T* f_interface_p, UID f_swclUid = SWCL_DEFAULT_UID );

   //! couple the given interface pointer with the given IID
   template<class _T> tDiaResult setInterface( _T* f_interface_p, UID f_swclUid = SWCL_DEFAULT_UID );

   //! retrieve an interface listener pointer via the facade
   template<class _T> tDiaResult queryListener( _T** f_interface_pp, UID f_swclUid = SWCL_DEFAULT_UID );

   //! uncouple the interface from the provided implementation
   template<class _T> tDiaResult unsetInterfaceListener( _T* f_listener_p, UID f_swclUid = SWCL_DEFAULT_UID );

   //! couple the given interface pointer with the given IID
   template<class _T> tDiaResult setInterfaceListener( _T* f_listener_p, UID f_swclUid = SWCL_DEFAULT_UID );

   //! install a notifier for the given interface
   template<class T_Listener, class T_Notifier> tDiaResult setInterfaceNotifier( T_Listener* /*f_interface_p*/, T_Notifier* f_notifier_p, UID f_swclUid = SWCL_DEFAULT_UID );

   template<class T_Listener, class T_Notifier> tDiaResult setInterfaceNotifier( T_Notifier* f_notifier_p, UID f_swclUid = SWCL_DEFAULT_UID );

   //! remove notifier for the given interface
   template<class T_Listener, class T_Notifier> tDiaResult unsetInterfaceNotifier( T_Notifier const* f_notifier_p, UID f_swclUid = SWCL_DEFAULT_UID );

protected:
   //! default constructor
   InterfaceManager();

   //! destructor
   virtual ~InterfaceManager() noexcept;

   //! synchronization object used to synchronize concurrent access from multiple threads
   mutable Lock m_syncObjInterfaces;
   mutable Lock m_syncObjListeners;

   //! repository of interface pointers
   std::map<std::pair<IID, UID>, void*> m_interfaceRep;
   //! repository of listener pointers
   std::map<std::pair<IID, UID>, void*> m_listenerRep;
   //! repository of notifier pointers
   std::map<std::pair<IID, UID>, NotifierBase*> m_notifierRep;
};

InterfaceManager* getInstanceOfInterfaceManager();
void releaseInstanceOfInterfaceManager();

using t_GetInstanceOfInterfaceManagerFP     = InterfaceManager * ( * ) ();
using t_ReleaseInstanceOfInterfaceManagerFP = void ( * ) ();

extern t_GetInstanceOfInterfaceManagerFP     g_getInstanceOfInterfaceManagerFP;
extern t_ReleaseInstanceOfInterfaceManagerFP g_releaseInstanceOfInterfaceManagerFP;

void setInterfaceManagerFunctionPointers(
   t_GetInstanceOfInterfaceManagerFP     getInstanceOfInterfaceManager,
   t_ReleaseInstanceOfInterfaceManagerFP releaseInstanceOfInterfaceManager
   );

// ------------------------------------------------------------------------------------------------

template<class _T> tDiaResult InterfaceManager::queryInterface( _T** f_interface_pp, UID f_swclUid )
{
   LockScope lock( m_syncObjInterfaces );

   if( nullptr == f_interface_pp )
   {
      return DIA_E_INVALID_POINTER;
   }

   std::map<std::pair<IID, UID>, void*>::iterator iter { m_interfaceRep.find( std::pair<IID, UID>( _T::getUID(), f_swclUid ) ) };

   if( iter != m_interfaceRep.end() )
   {
      *f_interface_pp = static_cast<_T*>( m_interfaceRep[std::pair<IID, UID>( _T::getUID(), f_swclUid )] );

      return DIA_SUCCESS;
   }

   *f_interface_pp = nullptr;

   return DIA_E_NOT_FOUND;
}

// ------------------------------------------------------------------------------------------------

template<class _T> tDiaResult InterfaceManager::setInterface( _T* f_interface_p, UID f_swclUid )
{
   LockScope lock( m_syncObjInterfaces );

   if( nullptr == f_interface_p )
   {
      return DIA_E_INVALID_POINTER;
   }

   if( f_interface_p->getUID() != _T::getUID() )
   {
      return DIA_E_INTERFACE_ID_MISMATCH;
   }

   m_interfaceRep[std::pair<IID, UID>( _T::getUID(), f_swclUid )] = static_cast<void*>( f_interface_p );

   return DIA_SUCCESS;
}

// ------------------------------------------------------------------------------------------------

template<class _T> tDiaResult InterfaceManager::unsetInterface( _T* f_interface_p, UID f_swclUid )
{
   LockScope lock( m_syncObjInterfaces );

   if( nullptr == f_interface_p )
   {
      return DIA_E_INVALID_POINTER;
   }

   if( f_interface_p->getUID() != _T::getUID() )
   {
      return DIA_E_INTERFACE_ID_MISMATCH;
   }

   std::map<std::pair<IID, UID>, void*>::iterator iter { m_interfaceRep.find( std::pair<IID, UID>( _T::getUID(), f_swclUid ) ) };

   if( iter != m_interfaceRep.end() )
   {
      if( ( static_cast<void*>( f_interface_p ) == iter->second ) )
      {
         m_interfaceRep.erase( iter );
      }
   }

   return DIA_SUCCESS;
}

// ------------------------------------------------------------------------------------------------

template<class _T> tDiaResult InterfaceManager::queryListener( _T** f_listener_pp, UID f_swclUid )
{
   LockScope lock( m_syncObjListeners );

   if( nullptr == f_listener_pp )
   {
      return DIA_E_INVALID_POINTER;
   }

   std::map<std::pair<IID, UID>, void*>::iterator iter { m_listenerRep.find( std::pair<IID, UID>( _T::getUID(), f_swclUid ) ) };

   if( iter != m_listenerRep.end() )
   {
      *f_listener_pp = static_cast<_T*>( m_listenerRep[std::pair<IID, UID>( _T::getUID(), f_swclUid )] );

      return DIA_SUCCESS;
   }

   *f_listener_pp = nullptr;

   return DIA_E_NOT_FOUND;
}

// ------------------------------------------------------------------------------------------------

template<class _T>
tDiaResult InterfaceManager::setInterfaceListener( _T* f_listener_p, UID f_swclUid )
{
   LockScope scopeLock( m_syncObjListeners );

   if( nullptr == f_listener_p )
   {
      return DIA_E_INVALID_POINTER;
   }

   if( f_listener_p->getUID() != _T::getUID() )
   {
      return DIA_E_INTERFACE_ID_MISMATCH;
   }

   tDiaResult retCode { DIA_SUCCESS };

   std::map<std::pair<IID, UID>, NotifierBase*>::iterator iter { m_notifierRep.find( std::pair<IID, UID>( _T::getUID(), f_swclUid ) ) };

   if( iter != m_notifierRep.end() )
   {
      NotifierBase* notifier_p { iter->second };

      if( nullptr != notifier_p )
      {
         retCode = notifier_p->attachListener( static_cast<void*>( f_listener_p ) );
      }
      else
      {
         DIA_TR_WRN( "notifier_p is a nullptr" );
      }
   }
   else
   {
      NotifierBase* notifier_p { new NotifierBase };

      retCode                                                       = notifier_p->attachListener( static_cast<void*>( f_listener_p ) );
      m_notifierRep[std::pair<IID, UID>( _T::getUID(), f_swclUid )] = notifier_p;
   }

   return retCode;
}

// ------------------------------------------------------------------------------------------------

template<class _T> tDiaResult InterfaceManager::unsetInterfaceListener( _T* f_listener_p, UID f_swclUid )
{
   LockScope lock( m_syncObjListeners );

   if( nullptr == f_listener_p )
   {
      return DIA_E_INVALID_POINTER;
   }

   if( f_listener_p->getUID() != _T::getUID() )
   {
      return DIA_E_INTERFACE_ID_MISMATCH;
   }

   tDiaResult retCode { DIA_SUCCESS };

   std::map<std::pair<IID, UID>, NotifierBase*>::iterator iter { m_notifierRep.find( std::pair<IID, UID>( _T::getUID(), f_swclUid ) ) };

   if( iter != m_notifierRep.end() )
   {
      NotifierBase* notifier_p { iter->second };

      if( nullptr != notifier_p )
      {
         retCode = notifier_p->detachListener( static_cast<void*>( f_listener_p ) );
      }
      else
      {
         DIA_TR_INF( "Notifier is a nullptr" );
      }
   }

   return retCode;
}

// ------------------------------------------------------------------------------------------------

template<class T_Listener, class T_Notifier>
tDiaResult InterfaceManager::setInterfaceNotifier( T_Listener* /*f_interface_p*/, T_Notifier* f_notifier_p, UID f_swclUid )
{
   LockScope lock( m_syncObjListeners );

   if( nullptr == f_notifier_p )
   {
      return DIA_E_INVALID_POINTER;
   }

   if( f_notifier_p->getUID() != T_Listener::getUID() )
   {
      return DIA_E_INTERFACE_ID_MISMATCH;
   }

   NotifierBase*                                          pExistingNotifier { nullptr };
   std::map<std::pair<IID, UID>, NotifierBase*>::iterator iter { m_notifierRep.find( std::pair<IID, UID>( T_Listener::getUID(), f_swclUid ) ) };

   if( iter != m_notifierRep.end() )
   {
      pExistingNotifier = iter->second;
   }

   if( nullptr != pExistingNotifier )
   {
      f_notifier_p->mergeListeners( *pExistingNotifier );
      delete pExistingNotifier;
   }

   m_listenerRep[std::pair<IID, UID>( T_Listener::getUID(), f_swclUid )] = static_cast<void*>( static_cast<T_Listener*>( f_notifier_p ) );
   m_notifierRep[std::pair<IID, UID>( T_Listener::getUID(), f_swclUid )] = f_notifier_p;

   return DIA_SUCCESS;
}

// ------------------------------------------------------------------------------------------------

template<class T_Listener, class T_Notifier>
tDiaResult InterfaceManager::setInterfaceNotifier( T_Notifier* f_notifier_p, UID f_swclUid )
{
   LockScope lock( m_syncObjListeners );

   if( nullptr == f_notifier_p )
   {
      return DIA_E_INVALID_POINTER;
   }

   if( f_notifier_p->getUID() != T_Listener::getUID() )
   {
      return DIA_E_INTERFACE_ID_MISMATCH;
   }

   NotifierBase*                                          pExistingNotifier { nullptr };
   std::map<std::pair<IID, UID>, NotifierBase*>::iterator iter { m_notifierRep.find( std::pair<IID, UID>( T_Listener::getUID(), f_swclUid ) ) };

   if( iter != m_notifierRep.end() )
   {
      pExistingNotifier = iter->second;
   }

   if( nullptr != pExistingNotifier )
   {
      f_notifier_p->mergeListeners( *pExistingNotifier );
      delete pExistingNotifier;
   }

   m_listenerRep[std::pair<IID, UID>( T_Listener::getUID(), f_swclUid )] = static_cast<void*>( static_cast<T_Listener*>( f_notifier_p ) );
   m_notifierRep[std::pair<IID, UID>( T_Listener::getUID(), f_swclUid )] = f_notifier_p;

   return DIA_SUCCESS;
}

// ------------------------------------------------------------------------------------------------

template<class T_Listener, class T_Notifier>
tDiaResult InterfaceManager::unsetInterfaceNotifier( T_Notifier const* f_notifier_p, UID f_swclUid )
{
   LockScope lock( m_syncObjListeners );

   if( nullptr == f_notifier_p )
   {
      return DIA_E_INVALID_POINTER;
   }

   if( f_notifier_p->getUID() != T_Listener::getUID() )
   {
      return DIA_E_INTERFACE_ID_MISMATCH;
   }

   tDiaResult ret { DIA_SUCCESS };

   if( 0U == m_listenerRep.erase( std::pair<IID, UID>( T_Listener::getUID(), f_swclUid ) ) )
   {
      DIA_TR_ERR( "m_listenerRep.erase() failed." );
      ret = DIA_FAILED;
   }

   if( 0U == m_notifierRep.erase( std::pair<IID, UID>( T_Listener::getUID(), f_swclUid ) ) )
   {
      DIA_TR_ERR( "m_listenerRep.erase() failed." );
      ret = DIA_FAILED;
   }

   return ret;
}

// ------------------------------------------------------------------------------------------------

template<class _T> tDiaResult queryInterface( _T** f_interface_pp, UID f_swclUid = SWCL_DEFAULT_UID )
{
   tDiaResult returnValue { DIA_FAILED };
   auto       interfaceManager_p = getInstanceOfInterfaceManager();

   if( nullptr != interfaceManager_p )
   {
      returnValue = interfaceManager_p->queryInterface<_T>( f_interface_pp, f_swclUid );
   }

   return returnValue;
}

// ------------------------------------------------------------------------------------------------

template<class _T> tDiaResult queryListener( _T** f_listener_pp, UID f_swclUid = SWCL_DEFAULT_UID )
{
   tDiaResult returnValue { DIA_FAILED };
   auto       interfaceManager_p = getInstanceOfInterfaceManager();

   if( nullptr != interfaceManager_p )
   {
      returnValue = interfaceManager_p->queryListener<_T>( f_listener_pp, f_swclUid );
   }

   return returnValue;
}

// ------------------------------------------------------------------------------------------------

template<class _T> tDiaResult setInterface( _T* f_interface_p, UID f_swclUid = SWCL_DEFAULT_UID )
{
   tDiaResult        returnValue { DIA_FAILED };
   InterfaceManager* interfaceManager_p { getInstanceOfInterfaceManager() };

   if( nullptr != interfaceManager_p )
   {
      returnValue = interfaceManager_p->setInterface<_T>( f_interface_p, f_swclUid );
   }
   else
   {
      DIA_TR_ERR( "interfaceManager_p points to nullptr" );
   }

   return returnValue;
}

// ------------------------------------------------------------------------------------------------

template<class _T> tDiaResult unsetInterface( _T* f_interface_p, UID f_swclUid = SWCL_DEFAULT_UID )
{
   tDiaResult        returnValue { DIA_FAILED };
   InterfaceManager* interfaceManager_p { getInstanceOfInterfaceManager() };

   if( nullptr != interfaceManager_p )
   {
      returnValue = interfaceManager_p->unsetInterface<_T>( f_interface_p, f_swclUid );
   }
   else
   {
      DIA_TR_ERR( "interfaceManager_p points to nullptr" );
   }

   return returnValue;
}

// ------------------------------------------------------------------------------------------------

template<class _T> tDiaResult setInterfaceListener( _T* f_listener_p, UID f_swclUid = SWCL_DEFAULT_UID )
{
   tDiaResult        returnValue { DIA_FAILED };
   InterfaceManager* interfaceManager_p { getInstanceOfInterfaceManager() };

   if( nullptr != interfaceManager_p )
   {
      returnValue = interfaceManager_p->setInterfaceListener<_T>( f_listener_p, f_swclUid );
   }
   else
   {
      DIA_TR_ERR( "interfaceManager_p points to nullptr" );
   }

   return returnValue;
}

// ------------------------------------------------------------------------------------------------

template<class _T> tDiaResult unsetInterfaceListener( _T* f_listener_p, UID f_swclUid = SWCL_DEFAULT_UID )
{
   tDiaResult        returnValue { DIA_FAILED };
   InterfaceManager* interfaceManager_p { getInstanceOfInterfaceManager() };

   if( nullptr != interfaceManager_p )
   {
      returnValue = interfaceManager_p->unsetInterfaceListener<_T>( f_listener_p, f_swclUid );
   }
   else
   {
      DIA_TR_ERR( "interfaceManager_p points to nullptr" );
   }

   return returnValue;
}

// ------------------------------------------------------------------------------------------------

template<class _T, class T_Listener, class T_Notifier>
tDiaResult assignInterfaceAndNotifier( _T* f_interface_p, UID f_swclUid = SWCL_DEFAULT_UID )
{
   if( nullptr == f_interface_p )
   {
      return DIA_E_INVALID_POINTER;
   }

   tDiaResult retCode { getInstanceOfInterfaceManager()->setInterface<_T>( f_interface_p ) };

   if( retCode == DIA_SUCCESS )
   {
      T_Notifier* notifier_p { new T_Notifier };
      retCode = getInstanceOfInterfaceManager()->setInterfaceNotifier<T_Listener, T_Notifier>( notifier_p, notifier_p, f_swclUid );

      if( retCode != DIA_SUCCESS )
      {
         DIA_TR_ERR( "FAILED TO INSTALL NOTIFIER FOR INTERFACE LISTENER (ERRCODE = 0x%08x, IID = 0x%08x, SWCLID =  0x%08x)", retCode, T_Listener::getUID(), f_swclUid );
      }
   }
   else
   {
      DIA_TR_ERR( "FAILED TO ASSIGN INSTANCE OF INTERFACE (ERRCODE = 0x%08x, IID = 0x%08x, SWCLID =  0x%08x)", retCode, _T::getUID(), f_swclUid );
   }

   return retCode;
}

// ------------------------------------------------------------------------------------------------

template<class T_Listener, class T_Notifier>
tDiaResult assignNotifier( UID f_swclUid = SWCL_DEFAULT_UID )
{
   T_Notifier* notifier_p { new T_Notifier };
   tDiaResult  retCode { getInstanceOfInterfaceManager()->setInterfaceNotifier<T_Listener, T_Notifier>( notifier_p, notifier_p, f_swclUid ) };

   if( retCode != DIA_SUCCESS )
   {
      DIA_TR_ERR( "FAILED TO INSTALL NOTIFIER FOR INTERFACE LISTENER (ERRCODE = 0x%08x, IID = 0x%08x, SWCLID =  0x%08x)", retCode, T_Listener::getUID(), f_swclUid );
      // since adding was not successful we need to delete pointer to avoid memory leak
      delete notifier_p;
   }

   return retCode;
}

} // namespace ukernel

} // namespace dia

#endif // DIA_UCORE_INTERFACE_MANAGER_H_INCLUDED
