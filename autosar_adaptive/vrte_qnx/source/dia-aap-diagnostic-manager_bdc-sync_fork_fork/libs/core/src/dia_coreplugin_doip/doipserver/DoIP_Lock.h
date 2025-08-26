/*!
 * \file
 *
 * \brief      Lock and scoped lock
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_doip
 *
 * \copyright  (c) 2019-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#ifndef DIA_PLUGIN_DOIP_DOIP_LOCK_H_INCLUDED
#define DIA_PLUGIN_DOIP_DOIP_LOCK_H_INCLUDED
// project headers
#include "DoIP_ServerCfg.h"

// 3rd library headers

// C++ standard library headers
#include <stdint.h>
#include <unistd.h>
#include <pthread.h>

namespace dia {

namespace doip {

class DoIP_Lock
{
public:
   DoIP_Lock()
   {
   }

   //! lock the synchronization object
   virtual bool lock() = 0;

   //! unlock the synchronization object
   virtual bool unlock() = 0;

   virtual bool amIOwner() = 0;

private:
   //! deprecated copy constructor (no implementation)
   DoIP_Lock( const DoIP_Lock& ) = delete;

   //! deprecated assignment operator (no implementation)
   DoIP_Lock& operator =( const DoIP_Lock& ) = delete;
};


class DoIP_LockScope
{
public:
   //! class constructor, automatically locks the given mutex
   DoIP_LockScope( DoIP_Lock& rLock );

   //! class destructor, automatically unlocks the mutex
   virtual ~DoIP_LockScope();

protected:
   //! deprecated default constructor (no implementation)
   DoIP_LockScope() = delete;

   //! deprecated copy constructor (no implementation)
   DoIP_LockScope( const DoIP_LockScope& ) = delete;

   //! deprecated assignment operator (no implementation)
   DoIP_LockScope& operator =( const DoIP_LockScope& ) = delete;

   //! reference to the mutex we are locking/unlocking automatically
   DoIP_Lock& mLock;
};

} // namespace doip

} // namespace dia

#endif // DIA_PLUGIN_DOIP_DOIP_LOCK_H_INCLUDED
