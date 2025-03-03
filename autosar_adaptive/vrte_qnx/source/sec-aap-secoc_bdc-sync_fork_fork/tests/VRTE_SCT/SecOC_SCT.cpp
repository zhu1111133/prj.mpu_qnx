#include "secoc/SecOCUtils.hpp"
#include <secoc/SecOC.hpp>
#include <secoc/SecOCAuthenticate.hpp>
#include <secoc/SecOCVerify.hpp>

#include "CryptoProviderMock.hpp"
#include "IOInterfaceMock.hpp"
#include "KeySlotMock.hpp"
#include "KeyStorageProviderMock.hpp"
#include "MessageAuthnCodeCtxMock.hpp"
#include "SignatureMock.hpp"
#include "SymmetricKeyMock.hpp"
#include "ara/crypto/common/base_id_types.h"
#include "entryPointStub.hpp"

#include "test_util.hpp"
#include "gtest/gtest.h"
#include <gmock/gmock.h>

using namespace bosch::vrte::sec::secoc;
using namespace ara::com::secoc;
using ::testing::Return;
using ::testing::SetArgReferee;
using namespace std;

class SecOC_Failures : public ::testing::Test
{
public:
    std::shared_ptr<SecOCAuthenticate> pSecOCAuthenticate;
    SecOCCryptoCfg secocCryptoCfg;
    std::shared_ptr<SecOCUtils> m_utils;
    LoadKeyStorageProviderMock mockKSP;
    std::unique_ptr<KeyStorageProviderMock> mKeyStorageProvider;
    std::unique_ptr<KeySlotMock> mKeySlot;
    std::unique_ptr<CryptoProviderMock> mCryptoProvider;
    std::unique_ptr<SymmetricKeyMock> mSymKey;
    std::unique_ptr<MessageAuthnCodeCtxMock> mMacCtx;
    std::unique_ptr<SignatureMock> mSignature;

    std::uint16_t TestData_AuthenticationBuildAttempts = 3;
    std::uint16_t TestData_VerifyAttempts = 10;

    AuthCfg mAuthCfg_25{{0x0025, 64, 0, 64, 8}, TestData_AuthenticationBuildAttempts};
    AuthCfg mAuthCfg_26{{0x0026, 64, 0, 64, 8}, TestData_AuthenticationBuildAttempts};
    AuthCfg mAuthCfg_27{{0x0027, 64, 0x0013, 64, 8}, TestData_AuthenticationBuildAttempts};
    VerifyCfg verifyCfg_25{{0x0025, 64, 0, 64, 8},
                           TestData_AuthenticationBuildAttempts,
                           TestData_VerifyAttempts};
    VerifyCfg verifyCfg_26{{0x0026, 64, 0, 64, 8},
                           TestData_AuthenticationBuildAttempts,
                           TestData_VerifyAttempts};
    VerifyCfg verifyCfg_27{{0x0027, 64, 0x0013, 64, 8},
                           TestData_AuthenticationBuildAttempts,
                           TestData_VerifyAttempts};

    SecOCCryptoCfg csmMac{"CMAC/AES-128", "SecOC_QTProcess/SecOC_QTExecutable/RSCP_SecOC_QTUser/RP_SecOC_QTApp_CP", "aes128/symKey"};
    uint8_t Msg_pdu_440[256] = {};

protected:
    SecOC_Failures()
    {
        // Initialize all basic and common inputs for test class. Or DoNothing.
        // This constructor is optional.
    }

    void SetUp()
    {
        // It is called before each test method begins.
        m_utils = std::make_shared<SecOCUtils>();
        mKeyStorageProvider = std::make_unique<KeyStorageProviderMock>();
        mKeySlot = std::make_unique<KeySlotMock>();
        mCryptoProvider = std::make_unique<CryptoProviderMock>();
        mSymKey = std::make_unique<SymmetricKeyMock>();
        mMacCtx = std::make_unique<MessageAuthnCodeCtxMock>();
        mSignature = std::make_unique<SignatureMock>();
    }

    void TearDown()
    {
        // It is called after each test method completes.
    }

    virtual ~SecOC_Failures()
    {
        // all pointers are smart
    }
};

