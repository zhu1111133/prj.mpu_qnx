#include "option_impl.h"

namespace ara
{
namespace com
{
namespace someip
{
/**
 * \brief Constructor
 */
option_impl::option_impl() : m_type(option_type::UNKNOWN), m_enabled(false), m_length(0)
{
}

/**
 * \brief Destructor
 */
option_impl::~option_impl()
{
}

/**
 * \brief Sets the Length
 * \param[in] length Length in uint16_t format
 */
void option_impl::set_length(uint16_t length)
{
    m_length = length;
}

/**
 * \brief Sets the Discardable Flag
 * \param[in] enabled Discardable Flag in bool format
 */
void option_impl::set_discardable_flag(bool enabled)
{
    m_enabled = enabled;
}

/**
 * \brief Sets the Option Type
 * \param[in] type Option type in option_type format
 */
void option_impl::set_type(option_type type)
{
    m_type = type;
}

/**
 * \brief Gets the Option Type
 * \return Option Type in option_type format
 */
option_type option_impl::get_type() const
{
    return m_type;
}

/**
 * \brief Gets the Discardable Flag
 * \return Discardable Flag in bool format
 */
bool option_impl::get_discardable_flag() const
{
    return m_enabled;
}

/**
 * \brief Gets the Length
 * \return Length in int format
 */
uint16_t option_impl::get_length() const
{
    return m_length;
}

/**
 * \brief Converts Option into Bytes
 * \param[out] option_byte_vector (vector_converter_impl) converter of object to bytes
 * \return bool true
 */
bool option_impl::vector_set_option_common_fields(vector_converter_impl& option_byte_vector) const
{
    bool ret = true;
    return ret;
}

/**
 * \brief Converts Option from bytes to object
 * \param[out] option_byte_vector (vector_converter_impl) converter of bytes to object
 */
void option_impl::vector_get_option_common_fields(vector_converter_impl& option_byte_vector)
{
}

} // namespace someip
} // namespace com
} // namespace ara
