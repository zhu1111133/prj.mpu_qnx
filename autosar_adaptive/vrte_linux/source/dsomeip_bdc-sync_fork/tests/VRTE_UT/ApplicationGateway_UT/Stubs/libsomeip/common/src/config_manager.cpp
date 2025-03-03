#include "config_manager.h"

#include <exception>

namespace ara
{
namespace com
{
namespace someip
{
someip_config_s config_manager::m_aa_config;
someip_config_s config_manager::m_sd_config;
bool config_manager::empty_config_flag = false;

/**
 * \brief Constructor
 */
config_manager::config_manager()
{
}

/**
 * \brief Destructor
 */
config_manager::~config_manager()
{
}

/**
 * \brief Gets instance of config_manager class
 * \return instance of config_manager class
 */
config_manager &config_manager::get_instance()
{
    static config_manager the_manager;

    return the_manager;
}

/**
 * \brief Gets the dispatch queue limit from thread config of AA
 *
 * \return Dispatch queue limit of AA
 */
uint32_t config_manager::get_dispatch_queue_limit()
{
    return m_aa_config.m_thread_config.dispatch_queue_limit;
}

/**
 * \brief Sets the dispatch queue limit from thread config of AA
 *
 * \return void
 */
void config_manager::set_dispatch_queue_limit(uint32_t limit)
{
    m_aa_config.m_thread_config.dispatch_queue_limit = static_cast<uint32_t>(limit);
}

} // namespace someip
} // namespace com
} // namespace ara
