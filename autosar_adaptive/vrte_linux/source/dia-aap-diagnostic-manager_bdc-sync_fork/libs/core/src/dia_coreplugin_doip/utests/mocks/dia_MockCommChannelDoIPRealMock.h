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
 */
#ifndef DIA_COREPLUGIN_DOIP_UTESTS_MOCKS_COMMCHANNELDOIP_H_
#define DIA_COREPLUGIN_DOIP_UTESTS_MOCKS_COMMCHANNELDOIP_H_

#include "gmock/gmock.h"
#define private   public
#include <dia_MockCommChannelDoIP.h>
#undef private

using namespace dia::doip;
using namespace dia::ukernel;
using namespace dia;

bool useChannelDoIPRealMock = false;

class MockCommChannelDoIPRealMock
   : public CommChannelDoIP
{
public:
   //mock methods
   MockCommChannelDoIPRealMock()
      : CommChannelDoIP( udd::UDD_CHANNEL_UID_UDS_DOIP, m_Lock ),
        m_Lock( "LOCK MockCommChannelDoIPRealMock" )
   {
   }

   MOCK_METHOD1( mock_connect, tDiaResult( UID ) );
   MOCK_METHOD3( mock_connect2, tDiaResult( UID, udd::udd_IDriver::CbFuncRx, udd::udd_IDriver::CbFuncNotification ) );
   MOCK_METHOD1( mock_disconnect, tDiaResult( UID ) );
   MOCK_METHOD2( mock_registerCallbackNotification, tDiaResult( UID, std::function<tDiaResult( const udd::udd_IDriver::eNotification f_Info, uint16_t f_TesterAddress, std::shared_ptr<ukernel::Message> f_Msg )> ) );
   MOCK_METHOD2( mock_registerCallbackRxIndication, tDiaResult( UID, std::function<tDiaResult( std::shared_ptr<ukernel::Message> f_MsgRx )> ) );
   MOCK_METHOD3( mock_sendAsync, tDiaResult( UID, std::shared_ptr<ukernel::Message>, udd::udd_IDriver::CbFuncAck ) );
   MOCK_METHOD2( mock_u32RxStartOfReception, uint32_t( DoIPChannel const&, uint32_t ) );
   MOCK_METHOD3( mock_vRxIndication, void ( DoIPChannel const&, uint8_t f_Data[], uint32_t ) );
   MOCK_METHOD2( mock_vTxConfirmation, void ( DoIPChannel const&, bool ) );
   MOCK_METHOD1( mock_onDoipChnDestroy, void ( DoIPChannel const & ) );
   MOCK_METHOD1( mock_sendInternalResponse, tDiaResult( std::shared_ptr<ukernel::Message> ) );
   MOCK_METHOD0( mock_releaseSenderMapAll, void() );
   MOCK_METHOD0( mock_getInstanceOfCommChannelDoIP, CommChannelDoIP * ( ) );
   MOCK_METHOD0( mock_releaseInstanceOfCommChannelDoIP, void() );
   ukernel::Lock m_Lock;
};


MockCommChannelDoIPRealMock* mockCommChannelDoIP_p = nullptr;

namespace dia {

namespace doip {

CommChannelDoIP* getInstanceOfCommChannelDoIP()
{
   if( useChannelDoIPRealMock )
   {
      if( nullptr == mockCommChannelDoIP_p )
      {
         DIA_TR_ERR( "Initialize mockCommChannelDoIP_p" );

         return nullptr;
      }

      return mockCommChannelDoIP_p->mock_getInstanceOfCommChannelDoIP();
   }
   else
   {
      DIA_TR_SCOPE();

      return g_getInstanceOfCommChannelDoIPFP();
   }
}

void releaseInstanceOfCommChannelDoIP()
{
   if( useChannelDoIPRealMock )
   {
      if( nullptr == mockCommChannelDoIP_p )
      {
         DIA_TR_ERR( "Initialize mockCommChannelDoIP_p" );
      }
      mockCommChannelDoIP_p->mock_releaseInstanceOfCommChannelDoIP();
   }
   else
   {
      DIA_TR_SCOPE();
      g_releaseInstanceOfCommChannelDoIPFP();
   }
}

} // doip

} // dia

#endif // DIA_COREPLUGIN_DOIP_UTESTS_MOCKS_COMMCHANNELDOIP_H_
