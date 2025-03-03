/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_security_UT
 *
 * \copyright  (c) 2019-2021 Robert Bosch GmbH. All rights reserved.
 */
#include <dia_SecurityTimer.h>
#include <dia_MockSecurityTimer.h>

#include <dia_SecurityManager.h>
#include <dia_MockSecurityManager.h>

namespace dia {

namespace security {

/*
 * Initialize all function pointers for mocked classes of security here
 */
void initializeMocks_security()
{
   setSecurityTimerFunctionPointers
   (
      UTgetInstanceOfSecurityTimer,
      UTreleaseInstanceOfSecurityTimer
   );

   setSecurityManagerFunctionPointers
   (
      UTgetInstanceOfSecurityManager,
      UTreleaseInstanceOfSecurityManager
   );
}

} // namespace security

} // namespace dia
