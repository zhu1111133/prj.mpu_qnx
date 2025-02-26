#include "primitive_types.h"

#include <service_entry_impl.h>

namespace ara
{
namespace com
{
namespace someip
{
service_entry_impl::service_entry_impl() : m_minor_version(0)
{
    set_type(entry_type::FIND_SERVICE);
}

service_entry_impl::service_entry_impl(uint8_t stream[], int size) : m_minor_version(0)
{
    if (stream[0] == 0x00)
    {
        set_type(entry_type::FIND_SERVICE);
    }
    else if (stream[0] == 0x01)
    {
        set_type(entry_type::OFFER_SERVICE);
    }
}

service_entry_impl::~service_entry_impl()
{
}

void service_entry_impl::set_minor_version(minor_version_t minor_v)
{
    m_minor_version = minor_v;
}

minor_version_t service_entry_impl::get_minor_version() const
{
    return m_minor_version;
}

void service_entry_impl::convert_to_bytes(ara::core::Vector<uint8_t>& p_vector)
{
}

} // namespace someip
} // namespace com
} // namespace ara
