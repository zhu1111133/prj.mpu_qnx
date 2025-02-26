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
/// @file
/// @brief     Unit test  for SecOCMAC class
/// @author    VRTE security team
/// @copyright 2021
///

#include "CryptoProviderMock.hpp"
#include "IOInterfaceMock.hpp"
#include "KeySlotMock.hpp"
#include "KeyStorageProviderMock.hpp"
#include "MessageAuthnCodeCtxMock.hpp"
#include "SecOCUtilsMock.hpp"
#include "SignatureMock.hpp"
#include "SymmetricKeyMock.hpp"
#include "secoc/SecOCMAC.hpp"
#include "entryPointStub.hpp"
#include <gmock/gmock.h> //This is a standard header file required to utilize gtest features.
#include <gtest/gtest.h> //This is a standard header file required to utilize gmock features.
#include <memory>

using namespace bosch::vrte::sec::secoc;
using ::testing::Return;
/*using ::testing::SetArgReferee;
using ::testing::NiceMock;*/

/* * Fixture class of SecOCMac
 *
 */
class SecOCMacFixture : public ::testing::Test
{
public:
protected:
  std::shared_ptr<ISecOCUtils>             m_utils_mock;
  LoadKeyStorageProviderMock               mockKSP;
  std::unique_ptr<KeyStorageProviderMock>  mKeyStorageProvider;
  std::unique_ptr<KeySlotMock>             mKeySlot;
  std::unique_ptr<CryptoProviderMock>      mCryptoProvider;
  std::unique_ptr<SymmetricKeyMock>        mSymKey;
  std::unique_ptr<MessageAuthnCodeCtxMock> mMacCtx;
  std::unique_ptr<SignatureMock>           mSignature;

  SecOCMacFixture()
  {
    // Initialize all basic and common inputs for test class. Or DoNothing.
    // This constructor is optional.
  }

  void SetUp()
  {
    // It is called before each test method begins.
    m_utils_mock        = std::make_shared<SecocUtilsMock>();
    mKeyStorageProvider = std::make_unique<KeyStorageProviderMock>();
    mKeySlot            = std::make_unique<KeySlotMock>();
    mCryptoProvider     = std::make_unique<CryptoProviderMock>();
    mSymKey             = std::make_unique<SymmetricKeyMock>();
    mMacCtx             = std::make_unique<MessageAuthnCodeCtxMock>();
    mSignature          = std::make_unique<SignatureMock>();
  }

  void TearDown()
  {
    // It is called after each test method completes.
  }

  virtual ~SecOCMacFixture() {}
};

