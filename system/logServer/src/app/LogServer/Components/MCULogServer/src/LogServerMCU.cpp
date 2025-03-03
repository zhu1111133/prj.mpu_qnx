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
#include <arpa/inet.h>
#include <netinet/in.h>
// #include <sys/types.h>
#include <sys/socket.h>
#include <unistd.h>
#include "LogServerMCU.h"
#include <cstring> // strerror declaration
#include <cerrno>  // errno declaration

using namespace wave3::log; /*PRQA S 2519, 3705 EOF*/

namespace wave3
{
namespace log
{

LogServerMCU::LogServerMCU()
    : m_logger(ara::log::CreateLogger("LGSV", "LogServer MCU", ara::log::LogLevel::kVerbose)) /*PRQA S 4050 EOF*/
    , m_Einc_Proxy(nullptr)
{
    m_unprocessedBytes_v.clear();
    m_unprocessedBytes_slave_v.clear();
    m_fd = 0;
}

LogServerMCU& LogServerMCU::getInstance()
{
    static LogServerMCU instance; /*PRQA S 2328 EOF*/
    return instance;
}

bool LogServerMCU::start()
{
    std::thread th(&LogServerMCU::thread_tcpserver, this);
    th.detach();
    return findAndSubscribeToEinc();
}

bool LogServerMCU::stop() const
{
    if (nullptr != m_Einc_Proxy) {
        m_Einc_Proxy->EventIncData.Unsubscribe();
        m_Einc_Proxy->EventIncStatus.Unsubscribe();
    }

    return true;
}

bool LogServerMCU::findAndSubscribeToEinc()
{
    m_logger.LogInfo() << "enter findAndSubscribeToEinc.";
    bool ret{false};

    if (m_Einc_Proxy == nullptr) {
        ara::com::InstanceIdentifier const insIden(wave3::einc::INST_IDENTIFIER_MCU_LOG);

        auto const serviceHandlesResult =
            com::bosch::wave3::einc::proxy::EincInterfaceProxy::FindService(insIden);
        if (serviceHandlesResult.HasValue()) {
            auto serviceHandles = serviceHandlesResult.Value();
            if (0 != serviceHandles.size()) {
                m_Einc_Proxy = std::make_unique<com::bosch::wave3::einc::proxy::EincInterfaceProxy>(
                    serviceHandles[0U]);
                std::ignore = m_Einc_Proxy->EventIncData.Subscribe(1);
                std::ignore = m_Einc_Proxy->EventIncData.SetReceiveHandler(
                    static_cast<ara::com::EventReceiveHandler>(std::bind(&LogServerMCU::receiveMsg, this)));

                std::ignore = m_Einc_Proxy->EventIncStatus.Subscribe(1);
                std::ignore = m_Einc_Proxy->EventIncStatus.SetReceiveHandler(
                    static_cast<ara::com::EventReceiveHandler>(std::bind(&LogServerMCU::receiveStatus, this)));

                ret = true;
            }
            else {
                ret = false;
                m_logger.LogInfo() << "einc server list is 0";
            }
        }
        else {
            ret = false;
            m_logger.LogInfo() << "einc server not found";
        }
    }

    return ret;
}

/************* Recv MCU Msg through EINC ************/
void LogServerMCU::receiveMsg()
{
    auto const result = m_Einc_Proxy->EventIncData.GetNewSamples(/* PRQA S 1724 EOF #RB_DEVIATION_PJ-W3_rcma_1724 */ /* PRQA S 2009 EOF #RB_DEVIATION_PJ-W3_qacpp_2008 */
                                                           [this](const ara::com::SamplePtr<const IncData> l_samples) {
                                                               processIncMsg(*l_samples);
                                                           });

    if (!result.HasValue()) {
        m_logger.LogError() << "No Inc data samples received!";
    }
}

void LogServerMCU::processIncMsg(const IncData& data) /* PRQA S 2755 EOF #RB_DEVIATION_PJ-W3_qacpp_2755 */
{
    //  msg status:
    //  0: NO ERROR
    // -1: EINC COUNTER ERROR
    // -2: E2E CRC ERROR
    // -3: EINC LINK ERROR
    // -4: EINC SEND/REC ERROR
    // -5: SYSTEM ERROR
    if (0 != data.msg_status) {
        if (-1 == data.msg_status) {
            m_logger.LogWarn() << "previous frame lost by einc";
        }
        else {
            m_logger.LogError() << "drop frame due to error in einc, status: " << data.msg_status;
            return;
        }
    }

    //handshake msg: 0xaa, 0x55, 0x55, 0x55
    //ack:           0xaa, 0x55, 0x55, 0x55
    if (0xaa == data.msg_id &&
        3 == data.msg_data.size() &&
        0x55 == data.msg_data[0] &&
        0x55 == data.msg_data[1] &&
        0x55 == data.msg_data[2])  //only send ack
    {
        std::vector<uint8_t> const v{0x55, 0x55, 0x55};
        std::ignore = sendIncMsg(true, data.origin, 0xaa, v, wave3::einc::CHAN_NAME_MCU_LOG);
        return;
    }
    //temprorily comment handing log message from inc, mcu dlt will be directly forwarded to rb-dltd
    return;
    if (data.origin == 0x02) {
        return processIncMsg_master(data);
    }
    else if (data.origin == 0x04) {
        return processIncMsg_slave(data);
    } /*PRQA S 4070 EOF*/
}
/*PRQA S 2008 EOF #RB_DEVIATION_PJ-W3_qacpp_2008*/
void LogServerMCU::processIncMsg_master(IncData data)
{
    ssize_t res = 0;
    if (m_fd > 0) {
        res = send(m_fd, data.msg_data.data(), data.msg_data.size(), 0);
        if (res < 0) {
            printf("send data to dlt fail\n");
        }
        return;
    }
    //m_logger.LogInfo() << "master whole pack received, size is " << data.msg_data.size();
    std::string str;
    //einc steal the first element as msg_id, need to fetch -- filled in 10/8
    //data.msg_data.insert(data.msg_data.begin(), data.msg_id);
    if (!m_unprocessedBytes_v.empty()) {
        //m_logger.LogInfo() << "master m_unprocessedBytes_v size is " << m_unprocessedBytes_v.size();
        std::ignore = data.msg_data.insert(data.msg_data.begin(), m_unprocessedBytes_v.begin(), m_unprocessedBytes_v.end());
        m_unprocessedBytes_v.clear();
    }

    //DLT HEADER: {'D','L','S',0x01}
    constexpr int32_t MSG_HEAD_SIZE = 32;
    uint16_t payload_len = 0;
    std::string ecuid, apid, ctid, prefix;                                                                            /* PRQA S 4107 EOF #RB_DEVIATION_PJ-W3_qacpp_4107 */
    for (size_t i = 0; i < data.msg_data.size(); ++i) /* PRQA S 4235, 4295 EOF #RB_DEVIATION_PJ-W3_qacpp_4235_4295 */ /* PRQA S 4297 EOF #RB_DEVIATION_PJ-W3_qacpp_4297 */
    {
        if (data.msg_data[i] == 'D' && /*PRQA S 3137 EOF*/
            data.msg_data[i + 1] == 'L' &&
            data.msg_data[i + 2] == 'S' &&
            data.msg_data[i + 3] == 0x01) {
            //get the start of dlt message: i+4
            //head size: 32, the last 2 byte is length
            if (i + 3 + MSG_HEAD_SIZE > data.msg_data.size()) {
                /* PRQA S 3000 EOF #RB_DEVIATION_PJ-W3_qacpp_3000 */
                std::ignore = m_unprocessedBytes_v.insert(m_unprocessedBytes_v.end(), data.msg_data.begin() + i, data.msg_data.end());
                break;
            }
            /*PRQA S 3080 EOF #RB_DEVIATION_PJ-W3_qacpp_3080*/
            payload_len = *(uint16_t*)(data.msg_data.data() + i + 3 + MSG_HEAD_SIZE - 1); /*PRQA S 3030, 3033 EOF*/
            if (payload_len > 0xff) {
                m_logger.LogWarn() << "master lost 1 frame";
                break;
            }
            if (i + 3 + MSG_HEAD_SIZE + payload_len > data.msg_data.size()) {
                std::ignore = m_unprocessedBytes_v.insert(m_unprocessedBytes_v.end(), data.msg_data.begin() + i, data.msg_data.end());
                break;
            }
            for (size_t j = i + 8; j < i + 8 + 4; ++j) {
                if (data.msg_data[j] != 0){
                    ecuid += data.msg_data[j]; /*PRQA S 4060, 4061, 3001, 3715 EOF*/
                }
                else{
                    break;
                }
            }
            for (size_t j = i + 22; j < i + 22 + 4; ++j) {
                if (data.msg_data[j] != 0){
                    apid += data.msg_data[j];
                }
                else{
                    break;
                }
            }
            for (size_t j = i + 26; j < i + 26 + 4; ++j) {
                if (data.msg_data[j] != 0){
                    ctid += data.msg_data[j];
                }
                else{
                    break;
                }
            }
            prefix = "[" + ecuid + "][" + apid + "][" + ctid + "][" + std::to_string((uint8_t)data.msg_data[i + 5]) + "]";
            //m_logger.LogInfo() << "master count is " << (uint8_t)data.msg_data[i+5];
            std::ignore = str.assign(data.msg_data.begin() + i + 3 + MSG_HEAD_SIZE + 1, data.msg_data.begin() + i + 3 + MSG_HEAD_SIZE + 1 + payload_len);
            m_logger.LogInfo() << prefix + str;
            ecuid.clear();
            apid.clear();
            ctid.clear();
            i = i + 3 + MSG_HEAD_SIZE + payload_len - 1;
        }
    }
}

void LogServerMCU::processIncMsg_slave(IncData data)
{
    //m_logger.LogInfo() << "slave whole pack received, size is " << data.msg_data.size();
    std::string str;
    //einc steal the first element as msg_id, need to fetch -- filled in 10/8
    //data.msg_data.insert(data.msg_data.begin(), data.msg_id);
    if (!m_unprocessedBytes_slave_v.empty()) {
        //m_logger.LogInfo() << "slave m_unprocessedBytes_slave_v size is " << m_unprocessedBytes_slave_v.size();
        std::ignore = data.msg_data.insert(data.msg_data.begin(), m_unprocessedBytes_slave_v.begin(), m_unprocessedBytes_slave_v.end());
        m_unprocessedBytes_slave_v.clear();
    }

    //DLT HEADER: {'D','L','S',0x01}
    constexpr int32_t MSG_HEAD_SIZE = 32;
    uint16_t payload_len = 0;
    std::string ecuid, apid, ctid, prefix;
    for (size_t i = 0; i < data.msg_data.size(); ++i) /*PRQA S 4235 EOF*/
    {
        if (data.msg_data[i] == 'D' &&
            data.msg_data[i + 1] == 'L' &&
            data.msg_data[i + 2] == 'S' &&
            data.msg_data[i + 3] == 0x01) {
            //get the start of dlt message: i+4
            //head size: 32, the last 2 byte is length
            if (i + 3 + MSG_HEAD_SIZE > data.msg_data.size()) {
                std::ignore = m_unprocessedBytes_slave_v.insert(m_unprocessedBytes_slave_v.end(), data.msg_data.begin() + i, data.msg_data.end());
                break;
            }
            payload_len = *(uint16_t*)(data.msg_data.data() + i + 3 + MSG_HEAD_SIZE - 1);
            if (payload_len > 0xff) {
                m_logger.LogWarn() << "slave lost 1 frame";
                break;
            }
            if (i + 3 + MSG_HEAD_SIZE + payload_len > data.msg_data.size()) {
                std::ignore = m_unprocessedBytes_slave_v.insert(m_unprocessedBytes_slave_v.end(), data.msg_data.begin() + i, data.msg_data.end());
                break;
            }
            for (size_t j = i + 8; j < i + 8 + 4; ++j) {
                if (data.msg_data[j] != 0)
                    ecuid += data.msg_data[j];
                else
                    break;
            }
            for (size_t j = i + 22; j < i + 22 + 4; ++j) {
                if (data.msg_data[j] != 0)
                    apid += data.msg_data[j];
                else
                    break;
            }
            for (size_t j = i + 26; j < i + 26 + 4; ++j) {
                if (data.msg_data[j] != 0)
                    ctid += data.msg_data[j];
                else
                    break;
            }
            prefix = "[" + ecuid + "][" + apid + "][" + ctid + "][" + std::to_string((uint8_t)data.msg_data[i + 5]) + "]";
            //m_logger.LogInfo() << "slave count is " << (uint8_t)data.msg_data[i+5];
            std::ignore = str.assign(data.msg_data.begin() + i + 3 + MSG_HEAD_SIZE + 1, data.msg_data.begin() + i + 3 + MSG_HEAD_SIZE + 1 + payload_len);
            m_logger.LogInfo() << prefix + str;
            ecuid.clear();
            apid.clear();
            ctid.clear();
            i = i + 3 + MSG_HEAD_SIZE + payload_len - 1;
        }
    }
}

/************* Recv EINC Status ************/
void LogServerMCU::receiveStatus()
{
    auto const result = m_Einc_Proxy->EventIncStatus.GetNewSamples(
        [this](const ara::com::SamplePtr<const IncStatus> l_samples) {
            m_logger.LogDebug() << "Received Inc status : " << l_samples->inc_status;
        });

    if (!result.HasValue()) {
        m_logger.LogError() << "No Inc status samples received!";
    }
}

bool LogServerMCU::sendIncMsg(bool async, uint8_t dest, uint8_t msg_id, std::vector<uint8_t> msg_data, std::string channel)
{
    bool ret{false};

    if (m_Einc_Proxy != nullptr) {
        if (async) {
            m_logger.LogInfo() << "send inc msg Async";
            m_Einc_Proxy->MethodSendIncDataAsync(dest, channel, msg_id, msg_data);
            ret = true;
        }
        else {
            m_logger.LogInfo() << "send inc msg Sync";
            auto result = m_Einc_Proxy->MethodSendIncDataSync(dest, channel, msg_id, msg_data);
            auto const output = result.get(); /*PRQA S 0469 EOF*/
            if (output.res == 0) {
                ret = true;
            }
            else {
                m_logger.LogError() << "Inc send sync failed , res = " << output.res;
            }
        }
    }
    else {
        m_logger.LogError() << "send Inc msg error";
        ret = false;
    }

    return ret;
}

void LogServerMCU::thread_tcpserver()
{
    int32_t sock = -1;
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Failed to create socket: ");
        std::exit(EXIT_FAILURE); /*PRQA S 5024 EOF*/
    }
    else {
        std::ignore = printf("sock is %d\n", sock);
    }

