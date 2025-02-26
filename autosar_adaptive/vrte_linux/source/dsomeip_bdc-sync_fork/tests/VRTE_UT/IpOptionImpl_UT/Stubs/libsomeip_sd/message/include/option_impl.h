#ifndef SOMEIP_OPTION_IMPL_H
#define SOMEIP_OPTION_IMPL_H

#include "ara/core/vector.h"

#include <iostream>

namespace ara
{
namespace com
{
namespace someip
{
class option_impl : public message_component_impl
{
public:
    option_impl();
    virtual ~option_impl();

    void set_type(option_type type);
    void set_length(uint16_t length);
    uint16_t get_length();
    option_type get_type();

    bool vector_set_option_common_fields(vector_converter_impl& option_byte_vector) const;
    void vector_get_option_common_fields(vector_converter_impl& option_byte_vector);

protected:
    uint16_t m_length;
};

} // namespace someip
} // namespace com
} // namespace ara
#endif
