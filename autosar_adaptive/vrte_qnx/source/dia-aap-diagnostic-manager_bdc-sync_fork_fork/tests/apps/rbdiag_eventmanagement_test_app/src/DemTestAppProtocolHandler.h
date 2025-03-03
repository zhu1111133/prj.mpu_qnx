//! @copyright 2018-2024 Robert Bosch GmbH. All rights reserved.

#ifndef DEMTESTAPPPROTOCOLHANDLER_H_
#define DEMTESTAPPPROTOCOLHANDLER_H_
#include <netinet/in.h>
#include <queue>
#include <thread>

namespace ara {

namespace diag {

namespace test {

struct MessageRecv
{
   uint8_t SID;
   uint8_t Subfnc;
   uint8_t Other[200];
};

struct SenderAddr
{
   int                socketFd;
   struct sockaddr_in senderAddress;
};

class DemTestAppProtocolHandler
{
private:
   uint32_t                                       m_Portnum;
   std::queue<std::pair<MessageRecv, SenderAddr>> m_ServerReqList;
   std::thread                                    m_TcpServerThread;
   bool                                           m_ThreadStopFlag;
   int                                            m_SocketId = -1;

public:
   DemTestAppProtocolHandler( uint32_t portnum )
   {
      m_Portnum = portnum;
   }

   virtual ~DemTestAppProtocolHandler()
   {
      if( m_TcpServerThread.joinable() )
      {
         m_TcpServerThread.join();
      }
   }

   void startTCPServerProtcol();
   void stopTCPServerProtcol();
   void tcpServerThreadFunc();
   void messageProcess( MessageRecv& req, SenderAddr& adr );
   void operationCycleRequestHandler( MessageRecv& req, SenderAddr& adr );
   void monitorRequestHandler( MessageRecv& req, SenderAddr& adr );
   void dtcInformationRequestHandler( MessageRecv& req, SenderAddr& adr );
   void eventRequestHandler( MessageRecv& req, SenderAddr& adr );
   void conditionRequestHandler( MessageRecv& req, SenderAddr& adr );
};

} // namespace test

} // namespace diag

} // namespace ara

#endif /* DEMTESTAPPPROTOCOLHANDLER_H_ */
