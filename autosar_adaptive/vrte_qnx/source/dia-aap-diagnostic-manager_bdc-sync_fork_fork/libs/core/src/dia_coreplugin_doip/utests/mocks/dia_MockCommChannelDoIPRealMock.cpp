/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    mocks
 *
 * \copyright  (c) 2020-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
// Project includes
#include <dia_MockCommChannelDoIPRealMock.h>
#include <dia_MockCommChannelDoIP.h>

// 3rd party includes
// -

namespace dia {

namespace doip {

bool                         MockCommChannelDoIPRealMock::s_useRealMockSingleton { false };
MockCommChannelDoIPRealMock* MockCommChannelDoIPRealMock::s_mockCommChannelDoIP_p { nullptr };

CommChannelDoIP* UTgetInstanceOfCommChannelDoIPRealMock()
{
   if( MockCommChannelDoIPRealMock::s_useRealMockSingleton )
   {
      if( nullptr == MockCommChannelDoIPRealMock::s_mockCommChannelDoIP_p )
      {
         DIA_TR_ERR( "mockCommChannelDoIP_p is nullptr" );

         return nullptr;
      }

      return MockCommChannelDoIPRealMock::s_mockCommChannelDoIP_p->mock_getInstanceOfCommChannelDoIP();
   }

   return UTgetInstanceOfCommChannelDoIP();
}

void UTreleaseInstanceOfCommChannelDoIPRealMock()
{
   if( MockCommChannelDoIPRealMock::s_useRealMockSingleton )
   {
      if( nullptr == MockCommChannelDoIPRealMock::s_mockCommChannelDoIP_p )
      {
         DIA_TR_ERR( "mockCommChannelDoIP_p is nullptr" );

         return;
      }
      MockCommChannelDoIPRealMock::s_mockCommChannelDoIP_p->mock_releaseInstanceOfCommChannelDoIP();

      return;
   }
   UTreleaseInstanceOfCommChannelDoIP();
}

} // doip

} // dia
