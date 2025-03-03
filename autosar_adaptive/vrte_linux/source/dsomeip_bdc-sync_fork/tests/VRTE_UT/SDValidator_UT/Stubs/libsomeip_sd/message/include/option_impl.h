#ifndef SOMEIP_OPTION_IMPL_H
#define SOMEIP_OPTION_IMPL_H

#include "message_component_impl.h"

namespace ara
{
namespace com
{
namespace someip
{
class option_impl : public message_component_impl
{
public:
    option_impl()
    {
    }
    virtual ~option_impl()
    {
    }
    option_type get_type()
    {
        return m_type;
    }
    uint16_t get_length()
    {  
        return m_length;
    }
    option_type m_type;
    uint16_t m_length;
};

} // namespace someip
} // namespace com
} // namespace ara
#endif
