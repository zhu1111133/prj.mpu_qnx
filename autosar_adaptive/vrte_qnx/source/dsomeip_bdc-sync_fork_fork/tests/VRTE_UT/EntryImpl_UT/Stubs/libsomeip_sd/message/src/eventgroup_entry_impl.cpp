#include "primitive_types.h"

#include <eventgroup_entry_impl.h>

namespace ara
{
namespace com
{
namespace someip
{
/**
 * \brief Constructor
 */
eventgroup_entry_impl::eventgroup_entry_impl()
    : m_counter(0),
      m_eventgroup_id(0),
      m_reserved(0),
      m_reserved_second(0),
      m_minor_version(0)
{
    set_type(entry_type::SUBS_EVENT_GRP);
}

/**
 * \brief Constructor
 * \param[in] stream[]
 * \param[in] size
 */
eventgroup_entry_impl::eventgroup_entry_impl(uint8_t stream[], int size)
    : m_counter(0),
      m_eventgroup_id(0),
      m_reserved(0),
      m_reserved_second(0),
      m_minor_version(0)
{
    // vector_converter_impl bytes;
    // bytes.base_vector_.insert(bytes.base_vector_.end(), stream, stream + size);

    // vector_get_eventgroup_entry(bytes);
    if (stream[0] == 0x06)
    {
        set_type(entry_type::SUBS_EVENT_GRP);
    }
    else if (stream[0] == 0x07)
    {
        set_type(entry_type::SUBS_EVENT_GRP_ACK);
    }
}

/**
 * \brief Destructor
 */
eventgroup_entry_impl::~eventgroup_entry_impl()
{
}

/**
 * \brief Sets the Minor Version
 * \param[in] minor_v Minor version of the service or service instance
 */
void eventgroup_entry_impl::set_minor_version(uint32_t minor_v)
{
    this->m_minor_version = minor_v;
}

/**
 * \brief Sets the Evengroup Conter in Eventgroup Entry
 * \param[in] counter Eventgroup Counter as uint8_t
 */
void eventgroup_entry_impl::set_counter(uint8_t counter)
{
}

/**
 * \brief Sets the Eventgroup ID
 * \param[in] eventgroup_id Eventgroup ID of the service or service instance
 */
void eventgroup_entry_impl::set_eventgroup_id(uint16_t eventgroup_id)
{
    m_eventgroup_id = eventgroup_id;
}

/**
 * \brief Sets the Reserved value
 * \param[in] reserved Reserved value of subscribe eventgroup entry
 */
void eventgroup_entry_impl::set_reserved(uint8_t reserved)
{
    m_reserved = reserved;
}

/**
 * \brief Sets the Reserved2 value
 * \param[in] reserved_second Reserved2 value of subscribe eventgroup entry
 */
void eventgroup_entry_impl::set_reserved_second(uint8_t reserved_second)
{
    m_reserved_second = reserved_second;
}

/**
 * \brief Gets the Eventgroup Entry Counter
 * \return Eventgroup Entry Counter as uint8_t
 */
uint8_t eventgroup_entry_impl::get_counter() const
{
    return m_counter;
}

/**
 * \brief Gets the Eventgroup ID
 * \return Eventgroup ID as uint16_t
 */
uint16_t eventgroup_entry_impl::get_eventgroup_id() const
{
    return m_eventgroup_id;
}

/**
 * \brief Gets the Minor Version
 * \return Minor Version as minor_version_t
 */
minor_version_t eventgroup_entry_impl::get_minor_version() const
{
    return m_minor_version;
}

/**
 * \brief Gets the Reserved value
 * \return Reserved value as uint8_t
 */
uint8_t eventgroup_entry_impl::get_reserved() const
{
    return m_reserved;
}

/**
 * \brief Gets the Reserved2 value
 * \return Reserved2 value as uint8_t
 */
uint8_t eventgroup_entry_impl::get_reserved_second() const
{
    return m_reserved_second;
}

/**
 * \brief Converts Eventgroup Entry to bytes
 * \return Eventgroup Entry bytes as vector of uint8_t
 */
void eventgroup_entry_impl::convert_to_bytes(ara::core::Vector<uint8_t>& p_vector)
{
}

/**
 * \brief Converts Eventgroup Entry object to bytes
 * \param[out] entry_byte_vector (vector_converter_impl) converter of object to bytes
 */
void eventgroup_entry_impl::vector_set_eventgroup_entry(vector_converter_impl& entry_byte_vector) const
{
}

/**
 * \brief Converts Eventgroup Entry from bytes to object
 * \param[out] entry_byte_vector (vector_converter_impl) converter of bytes to object
 */
void eventgroup_entry_impl::vector_get_eventgroup_entry(vector_converter_impl& entry_byte_vector)
{
}
} // namespace someip
} // namespace com
} // namespace ara
