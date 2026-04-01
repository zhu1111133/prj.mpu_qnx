#ifndef UCMM_VPKGFUNCTIONMANAGER_TYPESDEFINE_STUB_HPP
#define UCMM_VPKGFUNCTIONMANAGER_TYPESDEFINE_STUB_HPP

#include <array>
#include "test_types.hpp"

namespace bosch
{
namespace bsw
{

template <typename T, std::size_t N>
using Array = std::array<T, N>;

using StringView = String;

}  // namespace bsw
}  // namespace bosch

#endif
