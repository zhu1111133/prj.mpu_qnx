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
    InstanceIdentifier(const std::string& f_id){ m_Id = static_cast<uint32_t>(std::stoi(f_id));}
public:
    uint32_t m_Id{0};
};
} // namespace com
} // namespace ara

#endif // ARA_COM_TYPES_H