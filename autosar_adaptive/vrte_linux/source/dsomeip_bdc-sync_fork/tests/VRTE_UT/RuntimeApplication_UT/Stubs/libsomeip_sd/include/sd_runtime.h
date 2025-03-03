#ifndef SOMEIP_SD_IF_H
#define SOMEIP_SD_IF_H

#include "ara/core/string.h"
#include "sd_handler_types.h"

#include <memory>

namespace ara
{
namespace com
{
namespace someip
{

class sd_runtime
{
public:
    sd_runtime(const ara::core::String& apl_name);
    virtual ~sd_runtime();

    bool init() const;
    void start() const;
    void stop() const;

    void register_availability_handler(const sd_availability_handler_t& handler) const;
    void register_subscription_handler(const sd_subscription_handler_t& handler) const;
    void register_subscriber_handler(const sd_subscriber_handler_t& handler) const;
    void register_tcp_state_handler(const sd_tcp_state_handler_t& handler) const;

private:
    class sd_runtime_impl;
    std::unique_ptr<sd_runtime_impl> m_sd_runtime;
};

} // namespace someip
} // namespace com
} // namespace ara

#endif // SOMEIP_SD_IF_H