    constexpr int32_t on = 1;
    if ((setsockopt(sock, SOL_SOCKET, SO_REUSEADDR, &on, sizeof(on))) < 0) {
        perror("setsockopt failed");
        std::exit(EXIT_FAILURE);
    }
    else {
        std::ignore = printf("set sock opt success\n");
    }

    sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_port = htons(3491); /*PRQA S 3080 EOF*/
    std::ignore = inet_pton(AF_INET, "0.0.0.0", &addr.sin_addr);

    if (bind(sock, reinterpret_cast<sockaddr*>(&addr), sizeof(addr)) < 0) { /*PRQA S 3030 EOF*/
        perror("Failed to bind address of sock!");
        std::ignore = close(sock);
        std::exit(EXIT_FAILURE);
    }

    if (listen(sock, 100) < 0) {
        perror("Failed to listen on socket: ");
        std::ignore = close(sock);
        std::exit(EXIT_FAILURE);
    }

    while (true) {
        constexpr int32_t BUFFER_SIZE = 1024 * 1024;
        char* const buffer = new char[BUFFER_SIZE];
        sockaddr_in peerAddr;
        socklen_t sockLen = sizeof(peerAddr);
        m_fd = accept(sock, reinterpret_cast<sockaddr*>(&peerAddr), &sockLen); /*PRQA S 4126 EOF*/
        std::ignore = printf("New connection received: [%d]\n", m_fd);
        while (true) {
            if (recv(m_fd, buffer, BUFFER_SIZE, 0) <= 0) {
                perror("Failed to read data from client: ");
                std::cout << "Error: " << strerror(errno) << std::endl;
                std::ignore = close(m_fd);
                m_fd = 0;
                break;
            }
            //printf("data is %s\n", buffer);
#ifdef __LOG_SERVER_UT__
            break;
#endif
        }
#ifdef __LOG_SERVER_UT__
        break;
#endif
    }
#ifdef __LOG_SERVER_UT__
    std::exit(1);
#endif
}

}  // namespace log
}  // namespace wave3
