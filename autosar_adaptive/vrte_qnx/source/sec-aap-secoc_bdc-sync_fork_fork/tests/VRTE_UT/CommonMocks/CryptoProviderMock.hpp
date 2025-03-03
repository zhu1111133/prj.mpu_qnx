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
/// @file      CryptoProviderMock.hpp
/// @brief
/// @author    VRTE security team
/// @copyright 2021
///
#ifndef _CRYPTOPROVIDERCMOCK_HPP_
#define _CRYPTOPROVIDERCMOCK_HPP_

#include "ara/crypto/cryp/crypto_provider.h"

#include <gmock/gmock.h> //This is a standard header file required to utilize gtest features.
#include <gtest/gtest.h> //This is a standard header file required to utilize gmock features.

namespace ara
{
namespace crypto
{
namespace cryp
{

/// @cond INTERNAL

class CryptoProviderMock : public CryptoProvider
{
public:
  MOCK_METHOD( ara::core::Result<std::size_t>, GetProviderID, (ara::core::Optional<ReadOnlyMemRegion> in, ReadWriteMemRegion idData) ,(noexcept, override)) ;

  MOCK_METHOD1(LoadSymmetricKeyMock, ara::core::Result<SymmetricKey::Uptrc>(const IOInterface& container));
  MOCK_CONST_METHOD1(ConvertToAlgIdMock, AlgId(ara::core::StringView primitiveName));
  MOCK_METHOD1(CreateMessageAuthCodeCtxMock, ara::core::Result<MessageAuthnCodeCtx::Uptr>(AlgId algId));

  AlgId ConvertToAlgId(ara::core::StringView primitiveName) const noexcept
  {
    return ConvertToAlgIdMock(primitiveName);
  }

  ara::core::Result<ara::core::String> ConvertToAlgName(AlgId algId) const noexcept
  {
    (void)algId;
    return ara::core::Result<ara::core::String>::FromError(CryptoErrc::kUnsupported);
  }
  ara::core::Result<SymmetricKey::Uptrc> GenerateSymmetricKey(AlgId             algId,
                                                              AllowedUsageFlags allowedUsage,
                                                              bool              isSession    = true,
                                                              bool              isExportable = false) noexcept
  {
    (void)algId;
    (void)allowedUsage;
    (void)isSession;
    (void)isExportable;
    return ara::core::Result<SymmetricKey::Uptrc>::FromError(CryptoErrc::kUnsupported);
  }
  ara::core::Result<PrivateKey::Uptrc> GeneratePrivateKey(AlgId             algId,
                                                          AllowedUsageFlags allowedUsage,
                                                          bool              isSession    = false,
                                                          bool              isExportable = false) noexcept
  {
    (void)algId;
    (void)allowedUsage;
    (void)isSession;
    (void)isExportable;
    return ara::core::Result<PrivateKey::Uptrc>::FromError(CryptoErrc::kUnsupported);
  }
  ara::core::Result<SecretSeed::Uptrc>
  GenerateSeed(AlgId algId, SecretSeed::Usage allowedUsage, bool isSession = true, bool isExportable = false) noexcept
  {
    (void)algId;
    (void)allowedUsage;
    (void)isSession;
    (void)isExportable;
    return ara::core::Result<SecretSeed::Uptrc>::FromError(CryptoErrc::kUnsupported);
  }
  ara::core::Result<std::size_t>
  GetSerializedSize(CryptoObjectType       cryptoObjectType,
                    AlgId                  algId,
                    Serializable::FormatId formatId = Serializable::kFormatDefault) const noexcept
  {
    (void)cryptoObjectType;
    (void)algId;
    (void)formatId;
    return ara::core::Result<std::size_t>::FromError(CryptoErrc::kUnsupported);
  }
  ara::core::Result<std::size_t> GetPayloadStorageSize(CryptoObjectType cryptoObjectType, AlgId algId) const noexcept
  {
    (void)cryptoObjectType;
    (void)algId;
    return ara::core::Result<std::size_t>::FromError(CryptoErrc::kUnsupported);
  }

  ara::core::Result<VolatileTrustedContainer::Uptr> AllocVolatileContainer(std::size_t capacity = 0) noexcept
  {
    (void)capacity;
    return ara::core::Result<VolatileTrustedContainer::Uptr>::FromError(CryptoErrc::kUnsupported);
  }
  ara::core::Result<VolatileTrustedContainer::Uptr>
  AllocVolatileContainer(std::pair<AlgId, CryptoObjectType> theObjectDef) noexcept
  {
    (void)theObjectDef;
    return ara::core::Result<VolatileTrustedContainer::Uptr>::FromError(CryptoErrc::kUnsupported);
  }

