#ifndef UCM_PROVIDER_UUIDV4_STUB_HPP
#define UCM_PROVIDER_UUIDV4_STUB_HPP

#include "test_types.hpp"

namespace bosch
{
namespace bsw
{
namespace swupdate
{
namespace utl
{
class UUIDv4
{
public:
    Vector<UInt8> getId() const
    {
        return Vector<UInt8>(16U, 0x11U);
    }
};
}  // namespace utl
}  // namespace swupdate
}  // namespace bsw
}  // namespace bosch

#endif
