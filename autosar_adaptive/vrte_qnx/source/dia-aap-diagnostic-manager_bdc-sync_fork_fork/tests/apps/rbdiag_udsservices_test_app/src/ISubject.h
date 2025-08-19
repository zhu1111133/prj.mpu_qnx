/*!
 * \file
 *
 * \brief      Interface class for observer pattern (subject side)
 *
 * \details
 *
 * \component
 *
 * \ingroup
 *
 * \copyright  (c) 2021 Robert Bosch GmbH. All rights reserved.
 */
#ifndef RBDIAG_UDSSERVICES_TEST_APP_ISUBJECT_H_DEF
#define RBDIAG_UDSSERVICES_TEST_APP_ISUBJECT_H_DEF

#include <set>

class IObserver;

class ISubject
{
public:
   virtual ~ISubject()
   {
   }

   virtual void attach( IObserver* f_Observer )
   {
      if( nullptr != f_Observer )
      {
         m_SetOfObservers.insert( f_Observer );
      }
   }

   virtual void detach( IObserver* f_Observer )
   {
      if( nullptr != f_Observer )
      {
         m_SetOfObservers.erase( f_Observer );
      }
   }

   virtual void notify() = 0;

protected:
   //! contains pointer to observers, the pointers must not be deleted on destruction because its memmory is hold external
   std::set<IObserver*> m_SetOfObservers;
};

#endif // RBDIAG_UDSSERVICES_TEST_APP_IOBSERVER_H_DEF