/* TC to check how the SecOC wil handle the error of FV not available returned from FVM*/
TEST_F(SecOC_Failures, SecOCAuthFVNotAvailable)
{
    SecOCCryptoCfg csmMac{"CMAC/AES-128", "SecOC_QTProcess/SecOC_QTExecutable/RSCP_SecOC_QTUser/RP_SecOC_QTApp_CP", "aes128/symKey"};

    ara::crypto::IOInterface::Uptr ioInterface = std::make_unique<IOInterfaceMock>();
    EXPECT_CALL(*mKeySlot, OpenMock(testing::_, testing::_))
        .Times(1)
        .WillOnce(Return(testing::ByMove(std::move(ioInterface))));

    EXPECT_CALL(*mKeyStorageProvider, LoadKeySlot(testing::_, testing::_))
        .Times(1)
        .WillOnce(Return(testing::ByMove(static_cast<KeySlot::Uptr>(std::move(mKeySlot)))));

    EXPECT_CALL(mockKSP, LoadKeyStorageProvider())
        .Times(1)
        .WillOnce(Return(testing::ByMove(std::move(mKeyStorageProvider))));

    EXPECT_CALL(*mCryptoProvider, LoadSymmetricKeyMock(testing::_))
        .Times(1)
        .WillOnce(Return(testing::ByMove(
            ara::core::Result<SymmetricKey::Uptrc>::FromError(CryptoErrc::kUnsupported))));

    LoadCryptoProviderMock mockCP;
    EXPECT_CALL(mockCP, LoadCryptoProvider(testing::_))
        .Times(1)
        .WillOnce(Return(testing::ByMove(std::move(mCryptoProvider))));

    SecOCAuthenticate SecAuth{mAuthCfg_27, csmMac};

    SecOcStatusResult retVal = SecOcStatusResult::kSecOcVerificationFailure;
    uint16_t authenticMsgLength = 10;
    uint8_t pAuthenticMsg[128] = {10, 20, 30};
    retVal = SecAuth.SecOCAuthenticateMessage(pAuthenticMsg, authenticMsgLength);
    EXPECT_EQ(retVal, SecOcStatusResult::kSecOcVerificationFailure);
}

TEST_F(SecOC_Failures, SecOCAuthLoadKSPReturnedNull)
{
    EXPECT_CALL(mockKSP, LoadKeyStorageProvider())
        .Times(1)
        .WillOnce(Return(testing::ByMove(nullptr)));

    SecOCCryptoCfg csmMac{"CMAC/AES-128", "", "aes128/symKey"};

    SecOCAuthenticate SecAuth{mAuthCfg_27, csmMac};

    SecOcStatusResult retVal = SecOcStatusResult::kSecOcVerificationFailure;
    uint16_t authenticMsgLength = 10;
    uint8_t pAuthenticMsg[128] = {10, 20, 30};
    retVal = SecAuth.SecOCAuthenticateMessage(pAuthenticMsg, authenticMsgLength);
    EXPECT_EQ(retVal, SecOcStatusResult::kSecOcVerificationFailure);
}

TEST_F(SecOC_Failures, SecOCMsgAuthEmptyDigest)
{
    SecOCCryptoCfg csmMac{"CMAC/AES-128", "SecOC_QTProcess/SecOC_QTExecutable/RSCP_SecOC_QTUser/RP_SecOC_QTApp_CP", "aes128/symKey"};

    ara::crypto::IOInterface::Uptr ioInterface = std::make_unique<IOInterfaceMock>();
    EXPECT_CALL(*mKeySlot, OpenMock(testing::_, testing::_))
        .Times(1)
        .WillOnce(Return(testing::ByMove(std::move(ioInterface))));

    EXPECT_CALL(*mKeyStorageProvider, LoadKeySlot(testing::_, testing::_))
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
        .WillOnce(
            Return(testing::ByMove(static_cast<MessageAuthnCodeCtx::Uptr>(std::move(mMacCtx)))));

    LoadCryptoProviderMock mockCP;
    EXPECT_CALL(mockCP, LoadCryptoProvider(testing::_))
        .Times(1)
        .WillOnce(Return(testing::ByMove(std::move(mCryptoProvider))));

    SecOCAuthenticate SecAuth{mAuthCfg_26, csmMac};

    SecOcStatusResult retVal = SecOcStatusResult::kSecOcVerificationFailure;
    uint16_t authenticMsgLength = 10;
    uint8_t pAuthenticMsg[128] = {10, 20, 30};
    retVal = SecAuth.SecOCAuthenticateMessage(pAuthenticMsg, authenticMsgLength);

    EXPECT_EQ(retVal, SecOcStatusResult::kSecOcVerificationFailure);
}

