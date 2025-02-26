#ifndef SOMEIP_EVENTGROUP_ENTRY_IMPL_H
#define SOMEIP_EVENTGROUP_ENTRY_IMPL_H

#include "entry_impl.h"
#include "primitive_types.h"

namespace ara
{
namespace com
{
namespace someip
{
class eventgroup_entry_impl : public entry_impl
{
public:
    eventgroup_entry_impl()
    {
    }
    ~eventgroup_entry_impl() override
    {
    }
    uint16_t get_eventgroup_id()
    {
        return m_eventgroup_id;
    }
    uint16_t m_eventgroup_id;
};
} // namespace someip
} // namespace com
} // namespace ara
#endif
