/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef SECOCAUTHENTICATE_HPP_
#define SECOCAUTHENTICATE_HPP_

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
class SecOCAuthenticate
{
public:
    template<typename... TArgs>
    SecOCAuthenticate(TArgs&&...)
    {
    }
    
    MOCK_METHOD0(SecOCGetAuthenticationLen, uint16_t());
    MOCK_METHOD2(SecOCAuthenticateMessage, bosch::vrte::sec::secoc::SecOcStatusResult(uint8_t*, uint32_t));
};

} // namespace secoc
} // namespace sec
} // namespace vrte
} // namespace bosch
#endif // SecOCAuthenticate_H
