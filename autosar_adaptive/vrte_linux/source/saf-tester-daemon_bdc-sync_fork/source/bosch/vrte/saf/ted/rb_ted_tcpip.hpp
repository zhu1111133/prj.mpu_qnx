//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#ifndef RB_TED_TCPIP_HPP_INCLUDED
#define RB_TED_TCPIP_HPP_INCLUDED

#include <cstdint>
#include <netinet/in.h>
#include <string>
#include <sys/socket.h>

namespace bosch
{
namespace vrte
{
namespace saf
{
namespace ted
{

class CTcpIp
{
public:
    CTcpIp();
    ~CTcpIp();
    bool isConnected(void);
    bool init(uint16_t f_port_u16);
    void terminate(void);
    void waitConnection(void);
    void closeConnection(void);
    int receiveData(std::string &f_data_r, uint32_t &f_length_ru32);
    int sendData(uint8_t f_retCode_u8, const std::string &f_data_r);
private:
    // Socket used for listening on incoming connections
    int m_socketListen_i = -1;
    // Socket used for established connections
    int m_socketConnect_i = -1;
    socklen_t length;
    struct sockaddr_in m_serverAddress;
    struct sockaddr m_clientAddress;
};

} // End of namespace ted
} // End of namespace saf
} // End of namespace vrte
} // End of namespace bosch

#endif // RB_TED_TCPIP_HPP_INCLUDED
