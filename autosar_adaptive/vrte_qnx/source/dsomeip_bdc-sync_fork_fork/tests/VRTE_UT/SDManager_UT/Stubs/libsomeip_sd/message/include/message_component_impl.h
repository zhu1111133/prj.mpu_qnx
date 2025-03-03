#ifndef SOMEIP_MESSAGE_COMPONENT_IMPL_H
#define SOMEIP_MESSAGE_COMPONENT_IMPL_H

namespace ara
{
namespace com
{
namespace someip
{
class message_sd_impl;

class message_component_impl
{
public:
    void set_parent_message(std::weak_ptr<message_sd_impl> parent_message)
    {
    }
};
} // namespace someip
} // namespace com
} // namespace ara
#endif