TEST_F(SecOC_Failures, SecOCMsgAuthIncompleteDigestSize)
{
    SecOCCryptoCfg csmMac{"CMAC/AES-128", "SecOC_QTProcess/SecOC_QTExecutable/RSCP_SecOC_QTUser/RP_SecOC_QTApp_CP", "aes128/symKey"};

    ara::crypto::IOInterface::Uptr ioInterface = std::make_unique<IOInterfaceMock>();
    EXPECT_CALL(*mKeySlot, OpenMock(testing::_, testing::_))
        .Times(1)
        .WillOnce(Return(testing::ByMove(std::move(ioInterface))));

    EXPECT_CALL(*mKeyStorageProvider, LoadKeySlot(testing::_, testing::_))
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
        .WillOnce(
            Return(testing::ByMove(static_cast<MessageAuthnCodeCtx::Uptr>(std::move(mMacCtx)))));

    LoadCryptoProviderMock mockCP;
    EXPECT_CALL(mockCP, LoadCryptoProvider(testing::_))
        .Times(1)
        .WillOnce(Return(testing::ByMove(std::move(mCryptoProvider))));

    SecOCAuthenticate SecAuth{mAuthCfg_26, csmMac};

    SecOcStatusResult retVal = SecOcStatusResult::kSecOcVerificationFailure;
    uint16_t authenticMsgLength = 10;
    uint8_t pAuthenticMsg[128] = {10, 20, 30};
    retVal = SecAuth.SecOCAuthenticateMessage(pAuthenticMsg, authenticMsgLength);

    EXPECT_EQ(retVal, SecOcStatusResult::kSecOcVerificationFailure);
}

TEST_F(SecOC_Failures, SecOCAuthLoadSymmetricFails)
{
    SecOCCryptoCfg csmMac{"CMAC/AES-128", "SecOC_QTProcess/SecOC_QTExecutable/RSCP_SecOC_QTUser/RP_SecOC_QTApp_CP", "aes128/symKey"};

    ara::crypto::IOInterface::Uptr ioInterface = std::make_unique<IOInterfaceMock>();
    EXPECT_CALL(*mKeySlot, OpenMock(testing::_, testing::_))
        .Times(1)
        .WillOnce(Return(testing::ByMove(std::move(ioInterface))));

    EXPECT_CALL(*mKeyStorageProvider, LoadKeySlot(testing::_, testing::_))
        .Times(1)
        .WillOnce(Return(testing::ByMove(static_cast<KeySlot::Uptr>(std::move(mKeySlot)))));

    EXPECT_CALL(mockKSP, LoadKeyStorageProvider())
        .Times(1)
        .WillOnce(Return(testing::ByMove(std::move(mKeyStorageProvider))));

    EXPECT_CALL(*mCryptoProvider, LoadSymmetricKeyMock(testing::_))
        .Times(1)
        .WillOnce(Return(testing::ByMove(
            ara::core::Result<SymmetricKey::Uptrc>::FromError(CryptoErrc::kUnsupported))));

    LoadCryptoProviderMock mockCP;
    EXPECT_CALL(mockCP, LoadCryptoProvider(testing::_))
        .Times(1)
        .WillOnce(Return(testing::ByMove(std::move(mCryptoProvider))));

    SecOCAuthenticate SecAuth{mAuthCfg_26, csmMac};

    SecOcStatusResult retVal = SecOcStatusResult::kSecOcVerificationFailure;
    uint16_t authenticMsgLength = 10;
    uint8_t pAuthenticMsg[128] = {10, 20, 30};
    retVal = SecAuth.SecOCAuthenticateMessage(pAuthenticMsg, authenticMsgLength);

    EXPECT_EQ(retVal, SecOcStatusResult::kSecOcVerificationFailure);
}

