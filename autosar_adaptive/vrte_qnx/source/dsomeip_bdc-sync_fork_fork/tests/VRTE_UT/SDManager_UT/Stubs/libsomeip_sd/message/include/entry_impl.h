#ifndef SOMEIP_ENTRY_IMPL_H
#define SOMEIP_ENTRY_IMPL_H

#include "message_component_impl.h"
#include "option_impl.h"

namespace ara
{
namespace com
{
namespace someip
{
class entry_impl : public message_component_impl
{
public:
    entry_impl() : m_service_id(0), m_instance_id(0), m_major_ver(0)
    {
    }
    virtual ~entry_impl()
    {
    }

    void set_service_id(uint16_t svc_id)
    {
        m_service_id = svc_id;
    }
    void set_instance_id(uint16_t inst_id)
    {
        m_instance_id = inst_id;
    }

    void set_major_ver(uint8_t mjr_ver)
    {
        m_major_ver = mjr_ver;
    }
    void set_ttl(uint32_t ttl)
    {
        m_ttl = ttl;
    }

    entry_type get_type() const
    {
        return m_type;
    }
    uint8_t get_first_option_run() const
    {
        return m_first_option_run;
    }
    uint8_t get_second_option_run() const
    {
        return m_second_option_run;
    }
    uint8_t get_num_first_option() const
    {
        return m_num_first_option;
    }
    uint8_t get_num_second_option() const
    {
        return m_num_second_option;
    }

    uint16_t get_service_id() const
    {
        return m_service_id;
    }
    uint16_t get_instance_id() const
    {
        return m_instance_id;
    }

    uint8_t get_major_ver() const
    {
        return m_major_ver;
    }
    uint32_t get_ttl() const
    {
        return m_ttl;
    }

    void add_option(int parent_options_size, const ara::core::Vector<std::shared_ptr<option_impl>>& options)
    {
    }

    uint8_t m_first_option_run, m_second_option_run, m_num_first_option, m_num_second_option;

    service_id_t m_service_id;
    instance_id_t m_instance_id;
    major_version_t m_major_ver;

    entry_type m_type;
    uint32_t m_ttl;
    counter_t counter;
};
} // namespace someip
} // namespace com
} // namespace ara
#endif
