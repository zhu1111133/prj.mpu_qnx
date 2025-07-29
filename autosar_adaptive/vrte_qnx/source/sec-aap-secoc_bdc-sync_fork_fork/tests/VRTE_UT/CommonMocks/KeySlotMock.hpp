//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// © 2021 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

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

  MOCK_METHOD(ara::core::Result<cryp::CryptoProvider::Uptr>,
              MyProvider,
              (),
              (const, noexcept, override));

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
    (void)container;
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
