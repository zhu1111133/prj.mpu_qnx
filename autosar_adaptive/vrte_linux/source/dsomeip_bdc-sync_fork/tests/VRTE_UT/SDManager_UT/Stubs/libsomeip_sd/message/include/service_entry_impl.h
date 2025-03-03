#ifndef SOMEIP_SERVICE_ENTRY_IMPL_H
#define SOMEIP_SERVICE_ENTRY_IMPL_H

#include "entry_impl.h"
#include "primitive_types.h"

namespace ara
{
namespace com
{
namespace someip
{
class service_entry_impl : public entry_impl
{
public:
    service_entry_impl() : m_minor_ver(0)
    {
    }
    ~service_entry_impl() override
    {
    }
    minor_version_t get_minor_version() const
    {
        return m_minor_ver;
    }
    void set_minor_version(minor_version_t minor_v)
    {
        m_minor_ver = minor_v;
    }
    minor_version_t m_minor_ver;
};
} // namespace someip
} // namespace com
} // namespace ara
#endif
