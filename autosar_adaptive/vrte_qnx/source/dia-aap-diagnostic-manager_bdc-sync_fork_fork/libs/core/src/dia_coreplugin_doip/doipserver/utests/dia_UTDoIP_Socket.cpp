/*!
 * \file
 *
 * \brief      unit test for DoIP_Socket
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_doip_UT
 *
 * \copyright  (c) 2021-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#include "gtest/gtest.h"
#include <sys/socket.h>
#include "DoIP_Protocol.h"
#include "DoIP_Socket.h"

namespace dia {

namespace doip {

class DoIP_Socket_UT
   : public ::testing::Test
{
protected:
   void SetUp() override
   {
   }

   void TearDown() override
   {
   }
};

/// Description:
///    Call Interface methods to satisfy code coverage.
///
/// Expected result:
///    No Crash
TEST_F( DoIP_Socket_UT, Increase_codecoverage_DoIP_Socket )
{
   DoIP_Socket socket( 2 );

   socket.listen( 2 );
   int array[10] = { 0 };

   socket.send( array, 10 );
   struct sockaddr_in remoteaddr;
   socklen_t          slen { sizeof( remoteaddr ) };
   uint8_t            buffer1[10U];

   socket.recvfrom( buffer1, 10, 0, (struct sockaddr*) &remoteaddr, &slen );
   socket.setFd( 4 );
   ASSERT_EQ( 4, socket.getFd() );
   socket.getsockopt( 1, 1, buffer1, &slen );
}

/// Description:
///    Call Interface methods to satisfy code coverage.
///    read from socket using a pipe because otherwise the
///    read process could be blocked.
///
/// Expected result:
///    No Crash
TEST_F( DoIP_Socket_UT, Increase_codecoverage_DoIP_Socket_read )
{
   uint8_t const arraySize { 10U };
   uint8_t       array[arraySize] = { 0U };
   char          buffer[arraySize];
   int           pipes[2U];

   ASSERT_NE( -1, pipe( pipes ) );
   ASSERT_NE( -1, ::write( pipes[1U], array, arraySize ) );
   ASSERT_NE( -1, close( pipes[1U] ) );

   DoIP_Socket socket( pipes[0U] );
   ssize_t     num_read = socket.read( buffer, sizeof( buffer ) );

   DIA_TR_INF( "Read %u bytes", num_read );
}

} // namespace doip

} // namespace dia