namespace testing
{
namespace SecOCMac_UT
{

TEST_F(SecOCMacFixture, SecOCMac_Constructor_Success)
{

  SecOCCryptoCfg csmMac{"CMAC/AES-128", "wolfssl", "aes128/symKey"};

  // for unique_ptr expectations have to be set before moving the pointer

  ara::crypto::IOInterface::Uptr ioInterface = std::make_unique<IOInterfaceMock>();
  EXPECT_CALL(*mKeySlot, OpenMock(testing::_, testing::_))
      .Times(1)
      .WillOnce(Return(testing::ByMove(std::move(ioInterface))));

  EXPECT_CALL(*mKeyStorageProvider, LoadKeySlotMock(testing::_))
      .Times(1)
      .WillOnce(Return(testing::ByMove(static_cast<KeySlot::Uptr>(std::move(mKeySlot)))));

  EXPECT_CALL(mockKSP, LoadKeyStorageProvider())
      .Times(1)
      .WillOnce(Return(testing::ByMove(std::move(mKeyStorageProvider))));

  ara::crypto::cryp::CryptoProvider::AlgId algId = 34;

  EXPECT_CALL(*mCryptoProvider, LoadSymmetricKeyMock(testing::_))
      .Times(1)
      .WillOnce(Return(testing::ByMove(static_cast<SymmetricKey::Uptrc>(std::move(mSymKey)))));
  EXPECT_CALL(*mCryptoProvider, ConvertToAlgIdMock(testing::_)).Times(1).WillOnce(Return(algId));

  EXPECT_CALL(*mCryptoProvider, CreateMessageAuthCodeCtxMock(testing::_))
      .WillOnce(Return(testing::ByMove(static_cast<MessageAuthnCodeCtx::Uptr>(std::move(mMacCtx)))));

  LoadCryptoProviderMock mockCP;
  EXPECT_CALL(mockCP, LoadCryptoProvider(testing::_))
      .Times(1)
      .WillOnce(Return(testing::ByMove(std::move(mCryptoProvider))));

  SecOCMac secocMac{csmMac, m_utils_mock};
  ASSERT_TRUE(secocMac);
}

TEST_F(SecOCMacFixture, SecOCMacConstructor_Failed_KSP_NULL)
{

  SecOCCryptoCfg csmMac{"CMAC/AES-128", "", "aes128/symKey"};

  EXPECT_CALL(mockKSP, LoadKeyStorageProvider()).Times(1).WillOnce(Return(testing::ByMove(std::move(nullptr))));

  SecOCMac secocMac{csmMac, m_utils_mock};
  ASSERT_FALSE(secocMac);
}

TEST_F(SecOCMacFixture, SecOCMacConstructor_Failed_providerInstSpecifier)
{

  SecOCCryptoCfg csmMac{"CMAC/AES-128", "", "aes128/symKey"}; // "" is an invalid instance specifier

  EXPECT_CALL(mockKSP, LoadKeyStorageProvider())
      .Times(1)
      .WillOnce(Return(testing::ByMove(std::move(mKeyStorageProvider))));

  SecOCMac secocMac{csmMac, m_utils_mock};
  ASSERT_FALSE(secocMac);
}

TEST_F(SecOCMacFixture, SecOCMac_Constructor_Failed_LoadCryptoProvider)
{

  SecOCCryptoCfg csmMac{"CMAC/AES-128", "wolfssl", "aes128/symKey"};

  EXPECT_CALL(mockKSP, LoadKeyStorageProvider())
      .Times(1)
      .WillOnce(Return(testing::ByMove(std::move(mKeyStorageProvider))));

  LoadCryptoProviderMock mockCP;
  mCryptoProvider.reset();

  EXPECT_CALL(mockCP, LoadCryptoProvider(testing::_))
      .Times(1)
      .WillOnce(Return(testing::ByMove(std::move(mCryptoProvider))));

  SecOCMac secocMac{csmMac, m_utils_mock};
  ASSERT_FALSE(secocMac);
}

TEST_F(SecOCMacFixture, SecOCMac_Constructor_Failed_SlotInstSpecifier)
{

  SecOCCryptoCfg csmMac{"CMAC/AES-128", "wolfssl", ""};

  EXPECT_CALL(mockKSP, LoadKeyStorageProvider())
      .Times(1)
      .WillOnce(Return(testing::ByMove(std::move(mKeyStorageProvider))));

  LoadCryptoProviderMock mockCP;
  EXPECT_CALL(mockCP, LoadCryptoProvider(testing::_))
      .Times(1)
      .WillOnce(Return(testing::ByMove(std::move(mCryptoProvider))));

  SecOCMac secocMac{csmMac, m_utils_mock};
  ASSERT_FALSE(secocMac);
}

TEST_F(SecOCMacFixture, SecOCMac_Constructor_Failed_LoadKeySlot)
{

  SecOCCryptoCfg csmMac{"CMAC/AES-128", "wolfssl", "aes128/symKey"};

  // for unique_ptr expectations have to be set before moving the pointer

  ara::crypto::IOInterface::Uptr ioInterface = std::make_unique<IOInterfaceMock>();

  EXPECT_CALL(*mKeyStorageProvider, LoadKeySlotMock(testing::_))
      .Times(1)
      .WillOnce(Return(testing::ByMove(ara::core::Result<KeySlot::Uptr>::FromError(CryptoErrc::kUnsupported))));

  EXPECT_CALL(mockKSP, LoadKeyStorageProvider())
      .Times(1)
      .WillOnce(Return(testing::ByMove(std::move(mKeyStorageProvider))));

  LoadCryptoProviderMock mockCP;
  EXPECT_CALL(mockCP, LoadCryptoProvider(testing::_))
      .Times(1)
      .WillOnce(Return(testing::ByMove(std::move(mCryptoProvider))));

  SecOCMac secocMac{csmMac, m_utils_mock};
  ASSERT_FALSE(secocMac);
}

TEST_F(SecOCMacFixture, SecOCMac_Constructor_Failed_Open)
{

  SecOCCryptoCfg csmMac{"CMAC/AES-128", "wolfssl", "aes128/symKey"};

  // for unique_ptr expectations have to be set before moving the pointer

  ara::crypto::IOInterface::Uptr ioInterface = std::make_unique<IOInterfaceMock>();
  EXPECT_CALL(*mKeySlot, OpenMock(testing::_, testing::_))
      .Times(1)
      .WillOnce(Return(testing::ByMove(ara::core::Result<IOInterface::Uptr>::FromError(CryptoErrc::kUnsupported))));

  EXPECT_CALL(*mKeyStorageProvider, LoadKeySlotMock(testing::_))
      .Times(1)
      .WillOnce(Return(testing::ByMove(static_cast<KeySlot::Uptr>(std::move(mKeySlot)))));

  EXPECT_CALL(mockKSP, LoadKeyStorageProvider())
      .Times(1)
      .WillOnce(Return(testing::ByMove(std::move(mKeyStorageProvider))));

  LoadCryptoProviderMock mockCP;
  EXPECT_CALL(mockCP, LoadCryptoProvider(testing::_))
      .Times(1)
      .WillOnce(Return(testing::ByMove(std::move(mCryptoProvider))));

  SecOCMac secocMac{csmMac, m_utils_mock};
  ASSERT_FALSE(secocMac);
}

TEST_F(SecOCMacFixture, DISABLED_SecOCMac_Constructor_Failed_LoadSymmetric)
{
  SecOCCryptoCfg csmMac{"CMAC/AES-128", "wolfssl", "aes128/symKey"};

  // for unique_ptr expectations have to be set before moving the pointer

  ara::crypto::IOInterface::Uptr ioInterface = std::make_unique<IOInterfaceMock>();

  EXPECT_CALL(*mKeySlot, OpenMock(testing::_, testing::_))
      .Times(1)
      .WillOnce(Return(testing::ByMove(std::move(ioInterface))));

  EXPECT_CALL(*mKeyStorageProvider, LoadKeySlotMock(testing::_))
      .Times(1)
      .WillOnce(Return(testing::ByMove(static_cast<KeySlot::Uptr>(std::move(mKeySlot)))));

  EXPECT_CALL(mockKSP, LoadKeyStorageProvider())
      .Times(1)
      .WillOnce(Return(testing::ByMove(std::move(mKeyStorageProvider))));

  LoadCryptoProviderMock mockCP;
  EXPECT_CALL(mockCP, LoadCryptoProvider(testing::_))
      .Times(1)
      .WillOnce(Return(testing::ByMove(std::move(mCryptoProvider))));
  // leaving it commented for someone to make it compileable! note: the test is disabled for now!
  /* EXPECT_CALL(*mCryptoProvider, LoadSymmetricKeyMock(testing::_))
       .Times(1)
       .WillOnce(Return(testing::ByMove(ara::core::Result<SymmetricKey::Uptr>::FromError(CryptoErrc::kUnsupported))));
   */
  SecOCMac secocMac{csmMac, m_utils_mock};
  ASSERT_FALSE(secocMac);
}

TEST_F(SecOCMacFixture, SecOCMac_Constructor_Failed_CreationOfMacCtx)
{
  SecOCCryptoCfg csmMac{"CMAC/AES-128", "wolfssl", "aes128/symKey"};

  // for unique_ptr expectations have to be set before moving the pointer

  ara::crypto::IOInterface::Uptr ioInterface = std::make_unique<IOInterfaceMock>();
  EXPECT_CALL(*mKeySlot, OpenMock(testing::_, testing::_))
      .Times(1)
      .WillOnce(Return(testing::ByMove(std::move(ioInterface))));

  EXPECT_CALL(*mKeyStorageProvider, LoadKeySlotMock(testing::_))
      .Times(1)
      .WillOnce(Return(testing::ByMove(static_cast<KeySlot::Uptr>(std::move(mKeySlot)))));

  EXPECT_CALL(mockKSP, LoadKeyStorageProvider())
      .Times(1)
      .WillOnce(Return(testing::ByMove(std::move(mKeyStorageProvider))));

  ara::crypto::cryp::CryptoProvider::AlgId algId = 34;

  EXPECT_CALL(*mCryptoProvider, LoadSymmetricKeyMock(testing::_))
      .Times(1)
      .WillOnce(Return(testing::ByMove(static_cast<SymmetricKey::Uptrc>(std::move(mSymKey)))));
  EXPECT_CALL(*mCryptoProvider, ConvertToAlgIdMock(testing::_)).Times(1).WillOnce(Return(algId));

  EXPECT_CALL(*mCryptoProvider, CreateMessageAuthCodeCtxMock(testing::_))
      .WillOnce(
          Return(testing::ByMove(ara::core::Result<MessageAuthnCodeCtx::Uptr>::FromError(CryptoErrc::kUnsupported))));

  LoadCryptoProviderMock mockCP;
  EXPECT_CALL(mockCP, LoadCryptoProvider(testing::_))
      .Times(1)
      .WillOnce(Return(testing::ByMove(std::move(mCryptoProvider))));

  SecOCMac secocMac{csmMac, m_utils_mock};
  ASSERT_FALSE(secocMac);
}

TEST_F(SecOCMacFixture, SecOCMac_GenerateCMAC_Success)
{

  SecOCCryptoCfg csmMac{"CMAC/AES-128", "wolfssl", "aes128/symKey"};

  ara::crypto::IOInterface::Uptr ioInterface = std::make_unique<IOInterfaceMock>();

  EXPECT_CALL(*mKeySlot, OpenMock(testing::_, testing::_))
      .Times(1)
      .WillOnce(Return(testing::ByMove(std::move(ioInterface))));

  EXPECT_CALL(*mKeyStorageProvider, LoadKeySlotMock(testing::_))
      .Times(1)
      .WillOnce(Return(testing::ByMove(static_cast<KeySlot::Uptr>(std::move(mKeySlot)))));

  EXPECT_CALL(mockKSP, LoadKeyStorageProvider())
      .Times(1)
      .WillOnce(Return(testing::ByMove(std::move(mKeyStorageProvider))));

  ara::crypto::cryp::CryptoProvider::AlgId algId{};
  EXPECT_CALL(*mCryptoProvider, LoadSymmetricKeyMock(testing::_))
      .Times(1)
      .WillOnce(Return(testing::ByMove(static_cast<SymmetricKey::Uptrc>(std::move(mSymKey)))));
  EXPECT_CALL(*mCryptoProvider, ConvertToAlgIdMock(testing::_)).Times(1).WillOnce(Return(algId));

  ara::core::Result<void> result;
  EXPECT_CALL(*mMacCtx, SetKeyMock(testing::_, testing::_)).Times(1).WillOnce(Return(result));
  EXPECT_CALL(*mMacCtx, StartMock(testing::_)).Times(1).WillOnce(Return(result));
  EXPECT_CALL(*mMacCtx, UpdateMock(testing::_)).Times(1).WillOnce(Return(result));

  ara::core::Vector<ara::core::Byte> byte;
  byte.resize(10);

  EXPECT_CALL(*mMacCtx, FinishMock(testing::_))
      .Times(1)
      .WillOnce(Return(testing::ByMove(static_cast<Signature::Uptrc>(std::move(mSignature)))));
  EXPECT_CALL(*mMacCtx, GetDigestMock(testing::_)).Times(1).WillOnce(Return(byte));

  EXPECT_CALL(*mCryptoProvider, CreateMessageAuthCodeCtxMock(testing::_))
      .Times(1)
      .WillOnce(Return(testing::ByMove(static_cast<MessageAuthnCodeCtx::Uptr>(std::move(mMacCtx)))));

  LoadCryptoProviderMock mockCP;
  EXPECT_CALL(mockCP, LoadCryptoProvider(testing::_))
      .Times(1)
      .WillOnce(Return(testing::ByMove(std::move(mCryptoProvider))));

  const uint32_t                            dataToAuthenticatorLength = 2;
  std::vector<uint8_t>                      dataToAuthenticator(static_cast<std::size_t>(dataToAuthenticatorLength));
  const uint16_t                            authenticatorBufferLength = 4;
  std::vector<uint8_t>                      authenticatorBuffer(static_cast<std::size_t>(authenticatorBufferLength));
  ara::com::secoc::VerificationStatusResult retCode =
      ara::com::secoc::VerificationStatusResult::kSecOcVerificationFailure;

  SecOCMac secocMac{csmMac, m_utils_mock};
  retCode = secocMac.SecOCGenerateMAC(dataToAuthenticator, authenticatorBuffer);

  EXPECT_EQ(retCode, ara::com::secoc::VerificationStatusResult::kSecOcVerificationSuccess);
}
TEST_F(SecOCMacFixture, SecOCMac_Verify_CMAC_Success)
{

  SecOCCryptoCfg csmMac{"CMAC/AES-128", "wolfssl", "aes128/symKey"};

  ara::crypto::IOInterface::Uptr ioInterface = std::make_unique<IOInterfaceMock>();
  EXPECT_CALL(*mKeySlot, OpenMock(testing::_, testing::_))
      .Times(1)
      .WillOnce(Return(testing::ByMove(std::move(ioInterface))));

  EXPECT_CALL(*mKeyStorageProvider, LoadKeySlotMock(testing::_))
      .Times(1)
      .WillOnce(Return(testing::ByMove(static_cast<KeySlot::Uptr>(std::move(mKeySlot)))));

  EXPECT_CALL(mockKSP, LoadKeyStorageProvider())
      .Times(1)
      .WillOnce(Return(testing::ByMove(std::move(mKeyStorageProvider))));

  ara::crypto::cryp::CryptoProvider::AlgId algId{};

  EXPECT_CALL(*mCryptoProvider, LoadSymmetricKeyMock(testing::_))
      .Times(1)
      .WillOnce(Return(testing::ByMove(static_cast<SymmetricKey::Uptrc>(std::move(mSymKey)))));
  EXPECT_CALL(*mCryptoProvider, ConvertToAlgIdMock(testing::_)).Times(1).WillOnce(Return(algId));

  ara::core::Result<void> result;
  EXPECT_CALL(*mMacCtx, SetKeyMock(testing::_, testing::_)).Times(1).WillOnce(Return(result));
  EXPECT_CALL(*mMacCtx, StartMock(testing::_)).Times(1).WillOnce(Return(result));
  EXPECT_CALL(*mMacCtx, UpdateMock(testing::_)).Times(1).WillOnce(Return(result));

  ara::core::Vector<ara::core::Byte> digest{ara::core::Byte{0x01}, ara::core::Byte{0x02}, ara::core::Byte{0x03}};

  EXPECT_CALL(*mMacCtx, FinishMock(testing::_))
      .Times(1)
      .WillOnce(Return(testing::ByMove(static_cast<Signature::Uptrc>(std::move(mSignature)))));
  EXPECT_CALL(*mMacCtx, GetDigestMock(testing::_)).Times(1).WillOnce(Return(digest));

  EXPECT_CALL(*mCryptoProvider, CreateMessageAuthCodeCtxMock(testing::_))
      .Times(1)
      .WillOnce(Return(testing::ByMove(static_cast<MessageAuthnCodeCtx::Uptr>(std::move(mMacCtx)))));

  LoadCryptoProviderMock mockCP;
  EXPECT_CALL(mockCP, LoadCryptoProvider(testing::_))
      .Times(1)
      .WillOnce(Return(testing::ByMove(std::move(mCryptoProvider))));

  std::vector<uint8_t> authExpected{0x01u, 0x02u, 0x03u};
  std::vector<uint8_t> dataToAuthenticator{0x00};
  SecOCMac             secocMac{csmMac, m_utils_mock};

  auto retCode = secocMac.SecOCVerifyMAC(authExpected, dataToAuthenticator);
  EXPECT_EQ(retCode, ara::com::secoc::VerificationStatusResult::kSecOcVerificationSuccess);
}

TEST_F(SecOCMacFixture, SecOCVerify_CMAC_failed)
{

  SecOCCryptoCfg csmMac{"CMAC/AES-128", "wolfssl", "aes128/symKey"};

  ara::crypto::IOInterface::Uptr ioInterface = std::make_unique<IOInterfaceMock>();
  EXPECT_CALL(*mKeySlot, OpenMock(testing::_, testing::_))
      .Times(1)
      .WillOnce(Return(testing::ByMove(std::move(ioInterface))));

  EXPECT_CALL(*mKeyStorageProvider, LoadKeySlotMock(testing::_))
      .Times(1)
      .WillOnce(Return(testing::ByMove(static_cast<KeySlot::Uptr>(std::move(mKeySlot)))));

  EXPECT_CALL(mockKSP, LoadKeyStorageProvider())
      .Times(1)
      .WillOnce(Return(testing::ByMove(std::move(mKeyStorageProvider))));

  ara::crypto::cryp::CryptoProvider::AlgId algId{};
  EXPECT_CALL(*mCryptoProvider, LoadSymmetricKeyMock(testing::_))
      .Times(1)
      .WillOnce(Return(testing::ByMove(static_cast<SymmetricKey::Uptrc>(std::move(mSymKey)))));
  EXPECT_CALL(*mCryptoProvider, ConvertToAlgIdMock(testing::_)).Times(1).WillOnce(Return(algId));

  ara::core::Result<void> result;
  EXPECT_CALL(*mMacCtx, SetKeyMock(testing::_, testing::_)).Times(1).WillOnce(Return(result));
  EXPECT_CALL(*mMacCtx, StartMock(testing::_)).Times(1).WillOnce(Return(result));
  EXPECT_CALL(*mMacCtx, UpdateMock(testing::_)).Times(1).WillOnce(Return(result));

  ara::core::Vector<ara::core::Byte> byte;

  EXPECT_CALL(*mMacCtx, FinishMock(testing::_))
      .Times(1)
      .WillOnce(Return(testing::ByMove(static_cast<Signature::Uptrc>(std::move(mSignature)))));
  EXPECT_CALL(*mMacCtx, GetDigestMock(testing::_)).Times(1).WillOnce(Return(byte));

  EXPECT_CALL(*mCryptoProvider, CreateMessageAuthCodeCtxMock(testing::_))
      .Times(1)
      .WillOnce(Return(testing::ByMove(static_cast<MessageAuthnCodeCtx::Uptr>(std::move(mMacCtx)))));

  LoadCryptoProviderMock mockCP;
  EXPECT_CALL(mockCP, LoadCryptoProvider(testing::_))
      .Times(1)
      .WillOnce(Return(testing::ByMove(std::move(mCryptoProvider))));

  const uint16_t                          authExpectedLength = 24;
  std::array<uint8_t, authExpectedLength> authExpected;

  const uint32_t                                 dataToAuthenticatorLength = 10;
  std::array<uint8_t, dataToAuthenticatorLength> dataToAuthenticator;

  SecOCMac                                  secocMac{csmMac, m_utils_mock};
  ara::com::secoc::VerificationStatusResult retCode =
      ara::com::secoc::VerificationStatusResult::kSecOcVerificationSuccess;
  retCode = secocMac.SecOCVerifyMAC(authExpected, dataToAuthenticator);
  EXPECT_EQ(retCode, ara::com::secoc::VerificationStatusResult::kSecOcVerificationFailure);
}

TEST_F(SecOCMacFixture, GenerateMAC_failed)
{

  SecOCCryptoCfg csmMac{"CMAC/AES-128", "wolfssl", "aes128/symKey"};

  ara::crypto::IOInterface::Uptr ioInterface = std::make_unique<IOInterfaceMock>();
  EXPECT_CALL(*mKeySlot, OpenMock(testing::_, testing::_))
      .Times(1)
      .WillOnce(Return(testing::ByMove(std::move(ioInterface))));

  EXPECT_CALL(*mKeyStorageProvider, LoadKeySlotMock(testing::_))
      .Times(1)
      .WillOnce(Return(testing::ByMove(static_cast<KeySlot::Uptr>(std::move(mKeySlot)))));

  EXPECT_CALL(mockKSP, LoadKeyStorageProvider())
      .Times(1)
      .WillOnce(Return(testing::ByMove(std::move(mKeyStorageProvider))));

  ara::crypto::cryp::CryptoProvider::AlgId algId{};
  EXPECT_CALL(*mCryptoProvider, LoadSymmetricKeyMock(testing::_))
      .Times(1)
      .WillOnce(Return(testing::ByMove(static_cast<SymmetricKey::Uptrc>(std::move(mSymKey)))));
  EXPECT_CALL(*mCryptoProvider, ConvertToAlgIdMock(testing::_)).Times(1).WillOnce(Return(algId));

  ara::core::Result<void> result;
  EXPECT_CALL(*mMacCtx, SetKeyMock(testing::_, testing::_)).Times(1).WillOnce(Return(result));
  EXPECT_CALL(*mMacCtx, StartMock(testing::_)).Times(1).WillOnce(Return(result));
  EXPECT_CALL(*mMacCtx, UpdateMock(testing::_)).Times(1).WillOnce(Return(result));

  ara::core::Vector<ara::core::Byte> byte;

  EXPECT_CALL(*mMacCtx, FinishMock(testing::_))
      .Times(1)
      .WillOnce(Return(testing::ByMove(static_cast<Signature::Uptrc>(std::move(mSignature)))));
  EXPECT_CALL(*mMacCtx, GetDigestMock(testing::_)).Times(1).WillOnce(Return(byte));

  EXPECT_CALL(*mCryptoProvider, CreateMessageAuthCodeCtxMock(testing::_))
      .Times(1)
      .WillOnce(Return(testing::ByMove(static_cast<MessageAuthnCodeCtx::Uptr>(std::move(mMacCtx)))));

  LoadCryptoProviderMock mockCP;
  EXPECT_CALL(mockCP, LoadCryptoProvider(testing::_))
      .Times(1)
      .WillOnce(Return(testing::ByMove(std::move(mCryptoProvider))));

  const uint32_t                                 dataToAuthenticatorLength = 10;
  std::array<uint8_t, dataToAuthenticatorLength> dataToAuthenticator;

  const uint16_t                                 authenticatorBufferLength = 10;
  std::array<uint8_t, authenticatorBufferLength> authenticatorBuffer;

  SecOCMac                                  secocMac{csmMac, m_utils_mock};
  ara::com::secoc::VerificationStatusResult retCode =
      ara::com::secoc::VerificationStatusResult::kSecOcVerificationSuccess;
  retCode = secocMac.SecOCGenerateMAC(dataToAuthenticator, authenticatorBuffer);

  EXPECT_EQ(retCode, ara::com::secoc::VerificationStatusResult::kSecOcVerificationFailure);
}

TEST_F(SecOCMacFixture, GenerateMAC_failed_byteSize)
{

  SecOCCryptoCfg csmMac{"CMAC/AES-128", "wolfssl", "aes128/symKey"};

  ara::crypto::IOInterface::Uptr ioInterface = std::make_unique<IOInterfaceMock>();
  EXPECT_CALL(*mKeySlot, OpenMock(testing::_, testing::_))
      .Times(1)
      .WillOnce(Return(testing::ByMove(std::move(ioInterface))));

  EXPECT_CALL(*mKeyStorageProvider, LoadKeySlotMock(testing::_))
      .Times(1)
      .WillOnce(Return(testing::ByMove(static_cast<KeySlot::Uptr>(std::move(mKeySlot)))));

  EXPECT_CALL(mockKSP, LoadKeyStorageProvider())
      .Times(1)
      .WillOnce(Return(testing::ByMove(std::move(mKeyStorageProvider))));

  ara::crypto::cryp::CryptoProvider::AlgId algId{};
  EXPECT_CALL(*mCryptoProvider, LoadSymmetricKeyMock(testing::_))
      .Times(1)
      .WillOnce(Return(testing::ByMove(static_cast<SymmetricKey::Uptrc>(std::move(mSymKey)))));
  EXPECT_CALL(*mCryptoProvider, ConvertToAlgIdMock(testing::_)).Times(1).WillOnce(Return(algId));

  ara::core::Result<void> result;
  EXPECT_CALL(*mMacCtx, SetKeyMock(testing::_, testing::_)).Times(1).WillOnce(Return(result));
  EXPECT_CALL(*mMacCtx, StartMock(testing::_)).Times(1).WillOnce(Return(result));
  EXPECT_CALL(*mMacCtx, UpdateMock(testing::_)).Times(1).WillOnce(Return(result));

  ara::core::Vector<ara::core::Byte> byte;

  EXPECT_CALL(*mMacCtx, FinishMock(testing::_))
      .Times(1)
      .WillOnce(Return(testing::ByMove(static_cast<Signature::Uptrc>(std::move(mSignature)))));
  EXPECT_CALL(*mMacCtx, GetDigestMock(testing::_)).Times(1).WillOnce(Return(byte));

  EXPECT_CALL(*mCryptoProvider, CreateMessageAuthCodeCtxMock(testing::_))
      .Times(1)
      .WillOnce(Return(testing::ByMove(static_cast<MessageAuthnCodeCtx::Uptr>(std::move(mMacCtx)))));

  LoadCryptoProviderMock mockCP;
  EXPECT_CALL(mockCP, LoadCryptoProvider(testing::_))
      .Times(1)
      .WillOnce(Return(testing::ByMove(std::move(mCryptoProvider))));

  const uint32_t                                 dataToAuthenticatorLength = 10;
  std::array<uint8_t, dataToAuthenticatorLength> dataToAuthenticator;

  const uint16_t                                 authenticatorBufferLength = 10;
  std::array<uint8_t, authenticatorBufferLength> authenticatorBuffer;

  SecOCMac                                  secocMac{csmMac, m_utils_mock};
  ara::com::secoc::VerificationStatusResult retCode =
      ara::com::secoc::VerificationStatusResult::kSecOcVerificationSuccess;
  retCode = secocMac.SecOCGenerateMAC(dataToAuthenticator, authenticatorBuffer);

  EXPECT_EQ(retCode, ara::com::secoc::VerificationStatusResult::kSecOcVerificationFailure);
}

TEST_F(SecOCMacFixture, SecOCMAC_Constructor_MACCtxFailed)
{

  SecOCCryptoCfg csmMac{"CMAC/AES-128", "wolfssl", "aes128/symKey"};

  ara::crypto::IOInterface::Uptr ioInterface = std::make_unique<IOInterfaceMock>();
  EXPECT_CALL(*mKeySlot, OpenMock(testing::_, testing::_))
      .Times(1)
      .WillOnce(Return(testing::ByMove(std::move(ioInterface))));

  EXPECT_CALL(*mKeyStorageProvider, LoadKeySlotMock(testing::_))
      .Times(1)
      .WillOnce(Return(testing::ByMove(static_cast<KeySlot::Uptr>(std::move(mKeySlot)))));

  EXPECT_CALL(mockKSP, LoadKeyStorageProvider())
      .Times(1)
      .WillOnce(Return(testing::ByMove(std::move(mKeyStorageProvider))));

  ara::crypto::cryp::CryptoProvider::AlgId algId = 34;
  ;
  EXPECT_CALL(*mCryptoProvider, LoadSymmetricKeyMock(testing::_))
      .Times(1)
      .WillOnce(Return(testing::ByMove(static_cast<SymmetricKey::Uptrc>(std::move(mSymKey)))));
  EXPECT_CALL(*mCryptoProvider, ConvertToAlgIdMock(testing::_)).Times(1).WillOnce(Return(algId));

  mMacCtx.reset();
  EXPECT_CALL(*mCryptoProvider, CreateMessageAuthCodeCtxMock(testing::_))
      .WillOnce(Return(testing::ByMove(static_cast<MessageAuthnCodeCtx::Uptr>(std::move(mMacCtx)))));

  LoadCryptoProviderMock mockCP;
  EXPECT_CALL(mockCP, LoadCryptoProvider(testing::_))
      .Times(1)
      .WillOnce(Return(testing::ByMove(std::move(mCryptoProvider))));

  SecOCMac secocMac{csmMac, m_utils_mock};
  ASSERT_FALSE(secocMac);
}

TEST_F(SecOCMacFixture, SecOCMac_boolOperator)
{

  SecOCCryptoCfg csmMac{"CMAC/AES-128", "wolfssl", "aes128/symKey"};

  ara::crypto::IOInterface::Uptr ioInterface = std::make_unique<IOInterfaceMock>();
  EXPECT_CALL(*mKeySlot, OpenMock(testing::_, testing::_))
      .Times(1)
      .WillOnce(Return(testing::ByMove(std::move(ioInterface))));

  EXPECT_CALL(*mKeyStorageProvider, LoadKeySlotMock(testing::_))
      .Times(1)
      .WillOnce(Return(testing::ByMove(static_cast<KeySlot::Uptr>(std::move(mKeySlot)))));

  EXPECT_CALL(mockKSP, LoadKeyStorageProvider())
      .Times(1)
      .WillOnce(Return(testing::ByMove(std::move(mKeyStorageProvider))));

  ara::crypto::cryp::CryptoProvider::AlgId algId = 34;
  ;
  EXPECT_CALL(*mCryptoProvider, LoadSymmetricKeyMock(testing::_))
      .Times(1)
      .WillOnce(Return(testing::ByMove(static_cast<SymmetricKey::Uptrc>(std::move(mSymKey)))));
  EXPECT_CALL(*mCryptoProvider, ConvertToAlgIdMock(testing::_)).Times(1).WillOnce(Return(algId));

  EXPECT_CALL(*mCryptoProvider, CreateMessageAuthCodeCtxMock(testing::_))
      .WillOnce(Return(testing::ByMove(static_cast<MessageAuthnCodeCtx::Uptr>(std::move(mMacCtx)))));

  LoadCryptoProviderMock mockCP;
  EXPECT_CALL(mockCP, LoadCryptoProvider(testing::_))
      .Times(1)
      .WillOnce(Return(testing::ByMove(std::move(mCryptoProvider))));

  SecOCMac secocMac{csmMac, m_utils_mock};
  static_cast<bool>(secocMac);
  ASSERT_TRUE(secocMac);
}

} // namespace SecOCMac_UT
} // namespace testing

int main(int argc, char** argv)
{
  // The following line must be executed to initialize Google Mock
  // (and Google Test) before running the tests.
  ::testing::InitGoogleMock(&argc, argv);
  return RUN_ALL_TESTS();
}
