#include "primitive_types.h"

#include <eventgroup_entry_impl.h>

namespace ara
{
namespace com
{
namespace someip
{
eventgroup_entry_impl::eventgroup_entry_impl()
    : m_counter(0),
      m_eventgroup_id(0),
      m_reserved(0),
      m_reserved_second(0),
      m_minor_version(0)
{
    set_type(entry_type::SUBS_EVENT_GRP);
}

eventgroup_entry_impl::eventgroup_entry_impl(uint8_t stream[], int size)
    : m_counter(0),
      m_eventgroup_id(0),
      m_reserved(0),
      m_reserved_second(0),
      m_minor_version(0)
{
    if (stream[0] == 0x06)
    {
        set_type(entry_type::SUBS_EVENT_GRP);
    }
    else if (stream[0] == 0x07)
    {
        set_type(entry_type::SUBS_EVENT_GRP_ACK);
    }
}

eventgroup_entry_impl::~eventgroup_entry_impl()
{
}

void eventgroup_entry_impl::set_counter(uint8_t counter)
{
    // Accept only up to 4 bits
    if (counter <= 0x0F)
    {
        m_counter = counter;
    }
}

void eventgroup_entry_impl::set_eventgroup_id(uint16_t eventgroup_id)
{
    m_eventgroup_id = eventgroup_id;
}

void eventgroup_entry_impl::set_reserved(uint8_t reserved)
{
    m_reserved = reserved;
}

void eventgroup_entry_impl::set_reserved_second(uint8_t reserved_second)
{
    m_reserved_second = reserved_second;
}

void eventgroup_entry_impl::convert_to_bytes(ara::core::Vector<uint8_t>& p_vector)
{
}

uint8_t eventgroup_entry_impl::get_counter() const
{
    return m_counter;
}

uint16_t eventgroup_entry_impl::get_eventgroup_id() const
{
    return m_eventgroup_id;
}

minor_version_t eventgroup_entry_impl::get_minor_version() const
{
    return m_minor_version;
}

uint8_t eventgroup_entry_impl::get_reserved() const
{
    return m_reserved;
}

uint8_t eventgroup_entry_impl::get_reserved_second() const
{
    return m_reserved_second;
}

} // namespace someip
} // namespace com
} // namespace ara
