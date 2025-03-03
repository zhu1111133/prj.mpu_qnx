#include "option_impl.h"

namespace ara
{
namespace com
{
namespace someip
{
option_impl::option_impl() : m_type(option_type::UNKNOWN), m_enabled(false), m_length(0)
{
}

option_impl::~option_impl()
{
}

void option_impl::set_length(uint16_t length)
{
    m_length = length;
}

option_type option_impl::get_type() const
{
    return m_type;
}

void option_impl::set_type(option_type type)
{
    m_type = type;
}

bool option_impl::vector_set_option_common_fields(vector_converter_impl& option_byte_vector) const
{
    return false;
}

void option_impl::vector_get_option_common_fields(vector_converter_impl& option_byte_vector)
{
}

uint16_t option_impl::get_length() const
{
    return m_length;
}

} // namespace someip
} // namespace com
} // namespace ara
