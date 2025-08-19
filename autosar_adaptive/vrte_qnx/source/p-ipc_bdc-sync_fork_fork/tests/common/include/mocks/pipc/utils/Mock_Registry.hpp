//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef PIPC_UTILS_MOCK_MOCK_REGISTRY_HPP
#define PIPC_UTILS_MOCK_MOCK_REGISTRY_HPP

#include <gmock/gmock.h>

namespace pipc
{
namespace utils
{
namespace mock
{
template<typename TKey, typename TValue, size_t Capacity>
class Mock_Registry
{
public:
    template<typename... Args>
    Mock_Registry(Args&&...)
    {
    }

    MOCK_METHOD0(begin, TValue*());
    MOCK_CONST_METHOD0(begin, const TValue*());
    MOCK_METHOD0(end, TValue*());
    MOCK_CONST_METHOD0(end, const TValue*());
    MOCK_CONST_METHOD0(capacity, size_t());
    MOCK_CONST_METHOD0(size, size_t());
    MOCK_METHOD2(get, TValue*(const TKey&, bool&));
    MOCK_METHOD1(find, TValue*(const TKey&));
    MOCK_METHOD0(reset, void());
    MOCK_METHOD1(get, TValue*(const TKey&));
};

} // namespace mock
} // namespace utils
} // namespace pipc

#endif // PIPC_UTILS_MOCK_MOCK_REGISTRY_HPP
