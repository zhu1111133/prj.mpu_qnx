/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.
#ifndef PIPC_UTILS_MOCK_TRIVIAL_VARIANT_HPP
#define PIPC_UTILS_MOCK_TRIVIAL_VARIANT_HPP

#include <cstdint>
#include <gmock/gmock.h>

namespace pipc
{
namespace utils
{
namespace mock
{
template<typename... Types>
class Mock_TrivialVariant
{
public:
    MOCK_CONST_METHOD0(index, uint8_t());
};

} // namespace mock
} // namespace utils
} // namespace pipc

#endif // PIPC_UTILS_MOCK_TRIVIAL_VARIANT_HPP
