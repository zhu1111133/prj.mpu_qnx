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

#ifndef COM_SOMEIP_E2E_TESTING_MOCK_IE2EPROTECTOR_HPP
#define COM_SOMEIP_E2E_TESTING_MOCK_IE2EPROTECTOR_HPP

#include "e2e/IE2EProtector.hpp"

#include "gmock/gmock.h"

namespace com
{
namespace e2e
{
namespace testing
{
class Mock_IE2EProtector : public IE2EProtector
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

} // namespace testing
} // namespace e2e
} // namespace com

#endif // COM_SOMEIP_E2E_TESTING_MOCK_IE2EPROTECTOR_HPP
