/**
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
 * \copyright  (c) 2019-2022 Robert Bosch GmbH. All rights Reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#ifndef DIA_COREPLUGIN_DOIP_UTESTS_MOCKS_DIA_MOCKCOMMCHANNELDOIP_H_INCLUDED
#define DIA_COREPLUGIN_DOIP_UTESTS_MOCKS_DIA_MOCKCOMMCHANNELDOIP_H_INCLUDED

#include "gmock/gmock.h" // Brings in Google Mock.
#define private     public
#define protected   public
#include "dia_CommChannelDoIP.h"
#undef protected
#undef private
#include "dia_DoIP.h"
#include "dia_MockDoIP.h"

#define LIST_FRONT   1
#define LIST_END     2
namespace dia {

namespace doip {

class DoipChannelCreatorMock
   : public DoipChannelCreator
{
public:
   virtual ~DoipChannelCreatorMock()
   {
   }
};

class MockIDoIPSender
   : public IDoIPSender
{
public:
   ~MockIDoIPSender() override
   {
   }

   void onDiagnosisResponse( std::shared_ptr<ukernel::Message> f_msgTx ) override
   {
      if( ( nullptr != f_msgTx ) && ( nullptr != f_msgTx->getData() ) )
      {
         onDiagnosisResponse( f_msgTx->getData()->data(), static_cast<uint32_t>( f_msgTx->getData()->size() ) );
      }
   }

   void onDiagnosisResponse( uint8_t const f_messageBuffer[], uint32_t f_messageLength )
   {
      m_messageLength = f_messageLength;

      if( m_messageLength < 100U )
      {
         for( uint32_t i { 0U }; i < m_messageLength; ++i )
         {
            m_messageBuffer[i] = f_messageBuffer[i];
         }
      }
   }

   uint8_t  m_messageBuffer[100];
   uint32_t m_messageLength { 0U };
};

class MockCommChannelDoIP
   : public CommChannelDoIP
{
   DECL_SINGLETON_CONSTRUCTOR_AND_DESTRUCTOR( MockCommChannelDoIP );

public:
   static bool   m_preventSingletonCreation;
   static bool   m_useMockSingleton;
   static bool   m_setCommChannelDoIPInstanceNullptr;
   ukernel::Lock m_Lock;

   //! setter for callback TX
   void mock_setCallbackTXAck( CbFuncAck cbTXAck )
   {
      m_cbTxACK = cbTXAck;
   }

   //! getter for callback TX
   CbFuncAck mock_getCallbackTXAck()
   {
      return m_cbTxACK;
   }

   //! setter for callback RX
   void mock_setCallbackRX( CbFuncRx cbRx )
   {
      m_cbRx = cbRx;
   }

   //! setter for IsInternalResponseInProgress
   void mock_setIsInternalResponseInProgress( bool val )
   {
      m_isInternalResponseInProgress = val;
   }

   //! getter for IsInternalResponseInProgress
   bool mock_getIsInternalResponseInProgress()
   {
      return m_isInternalResponseInProgress;
   }

protected:
   // don't use this methods directly. Use the factory methods instead
   MockCommChannelDoIP()
      : CommChannelDoIP( udd::UDD_CHANNEL_UID_UDS_DOIP, m_Lock ),
        m_Lock( "LOCK MockCommChannelDoIP" )
   {
   }

   ~MockCommChannelDoIP() override
   {
   }
};

extern CommChannelDoIP* UTgetInstanceOfCommChannelDoIP();
extern void UTreleaseInstanceOfCommChannelDoIP();

} // namespace doip

} // namespace dia

#endif // DIA_COREPLUGIN_DOIP_UTESTS_MOCKS_DIA_MOCKCOMMCHANNELDOIP_H_INCLUDED