TEST_F(SecOC_Failures, SecOCVerifyLoadKSPNull)
{
    EXPECT_CALL(mockKSP, LoadKeyStorageProvider())
        .Times(1)
        .WillOnce(Return(testing::ByMove(std::move(nullptr))));

    SecOCCryptoCfg csmMac{"CMAC/AES-128", "", "aes128/symKey"};
    SecOCVerify secocVerify{verifyCfg_25, csmMac};

    SecOcStatusResult retVal = SecOcStatusResult::kSecOcVerificationFailure;
    uint8_t* pSecuredMsg = (uint8_t*)secured_pdu_TxProcessing_Tx37H0A64B0F64T8_A440;
    uint32_t securedMsgLength = sizeof(secured_pdu_TxProcessing_Tx37H0A64B0F64T8_A440);

    retVal = secocVerify.SecOCVerifyMessage(pSecuredMsg, securedMsgLength);
    EXPECT_EQ(retVal, SecOcStatusResult::kSecOcVerificationFailure);
}

TEST_F(SecOC_Failures, SecOCVerifyLoadSymmetricFails)
{
    SecOCCryptoCfg csmMac{"CMAC/AES-128", "SecOC_QTProcess/SecOC_QTExecutable/RSCP_SecOC_QTUser/RP_SecOC_QTApp_CP", "aes128/symKey"};

    ara::crypto::IOInterface::Uptr ioInterface = std::make_unique<IOInterfaceMock>();
    EXPECT_CALL(*mKeySlot, OpenMock(testing::_, testing::_))
        .Times(1)
        .WillOnce(Return(testing::ByMove(std::move(ioInterface))));

    EXPECT_CALL(*mKeyStorageProvider, LoadKeySlot(testing::_, testing::_))
        .Times(1)
        .WillOnce(Return(testing::ByMove(static_cast<KeySlot::Uptr>(std::move(mKeySlot)))));

    EXPECT_CALL(mockKSP, LoadKeyStorageProvider())
        .Times(1)
        .WillOnce(Return(testing::ByMove(std::move(mKeyStorageProvider))));

    EXPECT_CALL(*mCryptoProvider, LoadSymmetricKeyMock(testing::_))
        .Times(1)
        .WillOnce(Return(testing::ByMove(
            ara::core::Result<SymmetricKey::Uptrc>::FromError(CryptoErrc::kUnsupported))));

    LoadCryptoProviderMock mockCP;
    EXPECT_CALL(mockCP, LoadCryptoProvider(testing::_))
        .Times(1)
        .WillOnce(Return(testing::ByMove(std::move(mCryptoProvider))));

    SecOCVerify secocVerify{verifyCfg_25, csmMac};
    SecOcStatusResult retVal = SecOcStatusResult::kSecOcVerificationFailure;
    uint8_t* pSecuredMsg = (uint8_t*)secured_pdu_TxProcessing_Tx37H0A64B0F64T8_A440;
    uint32_t securedMsgLength = sizeof(secured_pdu_TxProcessing_Tx37H0A64B0F64T8_A440);

    retVal = secocVerify.SecOCVerifyMessage(pSecuredMsg, securedMsgLength);
    EXPECT_EQ(retVal, SecOcStatusResult::kSecOcVerificationFailure);
}

TEST_F(SecOC_Failures, SecOCVerifyFVNotAvailable)
{
    SecOCCryptoCfg csmMac{"CMAC/AES-128", "SecOC_QTProcess/SecOC_QTExecutable/RSCP_SecOC_QTUser/RP_SecOC_QTApp_CP", "aes128/symKey"};

    ara::crypto::IOInterface::Uptr ioInterface = std::make_unique<IOInterfaceMock>();
    EXPECT_CALL(*mKeySlot, OpenMock(testing::_, testing::_))
        .Times(1)
        .WillOnce(Return(testing::ByMove(std::move(ioInterface))));

    EXPECT_CALL(*mKeyStorageProvider, LoadKeySlot(testing::_, testing::_))
        .Times(1)
        .WillOnce(Return(testing::ByMove(static_cast<KeySlot::Uptr>(std::move(mKeySlot)))));

    EXPECT_CALL(mockKSP, LoadKeyStorageProvider())
        .Times(1)
        .WillOnce(Return(testing::ByMove(std::move(mKeyStorageProvider))));

    EXPECT_CALL(*mCryptoProvider, LoadSymmetricKeyMock(testing::_))
        .Times(1)
        .WillOnce(Return(testing::ByMove(
            ara::core::Result<SymmetricKey::Uptrc>::FromError(CryptoErrc::kUnsupported))));

    LoadCryptoProviderMock mockCP;
    EXPECT_CALL(mockCP, LoadCryptoProvider(testing::_))
        .Times(1)
        .WillOnce(Return(testing::ByMove(std::move(mCryptoProvider))));

    SecOCVerify secocVerify{verifyCfg_27, csmMac};

    SecOcStatusResult retVal = SecOcStatusResult::kSecOcVerificationFailure;
    uint16_t authenticMsgLength = 10;
    uint8_t pAuthenticMsg[128] = {10, 20, 30};
    retVal = secocVerify.SecOCVerifyMessage(pAuthenticMsg, authenticMsgLength);
    EXPECT_EQ(retVal, SecOcStatusResult::kSecOcVerificationFailure);
}

