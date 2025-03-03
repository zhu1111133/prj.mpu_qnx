#include "entry_impl.h"

#include "enumeration_types.h"
#include "message_sd_impl.h"
#include "option_impl.h"

namespace ara
{
namespace com
{
namespace someip
{
entry_impl::entry_impl()
    : m_type(entry_type::FIND_SERVICE), m_service_id(0), m_instance_id(0), m_major_version_id(0), m_ttl(0)
{
}

entry_impl::~entry_impl()
{
}

void entry_impl::set_type(entry_type type)
{
    m_type = type;
}

void entry_impl::set_service_id(uint16_t svc_id)
{
    m_service_id = svc_id;
}

void entry_impl::set_instance_id(uint16_t inst_id)
{
    m_instance_id = inst_id;
}

void entry_impl::set_major_ver(uint8_t mjr_ver)
{
    m_major_version_id = mjr_ver;
}

void entry_impl::set_ttl(uint32_t ttl)
{
    m_ttl = ttl;
}

void entry_impl::add_option(std::shared_ptr<option_impl> option)
{
    uint16_t index_input = FAIL_VALUE;
    if (m_first_option.m_num_of_options == 0)
    {
        m_first_option.m_num_of_options++;
        m_first_option.m_index_of_option = static_cast<uint8_t>(index_input);
        m_first_option.m_option_type     = option->get_type();
    }
    else
    {
        m_first_option.m_num_of_options++;
    }
}

entry_type entry_impl::get_type() const
{
    return m_type;
}

uint16_t entry_impl::get_service_id() const
{
    return m_service_id;
}

uint16_t entry_impl::get_instance_id() const
{
    return m_instance_id;
}

uint8_t entry_impl::get_major_ver() const
{
    return m_major_version_id;
}

uint32_t entry_impl::get_ttl() const
{
    return m_ttl;
}

uint8_t entry_impl::get_first_option_run() const
{
    return m_first_option.m_index_of_option;
}

uint8_t entry_impl::get_second_option_run() const
{
    return m_second_option.m_index_of_option;
}

uint8_t entry_impl::get_num_first_option() const
{
    return m_first_option.m_num_of_options;
}

uint8_t entry_impl::get_num_second_option() const
{
    return m_second_option.m_num_of_options;
}

} // namespace someip
} // namespace com
} // namespace ara
