#include "service_discovery_manager.h"

namespace ara
{
namespace com
{
namespace someip
{
service_discovery_manager& service_discovery_manager::get()
{
    static service_discovery_manager the_sd_manager;
    return the_sd_manager;
}
} // namespace someip
} // namespace com
} // namespace ara
