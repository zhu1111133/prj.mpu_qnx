#ifndef SOMEIP_MESSAGE_COMPONENT_IMPL_H
#define SOMEIP_MESSAGE_COMPONENT_IMPL_H

#include <memory>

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
    message_component_impl();
    ~message_component_impl();
    void set_parent_message(std::weak_ptr<message_sd_impl> parent_message);
    std::weak_ptr<message_sd_impl> get_parent_message() const;

private:
    std::weak_ptr<message_sd_impl> m_parent_message;
};
} // namespace someip
} // namespace com
} // namespace ara
#endif
