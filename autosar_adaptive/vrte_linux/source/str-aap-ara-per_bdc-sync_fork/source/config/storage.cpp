#include "storage.h"

using ara::core::InstanceSpecifier;
using ara::core::StringView;

namespace config
{

StringView
Storage::mainDeploymentUri() const noexcept
{
    return deploymentUris().front();
}

bool
operator<(const Storage& lhs, const Storage& rhs) noexcept
{
    return lhs.name() < rhs.name();
}

bool
operator<(const Storage& lhs, StringView rhs) noexcept
{
    return lhs.name() < rhs;
}

bool
operator<(StringView lhs, const Storage& rhs) noexcept
{
    return lhs < rhs.name();
}

bool
operator<(const Storage& lhs, const InstanceSpecifier& rhs) noexcept
{
    return lhs.specifier().ToString() < rhs.ToString();
}

bool
operator<(const InstanceSpecifier& lhs, const Storage& rhs) noexcept
{
    return lhs.ToString() < rhs.specifier().ToString();
}

}  // namespace config
