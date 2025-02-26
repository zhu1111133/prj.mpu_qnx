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
 * \copyright  (c) 2016-2021 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_MOCKSECURITYTIMERCLIENT_H_
#define DIA_MOCKSECURITYTIMERCLIENT_H_

#include "gmock/gmock.h"  // Brings in Google Mock.
#include <dia_SecurityTimerClient.h>

namespace dia {

namespace security {

class MockSecurityTimerClient
   : public SecurityTimerClient
{
public:
   MockSecurityTimerClient( void )
   {
   }

   virtual ~MockSecurityTimerClient()
   {
   }

   MOCK_METHOD0( onSecurityTimerTick, bool() );
};

} // namespace security

} // namespace dia
#endif /* DIA_MOCKSECURITYTIMERCLIENT_H_ */
