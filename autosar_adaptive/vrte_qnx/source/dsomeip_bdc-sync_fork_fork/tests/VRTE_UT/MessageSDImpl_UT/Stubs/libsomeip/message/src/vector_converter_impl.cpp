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
}

/**
 * \brief Sets uint8_t/uint16_t/uint32_t data to byte vector
 * \param[in] new_value Vector template
 */
template<typename T>
void vector_converter_impl::convert_to_bytes(T new_value)
{
}
void vector_converter_impl::convert_to_bytes(bool new_value)
{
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
}
template void vector_converter_impl::convert_to_object<uint8_t>(uint8_t& new_value);
template void vector_converter_impl::convert_to_object<uint16_t>(uint16_t& new_value);
template void vector_converter_impl::convert_to_object<uint32_t>(uint32_t& new_value);
template void vector_converter_impl::convert_to_object<bool>(bool& new_value);

} // namespace someip
} // namespace com
} // namespace ara
