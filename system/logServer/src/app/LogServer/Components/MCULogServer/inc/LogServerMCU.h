/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================

#ifndef LOG_SERVER_MCU_H
#define LOG_SERVER_MCU_H
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Weffc++"
#pragma GCC diagnostic ignored "-Wshadow"
#pragma GCC diagnostic ignored "-Wconversion"
#pragma GCC diagnostic ignored "-Wreturn-type"
#pragma GCC diagnostic ignored "-Wswitch-enum"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wswitch-default"
#pragma GCC diagnostic ignored "-Wold-style-cast"
#pragma GCC diagnostic ignored "-Wstack-protector"
#pragma GCC diagnostic ignored "-Wstrict-overflow"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Wunused-parameter"
#pragma GCC diagnostic ignored "-Wnon-virtual-dtor"
#pragma GCC diagnostic ignored "-Wctor-dtor-privacy"
#pragma GCC diagnostic ignored "-Wpedantic"

#include "com/bosch/wave3/einc/eincinterface_proxy.h"
#pragma GCC diagnostic pop

#include "einc_channel.h"
// #include "Common.h"

namespace wave3
{
namespace log
{

class LogServerMCU /*PRQA S 2614, 2617 EOF*/
{
public:
    LogServerMCU();

    ~LogServerMCU() = default;

    ara::log::Logger m_logger;

    static LogServerMCU& getInstance();

    bool onTimer();

    void receiveMsg();

    void receiveStatus();

    bool start();

    bool stop() const;

protected:
private:
    // proxy
    std::unique_ptr<com::bosch::wave3::einc::proxy::EincInterfaceProxy> m_Einc_Proxy;
    /* data */

    bool findAndSubscribeToEinc();

    void processIncMsg(const IncData& data);
    void processIncMsg_master(IncData data);
    void processIncMsg_slave(IncData data);
    void thread_tcpserver();
    int m_fd;
    bool sendIncMsg(bool async, uint8_t dest, uint8_t msg_id, std::vector<uint8_t> msg_data, std::string channel = wave3::einc::CHAN_NAME_MCU_LOG);
    std::vector<uint8_t> m_unprocessedBytes_v;
    std::vector<uint8_t> m_unprocessedBytes_slave_v;
};

}  // namespace log
}  // namespace wave3

#endif /* LOG_SERVER_MCU_H*/
