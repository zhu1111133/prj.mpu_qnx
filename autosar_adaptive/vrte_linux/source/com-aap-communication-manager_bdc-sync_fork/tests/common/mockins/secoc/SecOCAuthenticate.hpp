/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef SECOCAUTHENTICATE_HPP_
#define SECOCAUTHENTICATE_HPP_

#include "mockins/secoc/SecOC.hpp"
#include "mockins/secoc/secoc.h"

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
class SecOCAuthenticate
{
public:
    template<typename... TArgs>
    SecOCAuthenticate(TArgs&&...)
    {
    }
    ~SecOCAuthenticate()
    {
    }

    MOCK_METHOD1(SecOCGetAuthenticationLen, uint16_t(uint16_t));
    MOCK_METHOD3(SecOCAuthenticateMessage, ara::com::secoc::VerificationStatusResult(uint8_t*, uint32_t, uint16_t));
};

} // namespace secoc
} // namespace sec
} // namespace vrte
} // namespace bosch
#endif // SecOCAuthenticate_H
