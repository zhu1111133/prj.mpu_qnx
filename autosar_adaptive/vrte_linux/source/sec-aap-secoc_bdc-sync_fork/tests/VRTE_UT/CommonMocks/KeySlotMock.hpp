//*********************************************************************************************************************
//
//   _   _____  __________        (C) All rights reserved by ROBERT BOSCH GMBH, STUTTGART
//  | | / / _ \/_  __/ __/
//  | |/ / , _/ / / / _/          The reproduction, distribution and utilization of this document as well as the
//  |___/_/|_| /_/ /___/          communication of its contents to others without explicit authorization is prohibited.
//                                Offenders will be held liable for the payment of damages.
//                                All rights reserved in the event of the grant of a patent, utility model or design.
//
//*********************************************************************************************************************
/// @file     KeySlotMock.hpp
/// @brief
/// @author    VRTE security team
/// @copyright 2021
///
#ifndef _KEYSLOTMOCK_HPP_
#define _KEYSLOTMOCK_HPP_

#include "ara/crypto/keys/keyslot.h"

#include <gmock/gmock.h> //This is a standard header file required to utilize gtest features.
#include <gtest/gtest.h> //This is a standard header file required to utilize gmock features.

namespace ara
{
namespace crypto
{
namespace keys
{

/// @cond INTERNAL

class KeySlotMock : public KeySlot
{
public:
  KeySlotMock() {}
  ~KeySlotMock() {}

  MOCK_CONST_METHOD2(OpenMock, ara::core::Result<IOInterface::Uptr>(bool subscribeForUpdates, bool writeable));

  ara::core::Result<cryp::CryptoProvider::Uptr> MyProvider() const noexcept
  {
    return ara::core::Result<cryp::CryptoProvider::Uptr>::FromError(CryptoErrc::kUnsupported);
  }

  bool IsEmpty() const noexcept
  {
    return false;
  }

  ara::core::Result<void> Clear() noexcept
  {
    return ara::core::Result<void>::FromError(CryptoErrc::kUnsupported);
  }

  ara::core::Result<void> SaveCopy(const IOInterface& container) noexcept
  {
    return ara::core::Result<void>::FromError(CryptoErrc::kUnsupported);
  }

  ara::core::Result<KeySlotPrototypeProps> GetPrototypedProps() const noexcept
  {
    return ara::core::Result<KeySlotPrototypeProps>::FromError(CryptoErrc::kUnsupported);
  }

  ara::core::Result<KeySlotContentProps> GetContentProps() const noexcept
  {
    return ara::core::Result<KeySlotContentProps>::FromError(CryptoErrc::kUnsupported);
  }

  ara::core::Result<IOInterface::Uptr> Open(bool subscribeForUpdates, bool writeable) const noexcept
  {
    return OpenMock(subscribeForUpdates, writeable);
  }
};

/// @endcond

} // namespace keys
} // namespace crypto
} // namespace ara
#endif /*_KEYSLOTMOCK_HPP_*/
