#include "message_component_impl.h"

namespace ara
{
namespace com
{
namespace someip
{
/**
 * \brief Constructor
 */
message_component_impl::message_component_impl()
{
}

/**
 * \brief Destructor
 */
message_component_impl::~message_component_impl()
{
}

/**
 * \brief Sets Parent Message
 * \param[out] parent_message as message_sd_impl
 */
void message_component_impl::set_parent_message(std::weak_ptr<message_sd_impl> parent_message)
{
    m_parent_message = parent_message;
}

/**
 * \brief Gets Parent Message
 * \return parent message as message_sd_impl
 */
std::weak_ptr<message_sd_impl> message_component_impl::get_parent_message() const
{
    return m_parent_message;
}

} // namespace someip
} // namespace com
} // namespace ara
