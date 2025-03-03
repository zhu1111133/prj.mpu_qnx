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
/// @file      IOInterfaceMock.hpp
/// @brief
/// @author    VRTE security team
/// @copyright 2021
///
#ifndef _IONTERFACEMOCK_HPP_
#define _IONTERFACEMOCK_HPP_

#include "ara/crypto/common/io_interface.h"

#include <gmock/gmock.h> //This is a standard header file required to utilize gtest features.
#include <gtest/gtest.h> //This is a standard header file required to utilize gmock features.

namespace ara
{
namespace crypto
{

/// @cond INTERNAL

class IOInterfaceMock : public IOInterface
{
public:
  CryptoObjectUid   GetObjectId() const noexcept {return {};}
  CryptoObjectType  GetCryptoObjectType() const noexcept {return CryptoObjectType::kUndefined;}
  std::size_t       GetCapacity() const noexcept {return 0;}
  bool              IsVolatile() const noexcept {return false;}
  bool              IsObjectSession() const noexcept {return false;}
  bool              IsObjectExportable() const noexcept {return false;}
  std::size_t       GetPayloadSize() const noexcept {return 0;}
  CryptoObjectType  GetTypeRestriction() const noexcept {return CryptoObjectType::kUndefined;}
  AllowedUsageFlags GetAllowedUsage() const noexcept {return kAllowPrototypedOnly;}
  bool              IsWritable() const noexcept {return false;}
  CryptoAlgId       GetPrimitiveId() const noexcept {return kAlgIdAny;}
  bool              IsValid() const noexcept {return false;}
};

/// @endcond

} // namespace crypto
} // namespace ara
#endif /*_IONTERFACEMOCK_HPP_*/
