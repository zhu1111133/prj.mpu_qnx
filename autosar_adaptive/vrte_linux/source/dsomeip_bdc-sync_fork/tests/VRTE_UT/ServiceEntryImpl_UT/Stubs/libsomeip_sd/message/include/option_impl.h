#ifndef SOMEIP_OPTION_IMPL_H
#define SOMEIP_OPTION_IMPL_H

#include "ara/core/vector.h"
#include "enumeration_types.h"
#include "message_component_impl.h"
#include "vector_converter_impl.h"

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

    void set_length(uint16_t length);
    void set_discardable_flag(bool enabled);

    void test_set_length(uint16_t length);

    void set_type(option_type type);

    option_type get_type() const;
    bool get_discardable_flag() const;
    uint16_t get_length() const;

    virtual void convert_to_bytes(ara::core::Vector<uint8_t>& p_vector) = 0;

    // byte vector accessors
    bool vector_set_option_common_fields(vector_converter_impl& option_byte_vector) const;
    void vector_get_option_common_fields(vector_converter_impl& option_byte_vector);

private:
    option_type m_type;
    bool m_enabled;

protected:
    uint16_t m_length;
};

} // namespace someip
} // namespace com
} // namespace ara
#endif
