/*!
 * \file
 *
 * \brief      mock for DoIP_EVT_USR
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_doip_UT
 *
 * \copyright  (c) 2019 Robert Bosch GmbH. All rights reserved.
 */
#ifndef MOCK_DOIP_EVT_USR_H
#define MOCK_DOIP_EVT_USR_H

#include "gmock/gmock.h"

namespace dia {

namespace doip {

class TestEVT
{
public:
   TestEVT()
   {
   }

   ~TestEVT()
   {
   }
};

class TestUSR
{
public:
   TestUSR()
   {
   }

   ~TestUSR()
   {
   }

   MOCK_METHOD1( onEvent, void (TestEVT) );
};

} // namespace doip

} // namespace dia

#endif //MOCK_DOIP_EVT_USR_H
