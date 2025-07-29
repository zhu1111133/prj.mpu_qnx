/*!
 * \file
 *
 * \brief      Template class used to broadcast notification to a defined set of listeners
 *
 * \details    Template class used to broadcast notification to a defined set of listeners
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore
 *
 * \copyright  (c) 2011-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
// project headers
#include <dia_core.h>
#include <dia_Notifier.h>

// 3rd library headers

// C++ standard library headers
#include <algorithm>

namespace dia {

namespace ukernel {

// ----------------------------------------------------------------------------

void NotifierBase::clear()
{
   mListenerRep.clear();
}

// ----------------------------------------------------------------------------

tDiaResult NotifierBase::attachListener( void* pListener )
{
   DIA_TR_SCOPE();

   if( nullptr == pListener )
   {
      return DIA_E_INVALID_POINTER;
   }

   std::list<void*>::iterator currentListenerIterator { std::find( mListenerRep.begin(), mListenerRep.end(), pListener ) };

   if( currentListenerIterator == mListenerRep.end() )
   {
      // the listener doesn't exist in the ListenerRepository => add it to the Repository
      mListenerRep.push_back( pListener );

      return DIA_SUCCESS;
   }

   return DIA_E_ALREADY_EXISTS;
}

//-----------------------------------------------------------------------------

tDiaResult NotifierBase::detachListener( void* pListener )
{
   DIA_TR_SCOPE();

   if( nullptr == pListener )
   {
      return DIA_E_INVALID_POINTER;
   }

   std::list<void*>::iterator currentListenerIterator { std::find( mListenerRep.begin(), mListenerRep.end(), pListener ) };

   if( currentListenerIterator != mListenerRep.end() )
   {
      // the listener exists in the ListenerRepository => delete it
      mListenerRep.erase( currentListenerIterator );

      return DIA_SUCCESS;
   }

   return DIA_E_NOT_FOUND;
}

//-----------------------------------------------------------------------------

void NotifierBase::mergeListeners( const NotifierBase& f_Notifier )
{
   DIA_TR_SCOPE();

   const std::list<void*>& listOfListenersFromNotifier { f_Notifier.getListeners() };

   // iterate over the listeners from notifier
   for( auto curListenerFromNotif : listOfListenersFromNotifier )
   {
      if( nullptr == ( curListenerFromNotif ) )
      {
         continue;
      }

      // search currentListener in ListenerRepository
      std::list<void*>::iterator curListenerFromNotifListenerRepo { std::find( mListenerRep.begin(), mListenerRep.end(), curListenerFromNotif ) };

      if( curListenerFromNotifListenerRepo == mListenerRep.end() )
      {
         // curListenerFromNotif does not exist in ListenerRepository => add it
         mListenerRep.push_back( curListenerFromNotif );
      }
   }
}

//-----------------------------------------------------------------------------

const std::list<void*>& NotifierBase::getListeners() const
{
   return mListenerRep;
}

} // namespace ukernel

} // namespace dia
