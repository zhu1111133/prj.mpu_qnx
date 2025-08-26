/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_doip_UT
 *
 * \copyright  (c) 2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
// project headers
#include <DoIP_RXConnectionStatemachine.h>

// 3rd library headers
#include <gtest/gtest.h>
#include <gmock/gmock.h>

namespace dia {

namespace doip {

class DoIP_RXConnectionStatemachineAdapter
   : public DoIP_RXConnectionStatemachine
{
public:
   DoIP_RXConnectionStatemachineAdapter( DoIP_Connection* f_connection_p, uint32_t const f_tcpMaxMessageSize, uint32_t const f_tcpBufferSize )
      : DoIP_RXConnectionStatemachine( f_connection_p, f_tcpMaxMessageSize, f_tcpBufferSize )
   {
   }

   void setState( State f_state )
   {
      m_state = f_state;
   }
};

class RX_ConnectionStateMachine_UT
   : public ::testing::Test
{
public:
   RX_ConnectionStateMachine_UT()
   {
   }

   ~RX_ConnectionStateMachine_UT()
   {
   }

   void SetUp()
   {
   }

   void TearDown()
   {
   }
};

// This test is for coverage of std::string getCurrentStateName().
// Each case will be covered here.
TEST_F( RX_ConnectionStateMachine_UT, test_getCurrentStateName )
{
   // call constructor DoIP_RXConnectionStatemachine( DoIP_Connection* f_connection_p, uint32_t const f_tcpMaxMessageSize, uint32_t const f_tcpBufferSize )
   DoIP_RXConnectionStatemachineAdapter rxConnectionStateMachine( nullptr, 0U, 0U );

   rxConnectionStateMachine.setState( DoIP_RXConnectionStatemachine::State::idle );
   EXPECT_EQ( rxConnectionStateMachine.getCurrentStateName(), "idle" );
   rxConnectionStateMachine.setState( DoIP_RXConnectionStatemachine::State::lock );
   EXPECT_EQ( rxConnectionStateMachine.getCurrentStateName(), "lock" );
   rxConnectionStateMachine.setState( DoIP_RXConnectionStatemachine::State::receiving );
   EXPECT_EQ( rxConnectionStateMachine.getCurrentStateName(), "receiving" );
   rxConnectionStateMachine.setState( DoIP_RXConnectionStatemachine::State::readyToSend );
   EXPECT_EQ( rxConnectionStateMachine.getCurrentStateName(), "readyToSend" );
   rxConnectionStateMachine.setState( DoIP_RXConnectionStatemachine::State::waitForConfirmation );
   EXPECT_EQ( rxConnectionStateMachine.getCurrentStateName(), "waitForConfirmation" );
   rxConnectionStateMachine.setState( static_cast<DoIP_RXConnectionStatemachine::State>( 0xFF ) );
   EXPECT_EQ( rxConnectionStateMachine.getCurrentStateName(), "N/A" );
}

// This test is for coverage of incrementFrameCounter()
TEST_F( RX_ConnectionStateMachine_UT, test_incrementFrameCounter )
{
   // call constructor DoIP_RXConnectionStatemachine( DoIP_Connection* f_connection_p, uint32_t const f_tcpMaxMessageSize, uint32_t const f_tcpBufferSize )
   DoIP_RXConnectionStatemachineAdapter rxConnectionStateMachine( nullptr, 0U, 0U );

   EXPECT_EQ( rxConnectionStateMachine.getFrameCounter(), 0U );
   rxConnectionStateMachine.incrementFrameCounter();
   EXPECT_EQ( rxConnectionStateMachine.getFrameCounter(), 1U );
   rxConnectionStateMachine.incrementFrameCounter();
   EXPECT_EQ( rxConnectionStateMachine.getFrameCounter(), 2U );
   rxConnectionStateMachine.incrementFrameCounter();
   EXPECT_EQ( rxConnectionStateMachine.getFrameCounter(), 3U );
   rxConnectionStateMachine.incrementFrameCounter();
   EXPECT_EQ( rxConnectionStateMachine.getFrameCounter(), 4U );
}

// This test is for coverage of initSourceAndTargetAddress()
TEST_F( RX_ConnectionStateMachine_UT, test_initSourceAndTargetAddress )
{
   // call constructor DoIP_RXConnectionStatemachine( DoIP_Connection* f_connection_p, uint32_t const f_tcpMaxMessageSize, uint32_t const f_tcpBufferSize )
   DoIP_RXConnectionStatemachineAdapter rxConnectionStateMachine( nullptr, 100U, 100U );
   PayloadBuffer&                       payLoadBufferRef = rxConnectionStateMachine.getPayloadBuffer();

   payLoadBufferRef.setU16( 0U, 0x1234U );
   payLoadBufferRef.setU16( 2U, 0x5678U );
   rxConnectionStateMachine.initSourceAndTargetAddress();
   EXPECT_EQ( rxConnectionStateMachine.getDiagMessageSourceAddress(), 0x1234U );
   EXPECT_EQ( rxConnectionStateMachine.getDiagMessageTargetAddress(), 0x5678U );
}

// This test is for coverage of getRxBuffer()
TEST_F( RX_ConnectionStateMachine_UT, test_getRxBuffer )
{
   // call constructor DoIP_RXConnectionStatemachine( DoIP_Connection* f_connection_p, uint32_t const f_tcpMaxMessageSize, uint32_t const f_tcpBufferSize )
   DoIP_RXConnectionStatemachineAdapter rxConnectionStateMachine( nullptr, 100U, 100U );
   auto&                                rxBuffer = rxConnectionStateMachine.getRxBuffer();

   EXPECT_EQ( 0U, rxBuffer.getReceiveBufferUsed() );
}

// This test is for coverage of setReceptionStarted() and getReceptionStarted()
TEST_F( RX_ConnectionStateMachine_UT, test_setReceptionStarted_getReceptionStarted )
{
   // call constructor DoIP_RXConnectionStatemachine( DoIP_Connection* f_connection_p, uint32_t const f_tcpMaxMessageSize, uint32_t const f_tcpBufferSize )
   DoIP_RXConnectionStatemachineAdapter rxConnectionStateMachine( nullptr, 100U, 100U );

   EXPECT_FALSE( rxConnectionStateMachine.getReceptionStarted() );
   rxConnectionStateMachine.setReceptionStarted();
   EXPECT_TRUE( rxConnectionStateMachine.getReceptionStarted() );
}

} // namespace doip

} // namespace dia
