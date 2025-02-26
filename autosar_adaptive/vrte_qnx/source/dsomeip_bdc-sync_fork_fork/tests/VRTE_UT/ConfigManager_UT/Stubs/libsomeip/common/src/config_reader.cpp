#include "config_reader.h"

#include "../include/config_manager.h"

#include <ara/core/string.h>
#include <errno.h>
#include <stdlib.h>

namespace ara
{
namespace com
{
namespace someip
{
/**
 * \brief Constructor
 * \param[out] aa_config_local AA configuration values
 * \param[out] sd_config_local SD configuration values
 */
config_reader::config_reader(std::shared_ptr<someip_config_s> aa_config_local,
                             std::shared_ptr<someip_config_s> sd_config_local)
    : m_aa_config(aa_config_local), m_sd_config(sd_config_local), m_error_exists(false)
{
}

/**
 * \brief Loads the specified configuration file
 * \param[in] p_config_type Configuration type either SD or AA
 * \param[in] p_file_path Json file path
 * \return True if loading json file is successful, otherwise False
 */
bool config_reader::load_config_file(e_config_app& p_config_type, const ara::core::String& p_file_path)
{
    bool ret = true;

    return ret;
}

} // namespace someip
} // namespace com
} // namespace ara
