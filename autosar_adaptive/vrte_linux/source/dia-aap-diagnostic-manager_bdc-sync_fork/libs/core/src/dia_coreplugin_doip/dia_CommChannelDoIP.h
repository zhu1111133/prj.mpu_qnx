/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_doip
 *
 * \copyright  (c) 2018-2021 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_COREPLUGIN_DOIP_DIA_COMMCHANNEL_DOIP_H_INCLUDED
#define DIA_COREPLUGIN_DOIP_DIA_COMMCHANNEL_DOIP_H_INCLUDED
// project headers
#include <dia_Message.h>
#include <dia_DoIP.h>
#include <dia_core.h>

#include "doipcommon/DoIP_Types.h"
#include "doipserver/DoIP_Protocol.h"
#include "doipserver/DoIP_DoIPServerBase.h"
#include "doipserver/DoIP_Channel.h"

#include <udd_CommChannel.h>

// 3rd library headers

// C++ standard library headers
#include <string>
#include <fstream>
#include <streambuf>
#include <sstream>
#include <memory>
#include <algorithm>
#include <list>
#include <atomic>

#include <unistd.h>
#include <netdb.h>
#include <sys/socket.h>


#define DIA_NUM_ARR_ELEMS( arr )   ( sizeof( arr ) / sizeof( ( arr )[0] ) )
#define AF_BOSCH_INC_AUTOSAR   PF_INET                  //41 /* AF_INC */

