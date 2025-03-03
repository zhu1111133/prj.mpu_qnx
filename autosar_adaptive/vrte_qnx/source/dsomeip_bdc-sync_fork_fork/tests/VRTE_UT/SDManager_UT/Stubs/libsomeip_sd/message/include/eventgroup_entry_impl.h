#ifndef SOMEIP_EVENTGROUP_ENTRY_IMPL_H
#define SOMEIP_EVENTGROUP_ENTRY_IMPL_H

#include "entry_impl.h"

namespace ara
{
namespace com
{
namespace someip
{
class eventgroup_entry_impl : public entry_impl
{
public:
    eventgroup_entry_impl() : m_eventgroup_id(0)
    {
    }
    ~eventgroup_entry_impl() override
    {
    }
    void set_counter(uint8_t counter)
    {
        this->counter = counter;
    }
    void set_eventgroup_id(uint16_t eventgroup_id)
    {
        m_eventgroup_id = eventgroup_id;
    }
    inline counter_t get_counter() const
    {
        return counter;
    }
    uint16_t get_eventgroup_id() const
    {
        return m_eventgroup_id;
    }
    uint8_t get_reserved() const
    {
        uint8_t value{0};
        return value;
    }
    uint8_t get_reserved_second() const
    {
        uint8_t value{0};
        return value;
    }

    eventgroup_id_t m_eventgroup_id;
};
} // namespace someip
} // namespace com
} // namespace ara
#endif
