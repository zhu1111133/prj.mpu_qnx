/*!
 * \file
 *
 * \brief      mock for DoIP_Socket
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_doip_UT
 *
 * \copyright  (c) 2019-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#ifndef MOCK_DOIP_SOCKET_H
#define MOCK_DOIP_SOCKET_H

#include "gmock/gmock.h"

#include "DoIP_Socket.h"

namespace dia {

namespace doip {

class Mock_DoIP_Socket
   : public DoIP_Socket
{
public:
   ~Mock_DoIP_Socket() override
   {
   }

   MOCK_METHOD2( send, ssize_t( const void*, size_t ) );
   MOCK_METHOD2( read, ssize_t( void*, size_t ) );

   MOCK_METHOD5( sendto, ssize_t( const void*, size_t, int, const struct sockaddr*, socklen_t ) );
   MOCK_METHOD5( recvfrom, ssize_t( const void*, size_t, int, struct sockaddr*, socklen_t* ) );

   MOCK_METHOD2( bind, int (const struct sockaddr* /* addr */, socklen_t /* addren */) );
   MOCK_METHOD1( listen, int (int) );
   MOCK_METHOD2( accept, int (struct sockaddr*, socklen_t*) );

   MOCK_METHOD1( setFd, void (int) );
   MOCK_METHOD0( getFd, int() );
   MOCK_METHOD4( setsockopt, int (int, int, const void*, socklen_t) );
   MOCK_METHOD4( getsockopt, int (int, int, void*, socklen_t*) );
   MOCK_METHOD1( shutdown, int (int) );
   MOCK_METHOD0( close, int() );
};

} // namespace doip

} // namespace dia

#endif
