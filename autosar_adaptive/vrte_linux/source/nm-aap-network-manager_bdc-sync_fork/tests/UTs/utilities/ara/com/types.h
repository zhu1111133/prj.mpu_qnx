#ifndef ARA_COM_TYPES_H
#define ARA_COM_TYPES_H

#include <ara/core/string_view.h>

namespace ara
{
namespace com
{
class InstanceIdentifier
{
public:
    template<size_t N>
    InstanceIdentifier(const char (&)[N]){}
    InstanceIdentifier(const ara::core::StringView){}
};
} // namespace com
} // namespace ara

#endif // ARA_COM_TYPES_H