TEST_F(SecOC_Failures, SecOCMsgVerifyEmptyDigest)
{
    SecOCCryptoCfg csmMac{"CMAC/AES-128", "SecOC_QTProcess/SecOC_QTExecutable/RSCP_SecOC_QTUser/RP_SecOC_QTApp_CP", "aes128/symKey"};

    ara::crypto::IOInterface::Uptr ioInterface = std::make_unique<IOInterfaceMock>();
    EXPECT_CALL(*mKeySlot, OpenMock(testing::_, testing::_))
        .Times(1)
        .WillOnce(Return(testing::ByMove(std::move(ioInterface))));

    EXPECT_CALL(*mKeyStorageProvider, LoadKeySlot(testing::_, testing::_))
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
    // byte.resize(10);

    EXPECT_CALL(*mMacCtx, FinishMock(testing::_))
        .Times(1)
        .WillOnce(Return(testing::ByMove(static_cast<Signature::Uptrc>(std::move(mSignature)))));
    EXPECT_CALL(*mMacCtx, GetDigestMock(testing::_)).Times(1).WillOnce(Return(byte));

    EXPECT_CALL(*mCryptoProvider, CreateMessageAuthCodeCtxMock(testing::_))
        .Times(1)
        .WillOnce(
            Return(testing::ByMove(static_cast<MessageAuthnCodeCtx::Uptr>(std::move(mMacCtx)))));

    LoadCryptoProviderMock mockCP;
    EXPECT_CALL(mockCP, LoadCryptoProvider(testing::_))
        .Times(1)
        .WillOnce(Return(testing::ByMove(std::move(mCryptoProvider))));

    SecOCVerify secocVerify{verifyCfg_25, csmMac};

    SecOcStatusResult retVal = SecOcStatusResult::kSecOcVerificationFailure;
    uint8_t* pSecuredMsg = (uint8_t*)secured_pdu_TxProcessing_Tx37H0A64B0F64T8_A440;
    uint32_t securedMsgLength = sizeof(secured_pdu_TxProcessing_Tx37H0A64B0F64T8_A440);

    retVal = secocVerify.SecOCVerifyMessage(pSecuredMsg, securedMsgLength);
    EXPECT_EQ(retVal, SecOcStatusResult::kSecOcVerificationFailure);
}

TEST_F(SecOC_Failures, SecOCMsgVerifyIncompleteDigestSize)
{
    SecOCCryptoCfg csmMac{"CMAC/AES-128", "SecOC_QTProcess/SecOC_QTExecutable/RSCP_SecOC_QTUser/RP_SecOC_QTApp_CP", "aes128/symKey"};

    ara::crypto::IOInterface::Uptr ioInterface = std::make_unique<IOInterfaceMock>();
    EXPECT_CALL(*mKeySlot, OpenMock(testing::_, testing::_))
        .Times(1)
        .WillOnce(Return(testing::ByMove(std::move(ioInterface))));

    EXPECT_CALL(*mKeyStorageProvider, LoadKeySlot(testing::_, testing::_))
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
        .WillOnce(
            Return(testing::ByMove(static_cast<MessageAuthnCodeCtx::Uptr>(std::move(mMacCtx)))));

    LoadCryptoProviderMock mockCP;
    EXPECT_CALL(mockCP, LoadCryptoProvider(testing::_))
        .Times(1)
        .WillOnce(Return(testing::ByMove(std::move(mCryptoProvider))));

    SecOCVerify secocVerify{verifyCfg_26, csmMac};

    SecOcStatusResult retVal = SecOcStatusResult::kSecOcVerificationFailure;
    uint8_t* pSecuredMsg = (uint8_t*)secured_pdu_TxProcessing_Tx37H0A64B0F64T8_A440;
    uint32_t securedMsgLength = sizeof(secured_pdu_TxProcessing_Tx37H0A64B0F64T8_A440);

    retVal = secocVerify.SecOCVerifyMessage(pSecuredMsg, securedMsgLength);
    EXPECT_EQ(retVal, SecOcStatusResult::kSecOcVerificationFailure);
}

