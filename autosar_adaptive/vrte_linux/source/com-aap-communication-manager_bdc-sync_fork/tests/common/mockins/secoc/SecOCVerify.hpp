/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef SECOCVERIFY_HPP_
#define SECOCVERIFY_HPP_

#include "mockins/secoc/SecOC.hpp"
#include "mockins/secoc/secoc.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>
#include <secoc/SecOC.hpp>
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
    ~SecOCVerify()
    {
    }

    MOCK_METHOD3(SecOCVerifyMessage, ara::com::secoc::VerificationStatusResult(uint16_t, uint8_t*, uint32_t));
    MOCK_METHOD1(SecOCGetAuthenticationLen, uint16_t(uint16_t));
};

} // namespace secoc
} // namespace sec
} // namespace vrte
} // namespace bosch

#endif /*SECOCVERIFY_HPP_*/