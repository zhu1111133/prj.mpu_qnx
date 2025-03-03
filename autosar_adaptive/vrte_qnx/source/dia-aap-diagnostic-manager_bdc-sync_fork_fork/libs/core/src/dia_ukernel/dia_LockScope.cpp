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
 * \copyright  (c) 2018-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
// project headers
#include <dia_Lock.h>
#include <dia_LockScope.h>

// 3rd library headers

// C++ standard library headers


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