TEST_F(SecOC_Failures, SecOCAuthMacCtxFail)
{
    SecOCCryptoCfg csmMac{"CMAC/AES-128", "SecOC_QTProcess/SecOC_QTExecutable/RSCP_SecOC_QTUser/RP_SecOC_QTApp_CP", "aes128/symKey"};

    ara::crypto::IOInterface::Uptr ioInterface = std::make_unique<IOInterfaceMock>();
    EXPECT_CALL(*mKeySlot, OpenMock(testing::_, testing::_))
        .Times(1)
        .WillOnce(Return(testing::ByMove(std::move(ioInterface))));

    EXPECT_CALL(*mKeyStorageProvider, LoadKeySlot(testing::_, testing::_))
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

    EXPECT_CALL(*mCryptoProvider, CreateMessageAuthCodeCtxMock(testing::_))
        .WillOnce(Return(testing::ByMove(
            ara::core::Result<MessageAuthnCodeCtx::Uptr>::FromError(CryptoErrc::kUnsupported))));

    LoadCryptoProviderMock mockCP;
    EXPECT_CALL(mockCP, LoadCryptoProvider(testing::_))
        .Times(1)
        .WillOnce(Return(testing::ByMove(std::move(mCryptoProvider))));

    SecOCAuthenticate SecAuth{mAuthCfg_26, csmMac};
    SecOcStatusResult retVal = SecOcStatusResult::kSecOcVerificationFailure;
    uint16_t authenticMsgLength = 10;
    uint8_t pAuthenticMsg[128] = {10, 20, 30};
    retVal = SecAuth.SecOCAuthenticateMessage(pAuthenticMsg, authenticMsgLength);

    EXPECT_EQ(retVal, SecOcStatusResult::kSecOcVerificationFailure);
}

TEST_F(SecOC_Failures, SecOCVerifyMacCtxFail)
{
    SecOCCryptoCfg csmMac{"CMAC/AES-128", "SecOC_QTProcess/SecOC_QTExecutable/RSCP_SecOC_QTUser/RP_SecOC_QTApp_CP", "aes128/symKey"};

    ara::crypto::IOInterface::Uptr ioInterface = std::make_unique<IOInterfaceMock>();
    EXPECT_CALL(*mKeySlot, OpenMock(testing::_, testing::_))
        .Times(1)
        .WillOnce(Return(testing::ByMove(std::move(ioInterface))));

    EXPECT_CALL(*mKeyStorageProvider, LoadKeySlot(testing::_, testing::_))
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

    EXPECT_CALL(*mCryptoProvider, CreateMessageAuthCodeCtxMock(testing::_))
        .WillOnce(Return(testing::ByMove(
            ara::core::Result<MessageAuthnCodeCtx::Uptr>::FromError(CryptoErrc::kUnsupported))));

    LoadCryptoProviderMock mockCP;
    EXPECT_CALL(mockCP, LoadCryptoProvider(testing::_))
        .Times(1)
        .WillOnce(Return(testing::ByMove(std::move(mCryptoProvider))));

    SecOCVerify secocVerify{verifyCfg_25, csmMac};

    SecOcStatusResult retVal = SecOcStatusResult::kSecOcVerificationFailure;
    uint8_t* pSecuredMsg = (uint8_t*)secured_pdu_TxProcessing_Tx37H0A64B0F64T8_A440;
    uint32_t securedMsgLength = sizeof(secured_pdu_TxProcessing_Tx37H0A64B0F64T8_A440);

    retVal = secocVerify.SecOCVerifyMessage(pSecuredMsg, securedMsgLength);
    EXPECT_EQ(retVal, SecOcStatusResult::kSecOcVerificationFailure);
}

int main(int argc, char** argv)
{
    // The following line must be executed to initialize Google Mock
    // (and Google Test) before running the tests.
    ::testing::InitGoogleMock(&argc, argv);
    return RUN_ALL_TESTS();
}
