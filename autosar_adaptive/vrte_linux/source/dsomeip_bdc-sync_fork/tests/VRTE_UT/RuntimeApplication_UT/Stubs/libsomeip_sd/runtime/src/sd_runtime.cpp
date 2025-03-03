#include "sd_runtime.h"

namespace ara
{
namespace com
{
namespace someip
{

class sd_runtime::sd_runtime_impl
{
public:
    sd_runtime_impl(const ara::core::String& apl_name);

    bool init() const;
    void start() const;
    void stop() const;

    void register_availability_handler(const sd_availability_handler_t& handler) const;
    void register_subscription_handler(const sd_subscription_handler_t& handler) const;
    void register_subscriber_handler(const sd_subscriber_handler_t& handler) const;
    void register_tcp_state_handler(const sd_tcp_state_handler_t& handler) const;
};

sd_runtime::sd_runtime(const ara::core::String& apl_name) : m_sd_runtime(std::make_unique<sd_runtime_impl>(apl_name))
{
}

sd_runtime::~sd_runtime()
{
}

bool sd_runtime::init() const
{
    return m_sd_runtime->init();
}

void sd_runtime::start() const
{
    m_sd_runtime->start();
}

void sd_runtime::stop() const
{
    m_sd_runtime->stop();
}

void sd_runtime::register_availability_handler(const sd_availability_handler_t& handler) const
{
    m_sd_runtime->register_availability_handler(handler);
}

void sd_runtime::register_subscription_handler(const sd_subscription_handler_t& handler) const
{
    m_sd_runtime->register_subscription_handler(handler);
}

void sd_runtime::register_subscriber_handler(const sd_subscriber_handler_t& handler) const
{
    m_sd_runtime->register_subscriber_handler(handler);
}

void sd_runtime::register_tcp_state_handler(const sd_tcp_state_handler_t& handler) const
{
    m_sd_runtime->register_tcp_state_handler(handler);
}

sd_runtime::sd_runtime_impl::sd_runtime_impl(const ara::core::String& /* apl_name*/)
{
}

bool sd_runtime::sd_runtime_impl::init() const
{
    return true;
}

void sd_runtime::sd_runtime_impl::start() const
{
}

void sd_runtime::sd_runtime_impl::stop() const
{
}

void sd_runtime::sd_runtime_impl::register_availability_handler(const sd_availability_handler_t& handler) const
{
}

void sd_runtime::sd_runtime_impl::register_subscription_handler(const sd_subscription_handler_t& handler) const
{
}

void sd_runtime::sd_runtime_impl::register_subscriber_handler(const sd_subscriber_handler_t& handler) const
{
}

void sd_runtime::sd_runtime_impl::register_tcp_state_handler(const sd_tcp_state_handler_t& handler) const
{
}

} // namespace someip
} // namespace com
} // namespace ara
