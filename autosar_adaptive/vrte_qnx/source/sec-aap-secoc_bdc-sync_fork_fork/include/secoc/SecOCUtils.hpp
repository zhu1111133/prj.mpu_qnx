/// @file SecOCUtils.hpp
/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#ifndef INCLUDE_SECOC_SECOCUTILS
#define INCLUDE_SECOC_SECOCUTILS

#include "secoc/SecOC.hpp"

#define SECOC_DEBUG

namespace bosch
{
namespace vrte
{
namespace sec
{
namespace secoc
{
class SecOCUtils final
{
public:
    SecOCUtils() = default;
    SecOCUtils(const SecOCUtils&) = delete;
    SecOCUtils(SecOCUtils&&) = delete;
    SecOCUtils& operator=(const SecOCUtils&) = delete;
    SecOCUtils& operator=(SecOCUtils&&) = delete;

    ~SecOCUtils() = default;

    /* Return effective freshness length that will be part of the message in Bit */
    uint16_t freshnessLengthInMsg(SecOCAuthenticatorCfg& authData);

    /* Returns the length of authenticator (freshness + mac value) which will be added by SecOC at
     * the end of authentic message in Byte*/
    uint16_t authenticationLengthInMsg(SecOCAuthenticatorCfg& authData);
};
} // namespace secoc
} // namespace sec
} // namespace vrte
} // namespace bosch

#endif /* INCLUDE_SECOC_SECOCUTILS */
