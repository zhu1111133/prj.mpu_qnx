/*!
 * \file
 *
 * \brief      Lock Class
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore
 *
 * \copyright  (c) 2018-2019 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_UCORE_LOCK_H_INCLUDED
#define DIA_UCORE_LOCK_H_INCLUDED
// project headers
#include <dia_core.h>

// 3rd library headers

// C++ standard library headers
#include <unistd.h>
#include <pthread.h>

namespace dia {

namespace ukernel {

constexpr uint32_t DIA_C_LOCK_TIMEOUT_FOREVER { 0xFFFFFFFFU };

class Lock
{
public:
   //! class constructor
   explicit Lock( const char* f_name );

   //! class constructor
   explicit Lock( std::string const f_name );

   Lock() = delete;

   Lock( const Lock& ) = delete;

   Lock& operator =( const Lock& ) = delete;

   //! class destructor
   virtual ~Lock() noexcept = default;

   //! lock the synchronization object
   tDiaResult lock();

   //! lock the synchronization object
   tDiaResult lock( uint32_t f_timeoutInMilliSec );

   //! unlock the synchronization object
   tDiaResult unlock();

   //! unlock the synchronization object
   bool amIOwner();

protected:
   //! name of the lock object
   std::string m_name;
   uint32_t    m_lockCount = 0;
   pthread_t   m_threadId  = (pthread_t) 0;

   pthread_mutexattr_t m_attr;
   pthread_mutex_t     m_mutex;
};

} // namespace ukernel

} // namespace dia
#endif // DIA_UCORE_LOCK_H_INCLUDED
