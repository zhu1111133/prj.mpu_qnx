#include "udp_communicator.h"

#include <thread>

namespace ara
{
namespace com
{
namespace someip
{
extern bool udp_rx_flag;
extern bool get_initial_state;
std::function<void(void)> udp_communicator::m_rx_msg_stub;

udp_communicator::udp_communicator()
{
}

udp_communicator::~udp_communicator()
{
    m_rx_msg_stub = nullptr;
}

void udp_communicator::stop()
{
}

bool udp_communicator::send_message(ara::core::Vector<uint8_t> tx_msg,
                                    const ara::core::String& addr,
                                    port_t port,
                                    int socket) const
{
    return true;
}

void udp_communicator::receive_message(ara::core::Vector<uint8_t>& p_vector,
                                       int socket,
                                       ip_endpoint_t& ip_endpoint) const
{
    std::this_thread::sleep_for(std::chrono::milliseconds(100));
    if (udp_rx_flag)
    {
        p_vector.resize(8);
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

bool udp_communicator::add_interface_name(int fd, const ara::core::String& addr)
{
    bool interface_added{true};
    ara::core::String key{"lo"};

    m_interface_map[key].emplace_back(fd);

    if (fd == 818)
    {
        interface_added = false;
    }

    return interface_added;
}

ara::core::String udp_communicator::get_interface_name(int fd)
{
    m_get_if_name_invoke_count++;

    ara::core::String interface_name{"lo"};

    if (fd == 1001)
    {
        interface_name = "";
    }

    return interface_name;
}

e_link_state_type udp_communicator::get_link_state(const ara::core::String& if_name, int fd)
{
    e_link_state_type state = e_link_state_type::E_LINK_UNKNOWN;

    if (get_initial_state)
    {
        get_initial_state = false;
        if (fd == 818)
        {
            state = e_link_state_type::E_LINK_UP;
        }
        else
        {
            state = e_link_state_type::E_LINK_DOWN;
        }
    }
    else
    {
        if (fd == 818)
        {
            state = e_link_state_type::E_LINK_DOWN;
        }
        else if (fd == 999)
        {
            state = e_link_state_type::E_LINK_UNKNOWN;
        }
        else if (fd == 1000)
        {
            state = e_link_state_type::E_LINK_DOWN;
        }
        else
        {
            state = e_link_state_type::E_LINK_UP;
        }
    }

    return state;
}

void udp_communicator::delete_interface_name(int fd)
{
    ara::core::String key = "lo";
    m_interface_map.erase(key);
}

void udp_communicator::set_rx_stub(std::function<void(void)> cbk)
{
    m_rx_msg_stub = cbk;
}

} // namespace someip
} // namespace com
} // namespace ara
