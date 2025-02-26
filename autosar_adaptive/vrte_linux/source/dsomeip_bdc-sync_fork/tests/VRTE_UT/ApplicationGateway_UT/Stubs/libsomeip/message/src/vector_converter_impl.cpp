#include <cstring>
#include <vector_converter_impl.h>

namespace ara
{
namespace com
{
namespace someip
{
/**
 * \brief Constructor
 */
vector_converter_impl::vector_converter_impl()
{
}
/**
 * \brief Destructor
 */
vector_converter_impl::~vector_converter_impl()
{
}

/**
 * \brief Set vector data to byte vector
 * \param[in] new_value Vector data
 */
void vector_converter_impl::convert_to_bytes(ara::core::Vector<uint8_t>& new_value)
{
    size_t prev_size = base_vector_.size();
    try
    {
        base_vector_.resize(prev_size + new_value.size());
    }
    catch (std::exception& e)
    {
        LOG_ERROR("exception occurred:" << e.what())
    }
    memcpy(base_vector_.data() + prev_size, new_value.data(), new_value.size());
}

/**
 * \brief Sets uint8_t/uint16_t/uint32_t data to byte vector
 * \param[in] new_value Vector template
 */
template<typename T>
void vector_converter_impl::convert_to_bytes(T new_value)
{
    for (int i = (int)sizeof(T) - 1; i >= 0; i--)
    {
        base_vector_.emplace_back((uint8_t)(new_value >> (i * 8)));
    }
}
void vector_converter_impl::convert_to_bytes(bool new_value)
{
    base_vector_.emplace_back(static_cast<uint8_t>(new_value));
}
template void vector_converter_impl::convert_to_bytes<uint8_t>(uint8_t new_value);
template void vector_converter_impl::convert_to_bytes<uint16_t>(uint16_t new_value);
template void vector_converter_impl::convert_to_bytes<uint32_t>(uint32_t new_value);
// template void vector_converter_impl::convert_to_bytes<bool>(bool new_value);

/**
 * \brief uint8_t/uint16_t/uint32_t data from byte vector
 * \param[out] new_value Vector template
 */
template<typename T>
void vector_converter_impl::convert_to_object(T& new_value)
{
    size_t size = sizeof(T);

    new_value = 0;

    if ((iterator + size) <= base_vector_.size())
    {
        for (size_t i = 0; i < size; i++)
        {
            new_value = static_cast<T>(new_value | (base_vector_[iterator + i] << ((size - 1 - i) * 8)));
        }
        iterator += sizeof(T);
    }
}
template void vector_converter_impl::convert_to_object<uint8_t>(uint8_t& new_value);
template void vector_converter_impl::convert_to_object<uint16_t>(uint16_t& new_value);
template void vector_converter_impl::convert_to_object<uint32_t>(uint32_t& new_value);
template void vector_converter_impl::convert_to_object<bool>(bool& new_value);

} // namespace someip
} // namespace com
} // namespace ara
