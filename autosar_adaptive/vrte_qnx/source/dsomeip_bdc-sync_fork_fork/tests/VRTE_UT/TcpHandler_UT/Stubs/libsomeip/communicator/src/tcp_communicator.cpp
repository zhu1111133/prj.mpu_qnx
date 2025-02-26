#include "tcp_communicator.h"

namespace ara
{
namespace com
{
namespace someip
{
tcp_stop_cbk_t tcp_communicator::m_tcp_stop_handler;
std::function<void(void)> tcp_communicator::m_rx_msg_stub;
bool tcp_communicator::rx_enabled = false;

tcp_communicator::tcp_communicator()
{
}
tcp_communicator::~tcp_communicator()
{
    m_rx_msg_stub      = nullptr;
    m_tcp_stop_handler = nullptr;
}
void tcp_communicator::stop()
{
    if (m_tcp_stop_handler != nullptr)
    {
        m_tcp_stop_handler(true);
    }
}
bool tcp_communicator::send_message(ara::core::Vector<uint8_t>&& tx_msg,
                                    const ara::core::String& addr,
                                    port_t port,
                                    int socket) const
{
    bool result = true;

    if (port == 999)
    {
        result = false;
    }

    return result;
}
void tcp_communicator::receive_message(ara::core::Vector<uint8_t>& p_vector,
                                       int socket,
                                       ip_endpoint_t& ip_endpoint) const
{
    if (rx_enabled)
    {
        // give time for poll_cbk thread to process
        std::this_thread::sleep_for(std::chrono::milliseconds(200));
        ara::core::Vector<uint8_t> rx_single_packet_msg
            = {0x00, 0x64, 0x00, 0x01, // Message ID (Service ID/Method ID)
               0x00, 0x00, 0x00, 0x08, // Length
               0x00, 0x04, 0x00, 0x05, // Request ID (Client ID/Session ID)
               0x06, 0x07, 0x00, 0x00, // Protocol version, Interface version, Message Type, Return Code
               0x01, 0x02, 0x03, 0x04, 0x01, 0x02, 0x03, 0x04};

        p_vector.resize(rx_single_packet_msg.size());
        memcpy(p_vector.data(), rx_single_packet_msg.data(), rx_single_packet_msg.size());
    }
    else
    {
        p_vector.clear();
    }
    if (m_rx_msg_stub)
    {
        m_rx_msg_stub();
    }
}

void tcp_communicator::set_stop_handler_stub(tcp_stop_cbk_t tcp_stop_handler_cbk)
{
    m_tcp_stop_handler = tcp_stop_handler_cbk;
}

void tcp_communicator::set_rx_stub(std::function<void(void)> cbk)
{
    m_rx_msg_stub = cbk;
}

} // namespace someip
} // namespace com
} // namespace ara