  ara::core::Result<ara::core::Vector<ara::core::Byte>>
  ExportSecuredObject(const CryptoObject& object, SymmetricKeyWrapperCtx& transportContext) noexcept
  {
    (void)object;
    (void)transportContext;
    return ara::core::Result<ara::core::Vector<ara::core::Byte>>::FromError(CryptoErrc::kUnsupported);
  }
  ara::core::Result<ara::core::Vector<ara::core::Byte>>
  ExportSecuredObject(const IOInterface& container, SymmetricKeyWrapperCtx& transportContext) noexcept
  {
    (void)container;
    (void)transportContext;
    return ara::core::Result<ara::core::Vector<ara::core::Byte>>::FromError(CryptoErrc::kUnsupported);
  }
  ara::core::Result<ara::core::Optional<ara::core::Vector<ara::core::Byte>>>
  ImportSecuredObject(IOInterface&            container,
                      ReadOnlyMemRegion       serialized,
                      SymmetricKeyWrapperCtx& transportContext,
                      bool                    isExportable   = false,
                      CryptoObjectType        expectedObject = CryptoObjectType::kUndefined) noexcept
  {
    (void)container;
    (void)serialized;
    (void)transportContext;
    (void)isExportable;
    (void)expectedObject;
    return ara::core::Result<ara::core::Optional<ara::core::Vector<ara::core::Byte>>>::FromError(CryptoErrc::kUnsupported);
  }
  ara::core::Result<ara::core::Vector<ara::core::Byte>>
  ExportPublicObject(const IOInterface&     container,
                     Serializable::FormatId formatId = Serializable::kFormatDefault) noexcept
  {
    (void)container;
    (void)formatId;
    return ara::core::Result<ara::core::Vector<ara::core::Byte>>::FromError(CryptoErrc::kUnsupported);
  }
  ara::core::Result<void> ImportPublicObject(IOInterface&      container,
                                             ReadOnlyMemRegion serialized,
                                             CryptoObjectType  expectedObject = CryptoObjectType::kUndefined) noexcept
  {
    (void)container;
    (void)serialized;
    (void)expectedObject;
    return ara::core::Result<void>::FromError(CryptoErrc::kUnsupported);
  }

  ara::core::Result<CryptoObject::Uptrc> LoadObject(const IOInterface& container) noexcept
  {
    (void)container;
    return ara::core::Result<CryptoObject::Uptrc>::FromError(CryptoErrc::kUnsupported);
  }

  ara::core::Result<SymmetricKey::Uptrc> LoadSymmetricKey(const IOInterface& container) noexcept
  {
    return std::move(LoadSymmetricKeyMock(container));
  }

  ara::core::Result<PublicKey::Uptrc>  LoadPublicKey(const IOInterface& container) noexcept
  {
    (void)container;
    return ara::core::Result<PublicKey::Uptrc>::FromError(CryptoErrc::kUnsupported);
  }

  ara::core::Result<PrivateKey::Uptrc> LoadPrivateKey(const IOInterface& container) noexcept
  {
    (void)container;
    return ara::core::Result<PrivateKey::Uptrc>::FromError(CryptoErrc::kUnsupported);
  }

  ara::core::Result<SecretSeed::Uptrc> LoadSecretSeed(const IOInterface& container) noexcept
  {
    (void)container;
    return ara::core::Result<SecretSeed::Uptrc>::FromError(CryptoErrc::kUnsupported);
  }

  ara::core::Result<RandomGeneratorCtx::Uptr> CreateRandomGeneratorCtx(AlgId algId      = kAlgIdDefault,
                                                                       bool  initialize = true) noexcept
  {
    (void)algId;
    (void)initialize;
    return ara::core::Result<RandomGeneratorCtx::Uptr>::FromError(CryptoErrc::kUnsupported);
  }

  ara::core::Result<SymmetricBlockCipherCtx::Uptr> CreateSymmetricBlockCipherCtx(AlgId algId) noexcept
  {
    (void)algId;
    return ara::core::Result<SymmetricBlockCipherCtx::Uptr>::FromError(CryptoErrc::kUnsupported);
  }

  ara::core::Result<SymmetricKeyWrapperCtx::Uptr> CreateSymmetricKeyWrapperCtx(AlgId algId) noexcept
  {
    (void)algId;
    return ara::core::Result<SymmetricKeyWrapperCtx::Uptr>::FromError(CryptoErrc::kUnsupported);
  }

  ara::core::Result<StreamCipherCtx::Uptr> CreateStreamCipherCtx(AlgId algId) noexcept
  {
    (void)algId;
    return ara::core::Result<StreamCipherCtx::Uptr>::FromError(CryptoErrc::kUnsupported);
  }

