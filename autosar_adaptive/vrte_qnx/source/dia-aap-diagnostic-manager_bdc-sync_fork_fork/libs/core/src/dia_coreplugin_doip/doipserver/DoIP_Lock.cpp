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
// project headers
#include "DoIP_Lock.h"
#include "DoIP_EthernetBus.h"

// 3rd library headers

// C++ standard library headers
#include <errno.h>      //needed by ETIMEDOUT
#include <stdint.h>

namespace dia {

namespace doip {

//------------------------------------------------------------------------------

DoIP_LockScope::DoIP_LockScope( DoIP_Lock& rLock )
   : mLock( rLock )
{
   mLock.lock();
}

//------------------------------------------------------------------------------

DoIP_LockScope::~DoIP_LockScope()
{
   mLock.unlock();
}

} // namespace doip

} // namespace dia
