/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef SECOCVERIFY_HPP_
#define SECOCVERIFY_HPP_

#include "mockins/ara/com/secoc/impl_type_verificationstatusresult.h"
#include "secoc/SecOC.hpp"

#include <gmock/gmock.h>
#include <gtest/gtest.h>
#include <unordered_map>

namespace bosch
{
namespace vrte
{
namespace sec
{
namespace secoc
{
class SecOCVerify
{
public:
    template<typename... TArgs>
    SecOCVerify(TArgs&&...)
    {
    }
    
    MOCK_METHOD2(SecOCVerifyMessage, bosch::vrte::sec::secoc::SecOcStatusResult(uint8_t*, uint32_t));
    MOCK_METHOD0(SecOCGetAuthenticationLen, uint16_t());
};

} // namespace secoc
} // namespace sec
} // namespace vrte
} // namespace bosch

#endif /*SECOCVERIFY_HPP_*/