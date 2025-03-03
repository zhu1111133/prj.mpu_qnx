#ifndef SOMEIP_ENTRY_IMPL_H
#define SOMEIP_ENTRY_IMPL_H

#include "message_component_impl.h"
#include "primitive_types.h"

namespace ara
{
namespace com
{
namespace someip
{
struct option_s
{
    uint8_t m_num_of_options  = 0;
    uint8_t m_index_of_option = 0;
    option_type m_option_type;
};
extern bool m_return_unknown_option;

class entry_impl : public message_component_impl
{
public:
    entry_impl()
    {
    }
    virtual ~entry_impl()
    {
    }

    entry_type get_type()
    {
        return m_type;
    }
    uint8_t get_num_first_option()
    {
        return m_first_option.m_num_of_options;
    }
    uint8_t get_num_second_option()
    {
        return m_second_option.m_num_of_options;
    }

    uint16_t get_service_id()
    {
        return m_service_id;
    }
    uint16_t get_instance_id()
    {
        return m_instance_id;
    }

    uint8_t get_major_ver()
    {
        return m_major_version_id;
    }

    static allowed_option_type get_allowed_option_type(option_type option)
    {
        allowed_option_type ret = allowed_option_type::UNKNOWN;

        if (!m_return_unknown_option)
        {
            if (option == option_type::IPv4_ENDPOINT)
            {
                ret = allowed_option_type::ENDPOINT;
            }
            else if (option == option_type::IPv4_MULTICAST)
            {
                ret = allowed_option_type::MULTICAST;
            }
        }

        return ret;
    }

    entry_type m_type;
    option_s m_first_option;
    option_s m_second_option;

    uint16_t m_service_id;
    uint16_t m_instance_id;

    uint8_t m_major_version_id;
};
} // namespace someip
} // namespace com
} // namespace ara
#endif
