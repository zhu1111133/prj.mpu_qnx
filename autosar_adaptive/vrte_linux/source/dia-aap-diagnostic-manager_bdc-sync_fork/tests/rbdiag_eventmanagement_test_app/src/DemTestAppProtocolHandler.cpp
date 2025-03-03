//! @copyright 2018-2023 Robert Bosch GmbH. All rights reserved.

#include <iostream>
#include <netinet/in.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <sys/types.h>
#include <thread>
#include <unistd.h>
#include <errno.h>
#include <fcntl.h>
#include <queue>
#include <string.h>

#include <DemTestAppDtcInformation.h>
#include <DemTestAppEvent.h>
#include <DemTestAppGeneric.h>
#include <DemTestAppMonitor.h>
#include <DemTestAppOperationCycle.h>
#include <DemTestAppCondition.h>
#include <DemTestAppProtocolHandler.h>

extern bool g_tx_killswitch;

namespace ara {

namespace diag {

namespace test {

enum class ServiceRequestType : std::uint8_t
{
   operationCycleRequest = 0xBC,
   monitorRequest        = 0xBD,
   dtcInformationRequest = 0xBE,
   eventRequest          = 0xBF,
   conditionRequest      = 0xB1,
};

enum class OperationCycleRequestSubfncType : std::uint8_t
{
   restart        = 0x00U,
   callbackStatus = 0x01U,
};

enum class MonitorRequestSubfncType : std::uint8_t
{
   reportEvent = 0x00U,
   getStatus   = 0x01U,
};

enum class DtcInformationRequestSubfncType : std::uint8_t
{
   readDTCStatusChanged = 0x00U,
   getCurrentStatus     = 0x01U,
   clear                = 0x02U,
};

enum class EventRequestSubfncType : std::uint8_t
{
   readEventStatusChanged = 0x00U,
   getEventStatus         = 0x01U,
};

enum class ConditionRequestSubfncType : std::uint8_t
{
   getCondition = 0x00U,
   setCondition = 0x01U,
};

void DemTestAppProtocolHandler::tcpServerThreadFunc()
{
   struct sockaddr_in address;
   int                socketOption = 1;
   int                newSocket;
   int                sockAddrlen, valread;
   char               buffer[1025];
   MessageRecv        reqRecieve;
   SenderAddr         receiverAddr;

   m_SocketId = socket( AF_INET, SOCK_STREAM, 0 );

   if( m_SocketId < 0 )
   {
      std::cout << "Error in opening socket " << strerror( errno ) << std::endl;
      exit( EXIT_FAILURE );
   }

   if( setsockopt( m_SocketId, SOL_SOCKET, SO_REUSEADDR, (void*) ( &socketOption ), sizeof( socketOption ) ) < 0 )
   {
      std::cout << "Error in setting socket options " << strerror( errno ) << std::endl;
      exit( EXIT_FAILURE );
   }
   address.sin_family      = AF_INET;
   address.sin_addr.s_addr = INADDR_ANY;
   address.sin_port        = htons( static_cast<uint16_t>( m_Portnum ) );

   if( bind( m_SocketId, (sockaddr*) &address, sizeof( address ) ) < 0 )
   {
      std::cout << "Failed to bind socket " << std::endl;
      exit( EXIT_FAILURE );
   }
   std::cout << "Listening..." << std::endl;

   while( !m_ThreadStopFlag )
   {
      if( listen( m_SocketId, 3 ) < 0 )
      {
         std::cout << "Failed to listen" << std::endl;
         exit( EXIT_FAILURE );
      }
      sockAddrlen = sizeof( address );
      std::cout << "Waiting for connections" << std::endl;

      if( ( newSocket = accept( m_SocketId, (sockaddr*) &address, (socklen_t*) &sockAddrlen ) ) < 0 )
      {
         if( true == m_ThreadStopFlag )
         {
            std::cout << "terminate process" << std::endl;
            continue;
         }
         else
         {
            std::cout << "Failed to accept connection" << std::endl;
            exit( EXIT_FAILURE );
         }
      }
      receiverAddr.socketFd      = newSocket;
      receiverAddr.senderAddress = address;
      std::cout << "receiverAddr.socketFd: " << receiverAddr.socketFd << std::endl;

      if( ( valread = static_cast<int>( recv( newSocket, &buffer, sizeof( buffer ), 0 ) ) ) > 0 )
      {
         if( valread <= static_cast<int>( sizeof( reqRecieve ) ) )
         {
            memcpy( &reqRecieve, buffer, valread );
            std::cout << "Recieved Request " << static_cast<int>( reqRecieve.SID ) << " " << static_cast<int>( reqRecieve.Subfnc ) << " " << static_cast<int>( reqRecieve.Other[0] ) << std::endl;
            messageProcess( reqRecieve, receiverAddr );
         }
         else
         {
            close( receiverAddr.socketFd );
         }
      }
      else
      {
         close( receiverAddr.socketFd );
      }
   }
}

void DemTestAppProtocolHandler::messageProcess( MessageRecv& msgRcvd, SenderAddr& sndAddr )
{
   uint8_t            negAck[] = { 0x7F, msgRcvd.SID };
   ServiceRequestType msgSID   = static_cast<ServiceRequestType>( msgRcvd.SID );

   if( ServiceRequestType::operationCycleRequest == msgSID )
   {
      operationCycleRequestHandler( msgRcvd, sndAddr );
   }
   else if( ServiceRequestType::monitorRequest == msgSID )
   {
      monitorRequestHandler( msgRcvd, sndAddr );
   }
   else if( ServiceRequestType::dtcInformationRequest == msgSID )
   {
      dtcInformationRequestHandler( msgRcvd, sndAddr );
   }
   else if( ServiceRequestType::eventRequest == msgSID )
   {
      eventRequestHandler( msgRcvd, sndAddr );
   }
   else if( ServiceRequestType::conditionRequest == msgSID )
   {
      conditionRequestHandler( msgRcvd, sndAddr );
   }
   else
   {
      // only Operation cycle trigger supported yet , send negative ack
      sendto( sndAddr.socketFd, &negAck, sizeof( negAck ), 0, (sockaddr*) &sndAddr.senderAddress,
              sizeof( sndAddr.senderAddress ) );
   }
   std::cout << "socket close " << sndAddr.socketFd << std::endl;
   close( sndAddr.socketFd );
}

void DemTestAppProtocolHandler::operationCycleRequestHandler( MessageRecv& msgRcvd, SenderAddr& sndAddr )
{
   bool                                      posResp   = false;
   std::shared_ptr<DemTestAppOperationCycle> ocWrapper = DemTestAppOperationCycle::getInstanceOfDemTestAppOperationCycle();
   ocAppIdtype                               id        = ( msgRcvd.Other[0] );
   uint8_t                                   posAck[]  = { static_cast<uint8_t>( msgRcvd.SID + 0x40 ), msgRcvd.Subfnc, 0x00 };
   uint8_t                                   negAck[]  = { 0x7F, msgRcvd.SID, msgRcvd.Subfnc };
   size_t                                    respSize  = 3;
   OperationCycleRequestSubfncType           msgSubfnc = static_cast<OperationCycleRequestSubfncType>( msgRcvd.Subfnc );

   std::cout << "OcID = " << id << std::endl;

   if( OperationCycleRequestSubfncType::restart == msgSubfnc )
   {
      if( ocWrapper->checkIdValidity( id ) )
      {
         // Start Op Cycle
         std::cout << "RestartOperationCycle" << std::endl;
         DemTestAppOperationCycle::s_callbacksStatus = 0x00;//reset the status bits for the callbacks
         posResp                                     = ocWrapper->restartOperationCycle( id );
      }
   }
   else if( OperationCycleRequestSubfncType::callbackStatus == msgSubfnc )
   {
      // get the OperationCycle start bits
      std::cout << "Get Operationcycle callback status bits" << std::endl;
      uint8_t local_status;
      {
         std::lock_guard<std::mutex> lock( DemTestAppOperationCycle::s_mtx );
         local_status                                = DemTestAppOperationCycle::s_callbacksStatus;
         DemTestAppOperationCycle::s_callbacksStatus = 0x00;//reset the status bits for the callbacks
      }
      posAck[respSize - 1] = local_status;
      posResp              = true;
   }
   else
   {
      std::cout << "Invalid OperationCycleRequest subfunction" << std::endl;
   }

   if( posResp )
   {
      sendto( sndAddr.socketFd, &posAck, respSize, 0, (sockaddr*) &sndAddr.senderAddress, sizeof( sndAddr.senderAddress ) );
   }
   else
   {
      // send neg ack
      sendto( sndAddr.socketFd, &negAck, sizeof( negAck ), 0, (sockaddr*) &sndAddr.senderAddress,
              sizeof( sndAddr.senderAddress ) );
   }
}

void DemTestAppProtocolHandler::monitorRequestHandler( MessageRecv& msgRcvd, SenderAddr& sndAddr )
{
   bool                               posResp        = false;
   std::shared_ptr<DemTestAppMonitor> monitorWrapper = DemTestAppMonitor::getInstanceOfDemTestAppMonitor();
   monitorAppIdtype                   id             = msgRcvd.Other[0];
   uint8_t                            posAck[]       = { static_cast<uint8_t>( msgRcvd.SID + 0x40 ), msgRcvd.Subfnc, 0x00 };
   uint8_t                            negAck[]       = { 0x7F, msgRcvd.SID, msgRcvd.Subfnc };
   size_t                             respSize       = 3;
   MonitorRequestSubfncType           msgSubfnc      = static_cast<MonitorRequestSubfncType>( msgRcvd.Subfnc );

   std::cout << "MonitorID = " << id << std::endl;

   if( monitorWrapper->checkIdValidity( id ) )
   {
      if( MonitorRequestSubfncType::reportEvent == msgSubfnc )
      {
         // report Event
         std::cout << "Report Event" << std::endl;
         posResp = monitorWrapper->reportEvent( id, msgRcvd.Other[1] );
      }
      else if( MonitorRequestSubfncType::getStatus == msgSubfnc )
      {
         // get status of InitMonitor
         auto monitorStatus = monitorWrapper->getMonitorStatus( id );
         std::cout << "Current InitMonitor status : " << static_cast<int>( monitorStatus ) << std::endl;
         respSize  = 3;
         posAck[2] = monitorStatus;
         posResp   = true;
      }
      else
      {
         std::cout << "Invalid MonitorRequest subfunction" << std::endl;
      }
   }

   if( posResp )
   {
      // send pos ack
      sendto( sndAddr.socketFd, &posAck, respSize, 0, (sockaddr*) &sndAddr.senderAddress, sizeof( sndAddr.senderAddress ) );
   }
   else
   {
      // send neg ack
      sendto( sndAddr.socketFd, &negAck, sizeof( negAck ), 0, (sockaddr*) &sndAddr.senderAddress,
              sizeof( sndAddr.senderAddress ) );
   }
}

void DemTestAppProtocolHandler::dtcInformationRequestHandler( MessageRecv& msgRcvd, SenderAddr& sndAddr )
{
   bool                                      posResp               = false;
   std::shared_ptr<DemTestAppDTCInformation> dtcInformationWrapper = DemTestAppDTCInformation::getInstanceOfDemTestAppDTCInformation();
   dtcAppIdtype                              id                    = ( msgRcvd.Other[0] );
   uint8_t                                   reqDtc[3]             = { msgRcvd.Other[1], msgRcvd.Other[2], msgRcvd.Other[3] };
   uint8_t                                   posAck[]              = { static_cast<uint8_t>( msgRcvd.SID + 0x40 ), msgRcvd.Subfnc, reqDtc[0], reqDtc[1], reqDtc[2], 0x00 };
   uint8_t                                   negAck[]              = { 0x7F, msgRcvd.SID, msgRcvd.Subfnc };
   size_t                                    respSize              = 6;
   DtcInformationRequestSubfncType           msgSubfnc             = static_cast<DtcInformationRequestSubfncType>( msgRcvd.Subfnc );

   std::cout << "DTCInformationID = " << id << std::endl;

   if( dtcInformationWrapper->checkIdValidity( id ) )
   {
      if( DtcInformationRequestSubfncType::readDTCStatusChanged == msgSubfnc )
      {
         if( dtcInformationWrapper->m_DtcStatus.wasDTCStatusChangedNotifierCalled == true )
         {
            // Read DTC Status received within DTCStatusChanged notification
            posAck[2]                                                            = (uint8_t) ( ( dtcInformationWrapper->m_DtcStatus.dtc & 0x00FF0000 ) >> 16 );
            posAck[3]                                                            = (uint8_t) ( ( dtcInformationWrapper->m_DtcStatus.dtc & 0x0000FF00 ) >> 8 );
            posAck[4]                                                            = (uint8_t) ( dtcInformationWrapper->m_DtcStatus.dtc & 0x000000FF );
            posAck[5]                                                            = dtcInformationWrapper->m_DtcStatus.status;
            posResp                                                              = true;
            dtcInformationWrapper->m_DtcStatus.wasDTCStatusChangedNotifierCalled = false;
         }
         else
         {
            std::cout << "SetDTCStatusChangedNotifier is not invoked" << std::endl;
         }
      }
      else if( DtcInformationRequestSubfncType::getCurrentStatus == msgSubfnc )
      {
         // Read DTC Status directory by GetCurrentStatus
         uint32_t dtc       = ( (uint32_t) reqDtc[0] << 16 ) | ( (uint32_t) reqDtc[1] << 8 ) | ( (uint32_t) reqDtc[2] );
         uint8_t  dtcStatus = dtcInformationWrapper->getCurrentStatus( id, dtc );

         if( dtcStatus != 0x00 )
         {
            posAck[5] = dtcStatus;
            posResp   = true;
         }
      }
      else if( DtcInformationRequestSubfncType::clear == msgSubfnc )
      {
         // Clear DTC Group
         uint32_t dtc_group = ( (uint32_t) reqDtc[0] << 16U ) | ( (uint32_t) reqDtc[1] << 8U ) | ( (uint32_t) reqDtc[2] );
         uint8_t  result    = dtcInformationWrapper->clear( id, dtc_group, msgRcvd.Other[4] );

         // Use posAck for both valid and error cases so we could transmit also the error type
         posAck[5] = result;
         posResp   = true;
      }
      else
      {
         std::cout << "Invalid DTCInformationRequest subfunction" << std::endl;
      }
   }

   if( posResp )
   {
      sendto( sndAddr.socketFd, &posAck, respSize, 0, (sockaddr*) &sndAddr.senderAddress, sizeof( sndAddr.senderAddress ) );
   }
   else
   {
      // send neg ack
      sendto( sndAddr.socketFd, &negAck, sizeof( negAck ), 0, (sockaddr*) &sndAddr.senderAddress,
              sizeof( sndAddr.senderAddress ) );
   }
}

void DemTestAppProtocolHandler::eventRequestHandler( MessageRecv& msgRcvd, SenderAddr& sndAddr )
{
   bool                             posResp      = false;
   std::shared_ptr<DemTestAppEvent> eventWrapper = DemTestAppEvent::getInstanceOfDemTestAppEvent();
   eventAppIdtype                   id           = ( msgRcvd.Other[0] );
   uint8_t                          posAck[]     = { static_cast<uint8_t>( msgRcvd.SID + 0x40 ), msgRcvd.Subfnc, 0x00 };
   uint8_t                          negAck[]     = { 0x7F, msgRcvd.SID, msgRcvd.Subfnc };
   size_t                           respSize     = 3;
   EventRequestSubfncType           msgSubfnc    = static_cast<EventRequestSubfncType>( msgRcvd.Subfnc );

   std::cout << "Event ID = " << id << std::endl;

   if( eventWrapper->checkIdValidity( id ) )
   {
      if( EventRequestSubfncType::readEventStatusChanged == msgSubfnc )
      {
         if( eventWrapper->m_EventStatus.wasEventStatusChangedNotifierCalled == true )
         {
            // Read Event Status received within EventStatusChanged notification
            posAck[2]                                                       = eventWrapper->m_EventStatus.status;
            posResp                                                         = true;
            eventWrapper->m_EventStatus.wasEventStatusChangedNotifierCalled = false;
         }
         else
         {
            std::cout << "SetEventStatusChangedNotifier is not invoked " << std::endl;
         }
      }
      else if( EventRequestSubfncType::getEventStatus == msgSubfnc )
      {
         // Read event Status by GetEventStatus
         uint8_t eventStatus = eventWrapper->getEventStatus( id );

         if( eventStatus != 0xFF )
         {
            posAck[2] = eventStatus;
            posResp   = true;
         }
         else
         {
            std::cout << "eventWrapper->getEventStatus returned status 0xFF for id = " << id << std::endl;
         }
      }
      else
      {
         std::cout << "Invalid Event Status Request subfunction" << std::endl;
      }
   }
   else
   {
      std::cout << "Event id " << id << " invalid. Sending negative response " << std::endl;
   }

   if( posResp )
   {
      sendto( sndAddr.socketFd, &posAck, respSize, 0, (sockaddr*) &sndAddr.senderAddress, sizeof( sndAddr.senderAddress ) );
   }
   else
   {
      // send neg ack
      sendto( sndAddr.socketFd, &negAck, sizeof( negAck ), 0, (sockaddr*) &sndAddr.senderAddress,
              sizeof( sndAddr.senderAddress ) );
   }
}

void DemTestAppProtocolHandler::conditionRequestHandler( MessageRecv& msgRcvd, SenderAddr& sndAddr )
{
   bool                                 posResp     = false;
   std::shared_ptr<DemTestAppCondition> condWrapper = DemTestAppCondition::getInstanceOfDemTestAppCondition();
   condAppIdType                        id          = ( msgRcvd.Other[0U] );
   uint8_t                              posAck[]    = { static_cast<uint8_t>( msgRcvd.SID + 0x40U ), msgRcvd.Subfnc, 0x00U };
   uint8_t                              negAck[]    = { 0x7FU, msgRcvd.SID, msgRcvd.Subfnc };
   size_t                               respSize    = 3U;
   ConditionRequestSubfncType           msgSubfnc   = static_cast<ConditionRequestSubfncType>( msgRcvd.Subfnc );

   std::cout << "conditionID = " << id << std::endl;

   if( condWrapper->checkIdValidity( id ) )
   {
      if( ConditionRequestSubfncType::getCondition == msgSubfnc )
      {
         auto condState = condWrapper->getCondition( id );
         posAck[2] = condState;
         posResp   = true;
      }
      else if( ConditionRequestSubfncType::setCondition == msgSubfnc )
      {
         posResp = condWrapper->setCondition( id, msgRcvd.Other[1U] );
      }
      else
      {
         std::cout << "Invalid ConditionRequest subfunction" << std::endl;
      }
   }
   else
   {
      std::cout << "Condition id " << id << " invalid. Sending negative response" << std::endl;
   }

   if( posResp )
   {
      sendto( sndAddr.socketFd, &posAck, respSize, 0U, (sockaddr*) &sndAddr.senderAddress, sizeof( sndAddr.senderAddress ) );
   }
   else
   {
      // send neg ack
      sendto( sndAddr.socketFd, &negAck, sizeof( negAck ), 0U, (sockaddr*) &sndAddr.senderAddress,
              sizeof( sndAddr.senderAddress ) );
   }
}

void DemTestAppProtocolHandler::startTCPServerProtcol()
{
   std::cout << "Starting dem test app protocol threads" << std::endl;
   m_ThreadStopFlag  = false;
   m_TcpServerThread = std::thread( &DemTestAppProtocolHandler::tcpServerThreadFunc, this );
}

void DemTestAppProtocolHandler::stopTCPServerProtcol()
{
   std::cout << "Stopping dem test app protocol threads" << std::endl;
   m_ThreadStopFlag = true;
   shutdown( m_SocketId, SHUT_RD );
   close( m_SocketId );
   m_TcpServerThread.join();
   std::cout << "Stopped dem test app protocol threads" << std::endl;
}

} // namespace test

} // namespace diag

} // namespace ara
