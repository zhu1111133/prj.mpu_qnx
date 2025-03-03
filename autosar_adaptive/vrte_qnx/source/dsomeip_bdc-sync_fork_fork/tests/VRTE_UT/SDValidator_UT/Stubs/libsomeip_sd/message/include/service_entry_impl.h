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
    minor_version_t get_minor_version() const
    {
        return m_minor_version;
    }
    minor_version_t m_minor_version;
};
} // namespace someip
} // namespace com
} // namespace ara
#endif
