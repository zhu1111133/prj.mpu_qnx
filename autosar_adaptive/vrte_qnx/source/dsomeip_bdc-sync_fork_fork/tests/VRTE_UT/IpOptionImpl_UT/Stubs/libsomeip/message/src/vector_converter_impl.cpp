#include <cstring>
#include <vector_converter_impl.h>

namespace ara
{
namespace com
{
namespace someip
{
vector_converter_impl::vector_converter_impl()
{
}

vector_converter_impl::~vector_converter_impl()
{
}

template<typename T>
void vector_converter_impl::convert_to_bytes(T new_value)
{
    for (int i = (int)sizeof(T) - 1; i >= 0; i--)
    {
        base_vector_.emplace_back((uint8_t)(new_value >> (i * 8)));
    }
}
template void vector_converter_impl::convert_to_bytes<uint8_t>(uint8_t new_value);
template void vector_converter_impl::convert_to_bytes<uint16_t>(uint16_t new_value);

template<typename T>
void vector_converter_impl::convert_to_object(T& new_value)
{
    int size = (int)sizeof(T);

    new_value = 0;

    for (int i = 0; i < size; i++)
    {
        new_value = static_cast<T>(new_value | (((T)base_vector_[iterator + i] << ((size - 1 - i) * 8))));
    }
    iterator += (int)sizeof(T);
}
template void vector_converter_impl::convert_to_object<uint8_t>(uint8_t& new_value);
template void vector_converter_impl::convert_to_object<uint16_t>(uint16_t& new_value);

} // namespace someip
} // namespace com
} // namespace ara
