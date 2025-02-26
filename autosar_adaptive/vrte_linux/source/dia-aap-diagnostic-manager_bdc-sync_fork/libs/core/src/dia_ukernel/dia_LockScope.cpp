/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore
 *
 * \copyright  (c) 2018-2019 Robert Bosch GmbH. All rights reserved.
 */
#include <dia_Lock.h>
#include <dia_LockScope.h>

namespace dia {

namespace ukernel {

//------------------------------------------------------------------------------

LockScope::LockScope( Lock& rLock )
   : mLock( rLock )
{
   (void) mLock.lock();
}

//------------------------------------------------------------------------------

LockScope::~LockScope()
{
   (void) mLock.unlock();
}

} // namespace ukernel

} // namespace dia
