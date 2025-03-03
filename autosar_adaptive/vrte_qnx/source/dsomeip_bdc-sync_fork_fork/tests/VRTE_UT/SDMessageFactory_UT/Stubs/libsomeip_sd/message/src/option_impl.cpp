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

void option_impl::set_discardable_flag(bool enabled)
{
    m_enabled = enabled;
}

void option_impl::set_type(option_type type)
{
    m_type = type;
}

option_type option_impl::get_type() const
{
    return m_type;
}

bool option_impl::get_discardable_flag() const
{
    return m_enabled;
}

uint16_t option_impl::get_length() const
{
    return m_length;
}

} // namespace someip
} // namespace com
} // namespace ara
