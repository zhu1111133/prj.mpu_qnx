#include "primitive_types.h"

#include <service_entry_impl.h>

namespace ara
{
namespace com
{
namespace someip
{
/**
 * \brief Constructor
 */
service_entry_impl::service_entry_impl() : m_minor_version(0)
{
    set_type(entry_type::OFFER_SERVICE);
}

/**
 * \brief Constructor
 * \param[in] stream[]
 * \param[in] size
 */
service_entry_impl::service_entry_impl(uint8_t stream[], int size) : m_minor_version(0)
{
    if (stream[0] == 0x00)
    {
        set_type(entry_type::FIND_SERVICE);
    }
    else if (stream[0] == 0x01)
    {
        set_type(entry_type::OFFER_SERVICE);
    }
}

/**
 * \brief Destructor
 */
service_entry_impl::~service_entry_impl()
{
}

/**
 * \brief Sets the minor version
 * \param[in] minor_v Value of minor version
 */
void service_entry_impl::set_minor_version(minor_version_t minor_v)
{
    m_minor_version = minor_v;
}

/**
 * \brief Retrieves the minor version
 * \return minor_v Value of minor version in uint32_t format
 */
minor_version_t service_entry_impl::get_minor_version() const
{
    return m_minor_version;
}

/**
 * \brief Converts Service Entry into Bytes
 * \return bytes as vector of uint8_t
 */
void service_entry_impl::convert_to_bytes(ara::core::Vector<uint8_t>& p_vector)
{
    p_vector.emplace_back(0x00);
    p_vector.emplace_back(0x01);
    p_vector.emplace_back(0x02);
    p_vector.emplace_back(0x03);
    p_vector.emplace_back(0x04);
    p_vector.emplace_back(0x05);
    p_vector.emplace_back(0x06);
    p_vector.emplace_back(0x07);
    p_vector.emplace_back(0x08);
    p_vector.emplace_back(0x09);
    p_vector.emplace_back(0x0A);
    p_vector.emplace_back(0x0B);
    p_vector.emplace_back(0x0C);
    p_vector.emplace_back(0x0D);
    p_vector.emplace_back(0x0E);
    p_vector.emplace_back(0x0F);
}

/**
 * \brief Converts Service Entry Object into Bytes
 * \param[out] entry_byte_vector (vector_converter_impl) converter of object to bytes
 */
void service_entry_impl::vector_set_service_entry(vector_converter_impl& entry_byte_vector) const
{
}

/**
 * \brief Converts Service Entry Bytes into Object
 * \param[out] entry_byte_vector (vector_converter_impl) converter of bytes to object
 */
void service_entry_impl::vector_get_service_entry(vector_converter_impl& entry_byte_vector)
{
}

} // namespace someip
} // namespace com
} // namespace ara
