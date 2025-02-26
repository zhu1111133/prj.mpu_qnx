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
#include <dia_DoIPChannelFactory.h>

#include "doipcommon/DoIP_Types.h"
#include "doipserver/utests/mocks/mock_DoIP_Channel.h"
#include "doipserver/utests/mocks/mock_DoIP_Factory.h"
#include "doipserver/utests/mocks/mock_DoIP_Thread.h"
#include "doipserver/utests/mocks/mock_DoIP_EthernetBus.h"
#include "doipserver/utests/mocks/mock_DoIP_Connection.h"
#include "doipserver/utests/mocks/mock_DoIP_Socket.h"
#include "doipserver/utests/mocks/mock_DoIP_Protocol.h"
#include <dia_MockIDoIPChannelCreator.h>

// 3rd library headers
#include "gtest/gtest.h"
#include "gmock/gmock.h"

namespace dia {

namespace doip {

/**
 * @class UTDoIPChannelFactory
 * @brief This class is used for unit testing the DoIPChannelFactory class.
 */
class UTDoIPChannelFactory
   : public ::testing::Test
{
public:
   UTDoIPChannelFactory()
   {
   }

   ~UTDoIPChannelFactory()
   {
   }

   virtual void SetUp()
   {
   }

   virtual void TearDown()
   {
   }
};

class DoipChannelFactoryAdapter
   : public DoIPChannelFactory
{
public:
   DoipChannelFactoryAdapter()
   {
   }

   ~DoipChannelFactoryAdapter()
   {
   }

   void clearCreators()
   {
      m_creators_p->clear();
      delete m_creators_p;
      m_creators_p = nullptr;
   }
};

// This test is for coverage of the destructor of DoIPChannelFactory.
// A concrete check is not possible.
TEST_F( UTDoIPChannelFactory, Destructor )
{
   DoipChannelFactoryAdapter* testObject_p { new DoipChannelFactoryAdapter() };

   testObject_p->clearCreators();
   delete testObject_p; // call destructor
   testObject_p = nullptr;
}

// ----------------------------------------------------------------------------

// This test is for covergae of DoIP_Channel* DoIPChannelFactory::createChannel( DoIPChannelCreationParams const& chnCreationParams )
// for the case that creator->fits( chnCreationParams.type, chnCreationParams.testerSA, chnCreationParams.targetSA ) returns false
TEST_F( UTDoIPChannelFactory, createChannel_1 )
{
   // mock ethernet bus
   Mock_tclEthernetBus mockEthernetBus( 0U, "eth0" );

   // mock DoIP_IThread
   Mock_DoIP_Thread* mockDoIPThread_p { new Mock_DoIP_Thread() };

   // mock factory
   Mock_DoIP_Factory mockDoIPFactory;

   EXPECT_CALL( mockDoIPFactory, createTimer() );
   EXPECT_CALL( mockDoIPFactory, createThread( ::testing::_ ) ).WillRepeatedly( ::testing::Return( mockDoIPThread_p ) );

   // mock protocol
   DoIPLocalCfg       localCfg;
   Mock_DoIP_Protocol mockDoIPProtocol( mockDoIPFactory, mockEthernetBus, localCfg );

   // create test socket
   Mock_DoIP_Socket* mockDoIPSocket_p { new Mock_DoIP_Socket() };

   EXPECT_CALL( *mockDoIPSocket_p, getFd() ).WillRepeatedly( ::testing::Return( 0 ) );

   // mock connection object
   // The responsibility for deleting the mockDoIPSocket_p is with the mockDoIPConnection object.
   Mock_DoIP_Connection mockDoIPConnection( mockDoIPFactory, mockDoIPProtocol, mockDoIPSocket_p );

   // create test object
   DoipChannelFactoryAdapter* testObject_p { new DoipChannelFactoryAdapter() };

   // mock creator
   MockIDoIPChannelCreator* mockIDoIPChannelCreator_p { new MockIDoIPChannelCreator() };

   EXPECT_CALL( *mockIDoIPChannelCreator_p, fits( ::testing::_, ::testing::_, ::testing::_ ) ).WillRepeatedly( ::testing::Return( false ) );

   // register creator
   testObject_p->registerCreator( mockIDoIPChannelCreator_p );

   // create channel
   DoIPChannelCreationParams chnCreationParams( mockDoIPConnection, DoIP_ChannelType::DOIP_LOCAL, 0x00U, 0x00U, 0x00U );

   chnCreationParams.type     = DoIP_ChannelType::DOIP_LOCAL;
   chnCreationParams.testerSA = 0x00U;
   chnCreationParams.targetSA = 0x00U;
   DoIP_Channel* result_p { testObject_p->createChannel( chnCreationParams ) };

   EXPECT_EQ( nullptr, result_p );

   // cleanup
   delete mockIDoIPChannelCreator_p;
   mockIDoIPChannelCreator_p = nullptr;

   delete testObject_p;
   testObject_p = nullptr;
}

// ----------------------------------------------------------------------------

// This test is for coverage of registerCreator where the argument is nullptr. Since the function is void, nothing can be checked
TEST_F( UTDoIPChannelFactory, registerCreator_nullptrArgument )
{
   DoipChannelFactoryAdapter* testObject_p { new DoipChannelFactoryAdapter() };

   testObject_p->registerCreator( nullptr );

   delete testObject_p;
   testObject_p = nullptr;
}

} // namespace doip

} // namespace dia
