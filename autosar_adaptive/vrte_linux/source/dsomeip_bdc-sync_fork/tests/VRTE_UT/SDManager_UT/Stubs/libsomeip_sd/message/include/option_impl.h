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
    void set_type(option_type type)
    {
        m_type = type;
    }

    option_type m_type;
};

} // namespace someip
} // namespace com
} // namespace ara
#endif
