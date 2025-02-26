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

#include <dia_EthernetDoIPBus.h>
#include <dia_Lock.h>

#include "gtest/gtest.h"
#include "gmock/gmock.h"

namespace dia {

namespace doip {

class UTEthernetDoIPBus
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

// This test is for coverage of EthernetDoIPBus::bStart()
TEST_F( UTEthernetDoIPBus, bStart )
{
   // use constructor EthernetDoIPBus( uint8_t u8Number, char const* device, ukernel::Lock& lock )
   ukernel::Lock   lock( "myLock" );
   EthernetDoIPBus bus( 0U, "device", lock );

   EXPECT_TRUE( bus.bStart() );
}

class MyEthernetDoIPBusAdapter
   : public EthernetDoIPBus
{
public:

   MyEthernetDoIPBusAdapter( uint8_t u8Number, char const* device, ukernel::Lock& lock )
      : EthernetDoIPBus( u8Number, device, lock )
   {
   }

   bool bEnterCriticalSection()
   {
      return EthernetDoIPBus::bEnterCriticalSection();
   }

   bool bLeaveCriticalSection()
   {
      return EthernetDoIPBus::bLeaveCriticalSection();
   }

   void set_poDoIP_Protocol_to_nullptr()
   {
      m_doIPProtocol_p = nullptr;
   }
};

// This test is for coverage of EthernetDoIPBus::bStart() for the case that tclEthernetBus::bStart() failed internally
TEST_F( UTEthernetDoIPBus, bStart_tclEthernetBus_bStart_failed )
{
   ukernel::Lock            lock( "myLock" );
   MyEthernetDoIPBusAdapter bus( 0U, "device", lock );

   bus.set_poDoIP_Protocol_to_nullptr();

   EXPECT_TRUE( bus.bStart() );
}

// Test for EthernetDoIPBus::bEnterCriticalSection()
TEST_F( UTEthernetDoIPBus, bEnterCriticalSection_bLeaveCriticalSection )
{
   ukernel::Lock            lock( "myLock" );
   MyEthernetDoIPBusAdapter bus( 0U, "device", lock );

   EXPECT_TRUE( bus.bEnterCriticalSection() );
   EXPECT_TRUE( bus.bLeaveCriticalSection() );
}

} // namespace doip

} // namespace dia
