#include "message_sd_impl.h"

#include "defines.h"
#include "eventgroup_entry_impl.h"
#include "ip_option_impl.h"
#include "service_entry_impl.h"

#include <vector>

namespace ara
{
namespace com
{
namespace someip
{
/**
 * \brief Constructor
 */
message_sd_impl::message_sd_impl()
    : m_reboot_enabled(true),
      m_unicast_enabled(true),
      m_length_of_entries(0),
      m_length_of_options(0)
{
}

/**
 * \brief Destructor
 */
message_sd_impl::~message_sd_impl()
{
}

/**
 * \brief Sets the Reboot Flag
 * \param[in] enabled boolean value for Reboot Flag
 */
void message_sd_impl::set_reboot_flag(bool enabled)
{
    m_reboot_enabled = enabled;
}

/**
 * \brief Sets the Unicast Flag
 * \param[in] enabled boolean value for Unicast Flag
 */
void message_sd_impl::set_unicast_flag(bool enabled)
{
    m_unicast_enabled = enabled;
}

/**
 * \brief Sets the Length of Entries
 * \param[in] entries_length Length of Entries in uint32_t format
 */
void message_sd_impl::set_length_of_entries(uint32_t entries_length)
{
    m_length_of_entries = entries_length;
}

/**
 * \brief Sets the Length of Options
 * \param[in] options_length Length of Options in uint32_t format
 */
void message_sd_impl::set_length_of_options(uint32_t options_length)
{
    m_length_of_options = options_length;
}

/**
 * \brief Gets the Reboot Flag
 * \return Reboot Flag in boolean format
 */
bool message_sd_impl::get_reboot_flag()
{
    return m_reboot_enabled;
}

/**
 * \brief Gets the Unicast Flag
 * \return Unicast Flag in boolean format
 */
bool message_sd_impl::get_unicast_flag()
{
    return m_unicast_enabled;
}

/**
 * \brief Gets the Length of Entries
 * \return length of entries in uint32_t format
 */
uint32_t message_sd_impl::get_length_of_entries()
{
    return m_length_of_entries;
}

/**
 * \brief Gets the Length of Options
 * \return length of options in uint32_t format
 */
uint32_t message_sd_impl::get_length_of_options()
{
    return m_length_of_options;
}

} // namespace someip
} // namespace com
} // namespace ara
