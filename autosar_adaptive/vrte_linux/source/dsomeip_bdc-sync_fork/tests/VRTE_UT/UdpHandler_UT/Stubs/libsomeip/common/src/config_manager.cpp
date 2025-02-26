#include "config_manager.h"

namespace ara
{
namespace com
{
namespace someip
{

config_manager& config_manager::get_instance()
{
    static config_manager the_manager;
    return the_manager;
}

} // namespace someip
} // namespace com
} // namespace ara
