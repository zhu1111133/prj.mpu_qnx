//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
/// @file      Mock_IE2EProtector.hpp
/// @brief     Declaration/Definition of Mock_IE2EProtector
/// @author    crg2fe
//=============================================================================

#ifndef IE2EPROTECTOR_HPP
#define IE2EPROTECTOR_HPP

#include "e2e/e2e_types.hpp"

#include "gmock/gmock.h"

namespace com
{
namespace e2e
{
inline namespace mockin
{
/// @brief The ProtectStatus represents the results of the E2E protect
enum class ProtectStatus : uint8_t
{
    kOk,                         ///< E2E protection is configured ok.
    kNullBuffer             = 1, ///< Buffer is null.
    kIncorrectLength        = 2, ///< Buffer length is incorrect.
    kIncorrectMessageType   = 3, ///< Message type is incorrect.
    kIncorrectMessageResult = 4, ///< Message result is incorrect.
    kIncorrectSourceId      = 5, ///< Source ID is incorrect.
    kIncorrectCounter       = 6, ///< Counter is incorrect.
    kError                  = 7, ///< Error(unimplemented) .
    kProtectDisabled             ///< No E2E protect status available (no E2E protection is configured).
};

class IE2EProtector
{
public:
    MOCK_METHOD0(getE2EHeaderLength, std::size_t());
    MOCK_METHOD4(protect,
                 ProtectStatus(uint8_t* buffer,
                               std::size_t length,
                               const uint8_t* additionalHeader,
                               std::size_t additionalHeaderLength));
    MOCK_METHOD5(protect,
                 ProtectStatus(MessageType messageType,
                               MessageResult messageResult,
                               uint32_t& counter,
                               uint8_t* buffer,
                               std::size_t length));
    MOCK_METHOD6(protect,
                 ProtectStatus(MessageType messageType,
                               MessageResult messageResult,
                               uint32_t sourceId,
                               uint32_t counter,
                               uint8_t* buffer,
                               std::size_t length));
    MOCK_METHOD1(setOffset, void(uint32_t offset));
};

} // namespace mockin
} // namespace e2e
} // namespace com

#endif // IE2EPROTECTOR_HPP