  ara::core::Result<AuthCipherCtx::Uptr> CreateAuthCipherCtx(AlgId algId) noexcept
  {
    (void)algId;
    return ara::core::Result<AuthCipherCtx::Uptr>::FromError(CryptoErrc::kUnsupported);
  }

  ara::core::Result<MessageAuthnCodeCtx::Uptr> CreateMessageAuthCodeCtx(AlgId algId) noexcept
  {
    return std::move(CreateMessageAuthCodeCtxMock(algId));
  }

  ara::core::Result<HashFunctionCtx::Uptr> CreateHashFunctionCtx(AlgId algId) noexcept
  {
    (void)algId;
    return ara::core::Result<HashFunctionCtx::Uptr>::FromError(CryptoErrc::kUnsupported);
  }

  ara::core::Result<KeyDerivationFunctionCtx::Uptr> CreateKeyDerivationFunctionCtx(AlgId algId) noexcept
  {
    (void)algId;
    return ara::core::Result<KeyDerivationFunctionCtx::Uptr>::FromError(CryptoErrc::kUnsupported);
  }

  ara::core::Result<EncryptorPublicCtx::Uptr> CreateEncryptorPublicCtx(AlgId algId) noexcept
  {
    (void)algId;
    return ara::core::Result<EncryptorPublicCtx::Uptr>::FromError(CryptoErrc::kUnsupported);
  }

  ara::core::Result<DecryptorPrivateCtx::Uptr> CreateDecryptorPrivateCtx(AlgId algId) noexcept
  {
    (void)algId;
    return ara::core::Result<DecryptorPrivateCtx::Uptr>::FromError(CryptoErrc::kUnsupported);
  }

  ara::core::Result<KeyEncapsulatorPublicCtx::Uptr> CreateKeyEncapsulatorPublicCtx(AlgId algId) noexcept
  {
    (void)algId;
    return ara::core::Result<KeyEncapsulatorPublicCtx::Uptr>::FromError(CryptoErrc::kUnsupported);
  }

  ara::core::Result<KeyDecapsulatorPrivateCtx::Uptr> CreateKeyDecapsulatorPrivateCtx(AlgId algId) noexcept
  {
    (void)algId;
    return ara::core::Result<KeyDecapsulatorPrivateCtx::Uptr>::FromError(CryptoErrc::kUnsupported);
  }

  ara::core::Result<SigEncodePrivateCtx::Uptr> CreateSigEncodePrivateCtx(AlgId algId) noexcept
  {
    (void)algId;
    return ara::core::Result<SigEncodePrivateCtx::Uptr>::FromError(CryptoErrc::kUnsupported);
  }

  ara::core::Result<MsgRecoveryPublicCtx::Uptr> CreateMsgRecoveryPublicCtx(AlgId algId) noexcept
  {
    (void)algId;
    return ara::core::Result<MsgRecoveryPublicCtx::Uptr>::FromError(CryptoErrc::kUnsupported);
  }

  ara::core::Result<SignerPrivateCtx::Uptr> CreateSignerPrivateCtx(AlgId algId) noexcept
  {
    (void)algId;
    return ara::core::Result<SignerPrivateCtx::Uptr>::FromError(CryptoErrc::kUnsupported);
  }

  ara::core::Result<VerifierPublicCtx::Uptr> CreateVerifierPublicCtx(AlgId algId) noexcept
  {
    (void)algId;
    return ara::core::Result<VerifierPublicCtx::Uptr>::FromError(CryptoErrc::kUnsupported);
  }

  ara::core::Result<KeyAgreementPrivateCtx::Uptr> CreateKeyAgreementPrivateCtx(AlgId algId) noexcept
  {
    (void)algId;
    return ara::core::Result<KeyAgreementPrivateCtx::Uptr>::FromError(CryptoErrc::kUnsupported);
  }

  ara::core::Result<Signature::Uptrc> CreateSignature(AlgId                      signAlgId,
                                                                  ReadOnlyMemRegion          value,
                                                                  const RestrictedUseObject& key,
                                                                  AlgId                      hashAlgId = kAlgIdNone) noexcept
  {
    (void)signAlgId;
    (void)value;
    (void)key;
    (void)hashAlgId;
    return ara::core::Result<Signature::Uptrc>::FromError(CryptoErrc::kUnsupported);
  }

  ara::core::Result<Signature::Uptrc> CreateHashDigest(AlgId hashAlgId, ReadOnlyMemRegion value) noexcept
  {
    (void)hashAlgId;
    (void)value;
    return ara::core::Result<Signature::Uptrc>::FromError(CryptoErrc::kUnsupported);
  }
};

/// @endcond

} // namespace cryp
} // namespace crypto
} // namespace ara
#endif /*_CRYPTOPROVIDERCMOCK_HPP_*/
