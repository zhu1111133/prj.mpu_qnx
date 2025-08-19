/*!
 * \file
 *
 * \brief      UT for dia_DoIP_Factory Class
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_doip_UT
 *
 * \copyright  (c) 2021 Robert Bosch GmbH. All rights reserved.
 */
// project headers
#include <dia_DoIP.h>
#include <dia_CommChannelDoIP.h>
#include "doipserver/utests/dia_UTbasicSetup.h"
#include "doipserver/DoIP_IThread.h"
#include <dia_MockDoIP.h>

// 3rd library headers
#include <gtest/gtest.h>
#include <gmock/gmock.h>

// C++ standard library headers
#include <map>
#include <memory>

using ::testing::_;
using ::testing::Mock;
using ::testing::Return;


namespace dia {

namespace doip {

class dia_DoIP_Factory_UT
   : public ::testing::Test,
     public BasicSetup
{
public:
   virtual void SetUp();
   virtual void TearDown();

public:
   std::shared_ptr<dia_DoIP_FactoryMock> m_testObj_sp;
};

// ------------------------------------------------------------------------------------------------

void dia_DoIP_Factory_UT::SetUp()
{
   BasicSetup::init();
   m_testObj_sp = std::make_shared<dia_DoIP_FactoryMock>();
   ASSERT_NE( nullptr, m_testObj_sp );
}

// ------------------------------------------------------------------------------------------------

void dia_DoIP_Factory_UT::TearDown()
{
   BasicSetup::deinit();
   m_testObj_sp = nullptr;
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    Test createThread of class dia_DoIP_Factory.
///
/// Expected result:
///
TEST_F( dia_DoIP_Factory_UT, createThread )
{
   DoIP_IThread* thread_ptr { m_testObj_sp->createThreadMock( "ThreadDoIP" ) };

   ASSERT_NE( nullptr, thread_ptr );

   delete thread_ptr;
   thread_ptr = nullptr;
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    Test createChannel of class dia_DoIP_Factory.
///
/// Expected result:
///
TEST_F( dia_DoIP_Factory_UT, createChannel )
{
   EXPECT_CALL( m_factory, createThread( _ ) ).WillRepeatedly( ::testing::Return( m_tcpRcvThread_p ) );
   EXPECT_CALL( m_factory, createTimer() ).WillRepeatedly( ::testing::Return( nullptr ) );
   EXPECT_CALL( *m_socket_p, getFd() ).WillRepeatedly( ::testing::Return( 1 ) );

   Mock_DoIP_Protocol*   protocol_p { new Mock_DoIP_Protocol( m_factory, *m_ethernetBus_p, m_localCfg ) };
   Mock_DoIP_Connection* doIPConnection_p { new Mock_DoIP_Connection( m_factory, *protocol_p, m_socket_p ) };

   auto doipChannel_p = m_testObj_sp->createChannelMock( *doIPConnection_p, DOIP_LOCAL, 0, 0, 0, 0, 0 );

   ASSERT_EQ( nullptr, doipChannel_p );

   // cleanup
   delete doipChannel_p;
   doipChannel_p = nullptr;

   delete doIPConnection_p;
   doIPConnection_p = nullptr;

   delete protocol_p;
   protocol_p = nullptr;
}

// ------------------------------------------------------------------------------------------------

} // namespace doip

} // namespace dia
