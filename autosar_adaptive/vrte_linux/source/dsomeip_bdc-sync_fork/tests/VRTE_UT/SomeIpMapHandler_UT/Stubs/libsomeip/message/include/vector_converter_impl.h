#ifndef SOMEIP_VECTOR_CONVERTER_IMPL_H
#define SOMEIP_VECTOR_CONVERTER_IMPL_H

#include <ara/core/vector.h>

namespace ara
{
namespace com
{
namespace someip
{
class vector_converter_impl
{
public:
    vector_converter_impl();
    virtual ~vector_converter_impl();
    template<typename T>
    void convert_to_bytes(T new_value);
    void convert_to_bytes(bool new_value);
    inline void set_converted(ara::core::Vector<uint8_t>& p_vector)
    {
    }
};
} // namespace someip
} // namespace com
} // namespace ara
#endif