namespace dia {

namespace doip {

constexpr uint32_t DEFAULT_MSGSZ { 4096U };

constexpr uint32_t DIA_UDD_PORT { 13400U };                                       //(0x05 | PORT_OFFSET)
constexpr uint16_t PAYLOAD_LEN_OFFSET { 4U };                                     //prot_version = 1 byte,inv_prot_version = 1 byte, payload type = 2bytes
constexpr ssize_t  DOIP_ACK_FRAME_LENGTH { 12 };
constexpr uint16_t PAYLOAD_TYPE_DIAG_DATA { 0x8001U };
constexpr uint16_t PAYLOAD_TYPE_POS_ACK { 0x8002U };
constexpr uint16_t DOIP_MSG_HEADER_LEN { 12U };

class DoipChannelCreator
   : public IDoIPChannelCreator
{
   bool fits( DoIP_ChannelType f_type, uint16_t /*f_testerSA*/, uint16_t /*f_targetSA*/ ) override
   {
      return f_type == DOIP_LOCAL;
   }

   DoIP_Channel* createChannel( DoIPChannelCreationParams const& f_chnCreationParams ) override;
};

class CommChannelDoIP
   : public udd::CommChannel,
     public IDoIPChannelListener
{
   friend class MockCommChannelDoIP;

   DECL_SINGLETON_CONSTRUCTOR_AND_DESTRUCTOR_WITH_SETUP_AND_TEARDOWN( CommChannelDoIP );
   DECL_DEPRECATED_COPYCONSTRUCTOR_AND_ASSIGNMENTOPERATOR( CommChannelDoIP );

public:
   //! connect to the driver
   tDiaResult connect( UID /* f_uid */ ) override;

   //! connect to the driver and providing callback for the incoming messages and notifications
   // RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
   tDiaResult connect( UID /*f_uid*/, CbFuncStartOfReception f_startOfReception, CbFuncRx f_rxCBFunction, CbFuncNotification f_notifyCBFunction ) override;

   //! disconnect from the driver
   tDiaResult disconnect( UID /* f_uid */ ) override;

   //! Check if a Tester identified by an address is established.
   //!
   //! \param[in] f_testerAddress -- Address of the Tester
   //!
   //! \return true if the given tester is connected, otherwise false
   bool isConnected( uint16_t f_testerAddress )
   {
      IDoIPSender* sender_p { nullptr };

      if( m_senderMap.find( f_testerAddress ) != m_senderMap.end() )
      {
         sender_p = m_senderMap[f_testerAddress];
      }

      return( nullptr != sender_p );
   }

   //! register reception callback
   tDiaResult registerCallbackNotification( UID /*f_uid*/, std::function<tDiaResult ( const eNotification f_Info, uint16_t f_testerAddress, std::shared_ptr<ukernel::Message> f_Msg )> /*f_rxCBFunction*/ ) override;

   //! register reception callback
   // RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
   tDiaResult registerCallbackRxIndication( UID /*f_uid*/, std::function<tDiaResult ( std::shared_ptr<ukernel::Message> f_MsgRx )> /*f_RxCBFunction*/ ) override;

   //! async send with messages
   tDiaResult sendAsync( UID /*f_uid*/, std::shared_ptr<ukernel::Message> /*f_MsgTx*/, CbFuncAck /*f_MsgAck*/ ) override;

private:
   //! Private constructor
   CommChannelDoIP( UID f_uid, ukernel::Lock& f_DoipLock );

   ~CommChannelDoIP() override;

public:

   //! Add a sender to the repository of sender.
   //!
   //! \param[in] f_sender          -- Pointer to the DoIPSender
   //! \param[in] f_testerAddress   -- Address of the Tester
   void setSender( IDoIPSender* f_sender, uint16_t f_testerAddress )
   {
      DIA_TR_SCOPE();
      DIA_TR_INF( "TesterAddress=0x%x", f_testerAddress );
      m_senderMap[f_testerAddress] = f_sender;
   }

   //! IDoIPChannelListener: reception has started
   //! This function will return the value passed as argument.
   //!
   //! \param[in] f_channel   -- Channel used for sending (Currently, not used within this method)
   //! \param[in] f_len       -- this value will be returned
   //!
   //! \return value passed in as argument
   //!
   uint32_t rxStartOfReception( DoIPChannel const& f_channel, uint32_t f_len ) override;

   //! IDoIPChannelListener: data are received
   //!
   //! \param[in] f_channel   -- Channel used for sending
   //! \param[in] f_data      -- Data which will be sent
   //! \param[in] f_len       -- Length of Data
   void vRxIndication( const DoIPChannel& f_channel, uint8_t f_data[], uint32_t f_len ) override;

   //! IDoIPChannelListener: data have been sent
   //!
   //! \param[in] f_channel   -- Channel used for sending
   //! \param[in] f_Ok        -- Status
   void vTxConfirmation( DoIPChannel const& f_channel, bool f_ok ) override;

   //! IDoIPChannelListener: data could not be received
   void vRxError( DoIPChannel const& /*f_channel*/, uint32_t /*f_Error*/ ) override
   {
   }

   //! IDoIPChannelListener: called from context for destructor of doip-channel
   //!
   //! \param[in] f_channel -- Channel which will be destroyed
   void onDoipChnDestroy( DoIPChannel const& f_channel ) override;

   ukernel::Lock& getSyncObj()
   {
      return m_syncObj;
   }

protected:
   //! This function calls onDiagnosisResponse by using a condition variable.
   //! This is needed to ensure that confirmations do not overtake each other
   //! respectively to forward confirmation to the correct sender.
   tDiaResult sendInternalResponse( std::shared_ptr<ukernel::Message> f_msgTx );

   //! Remove all registered Sender from internal repo.
   void releaseSenderMapAll();

private:
   std::map<uint16_t, std::atomic<IDoIPSender*>> m_senderMap;
   UID                                           m_uid;
   bool                                          m_connected;
   ukernel::Lock&                                m_syncObj;
   bool                                          m_isInternalResponseInProgress { false };

   //! clients need to register a callback for start of reception
   CbFuncStartOfReception m_cbStartOfReception { nullptr };
   //! clients need to register a callback to get forwarded messages received on a certain DoIP channel
   CbFuncRx m_cbRx { nullptr };
   //! notify connected clients that response was sent successfully or has failed (TX confirmation)
   CbFuncAck m_cbTxACK { nullptr };
   //! clients need to register a callback to get forwarded a confirmation after a sending a response to an external tester
   CbFuncNotification m_cbNotification { nullptr };
};

CommChannelDoIP* getInstanceOfCommChannelDoIP();
void releaseInstanceOfCommChannelDoIP();

typedef CommChannelDoIP*(* t_CommChannelDoIPFP)();
typedef void (* t_voidFP)();

extern t_CommChannelDoIPFP g_getInstanceOfCommChannelDoIPFP;
extern t_voidFP            g_releaseInstanceOfCommChannelDoIPFP;

void setCommChannelDoIPFunctionPointers
(
   t_CommChannelDoIPFP getInstanceOfCommChannelDoIP,
   t_voidFP            releaseInstanceOfCommChannelDoIP
);

} // namespace doip

} // namespace dia

#endif // DIA_COREPLUGIN_DOIP_DIA_COMMCHANNEL_DOIP_H_INCLUDED
