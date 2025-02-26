/*!
 * \file
 *
 * \brief      unit test for DoIP_ServerBase
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_doip_UT
 *
 * \copyright  (c) 2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
// process headers
#include "DoIP_DoIPServerBase.h"
#include "mocks/mock_DoIP_EthernetBus.h"
#include "mocks/mock_DoIP_Thread.h"
#include "mocks/mock_DoIP_Factory.h"
#include "mocks/mock_DoIP_Server.h"

// 3rd library headers
#include <gtest/gtest.h>
#include <gmock/gmock.h>

using ::testing::_;
using ::testing::Mock;
using ::testing::Return;
using ::testing::ReturnRef;

namespace dia {

namespace doip {

class DoIPServerImpl
   : public DoIPServerBase
{
public:
   DoIPServerImpl( tclEthernetBus* poBus, uint16_t u16LocalAddr, char const acVIN[], uint8_t u8VINlen )
      : DoIPServerBase( poBus, u16LocalAddr, acVIN, u8VINlen )
   {
      DIA_TR_SCOPE();
   }

   virtual ~DoIPServerImpl()
   {
   }

   void vAddDoIPChannel( DoIP_Channel* /*poChan*/ ) override
   {
      DIA_TR_SCOPE();
   }

   void vRemoveDoIPChannel( DoIP_Channel* /*poChan*/ ) override
   {
      DIA_TR_SCOPE();
   }

   void vPowerModeRequest( void ) override
   {
      DIA_TR_SCOPE();
   }

   void vRoutingActivationAuthenticationReq( uint16_t /*sourceAddr*/, uint8_t /*activationType*/, uint8_t* /*AuthenticationReqData*/ ) override
   {
      DIA_TR_SCOPE();
   }
};


class DoIPServerBase_UT
   : public ::testing::Test
{
protected:
   virtual void SetUp()
   {
   }

   virtual void TearDown()
   {
   }
};

// This test is for coverage of DoIPServerBase::u8GetBusNumber() for the case that m_pEthBus is nullptr
TEST_F( DoIPServerBase_UT, u8GetBusNumber_EthBusIsNullptr )
{
   DoIPLocalCfg                    localCfg;
   Mock_tclEthernetBus             mockBus( 1U, "dummy" );
   Mock_DoIP_Factory               mockFactory;
   char const                      acVIN[] { "" };
   std::shared_ptr<DoIPServerImpl> doipServer { std::make_shared<DoIPServerImpl>( nullptr, 0x1234U, acVIN, 17U ) };

   EXPECT_EQ( 0xFFU, doipServer->u8GetBusNumber() );
}

} // namespace doip

} // namespace dia
