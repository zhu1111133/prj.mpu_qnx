#ifndef SOMEIP_CONFIG_MANAGER_H
#define SOMEIP_CONFIG_MANAGER_H

#include "config_types.h"

namespace ara
{
namespace com
{
namespace someip
{
class config_manager
{

public:
    static config_manager& get_instance();

    std::shared_ptr<ara::com::someip::someip_config_s> m_aa_config = std::make_shared<ara::com::someip::someip_config_s>();
    std::shared_ptr<ara::com::someip::someip_config_s> m_sd_config = std::make_shared<ara::com::someip::someip_config_s>();
};

} // namespace someip
} // namespace com
} // namespace ara

#endif
