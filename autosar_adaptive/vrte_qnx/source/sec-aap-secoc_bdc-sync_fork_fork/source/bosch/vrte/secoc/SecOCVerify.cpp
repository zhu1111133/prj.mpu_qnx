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

#include "secoc/SecOcLogger.hpp"
#include <memory>
#include <secoc/SecOC.hpp>
#include <secoc/SecOCHelper.hpp>
#include <secoc/SecOCMAC.hpp>
#include <secoc/SecOCVerify.hpp>
namespace bosch
{
namespace vrte
{
namespace sec
{
namespace secoc
{
// private

SecOCVerify::SecOCVerify(const VerifyCfg authCfg, SecOCCryptoCfg cryptoCfg):
    mVerifyCfg{authCfg.authenticatorCfg},
    mAuthenticationBuildCounterMax{authCfg.SecOCAuthenticationBuildAttempts},
    mVerificationAttemptCounterMax{authCfg.SecOCAuthenticationVerifyAttempts},
    mSecOCMac{cryptoCfg},
    mFvm{},
    m_utils{}
{
    // minimum possible value is 1
    if (authCfg.SecOCAuthenticationBuildAttempts == 0U)
    {
        LOG_DEBUG << "[SecOCVerify][Constructor] SecOCAuthenticationBuildAttempts should not be 0 "
                     ", hence setting to 1 \n";
        mAuthenticationBuildCounterMax = 1U;
    }
    if (authCfg.SecOCAuthenticationVerifyAttempts == 0U)
    {
        LOG_DEBUG << "[SecOCVerify][Constructor] SecOCAuthenticationVerifyAttempts should not be 0 "
                     ", hence setting to 1 \n";
        mVerificationAttemptCounterMax = 1U;
    }
    mFvm.Initialize();
}

SecOCVerify::SecOCVerify(const VerifyCfg authCfg,
                         const ara::core::String& verificationAlgorithm,
                         const ara::core::InstanceSpecifier& keySlotISpec
                         ):
    SecOCVerify(authCfg,
                SecOCCryptoCfg{verificationAlgorithm.c_str(), "", {keySlotISpec.ToString().data()}})
{
}

/* Returns the length of authenticator (freshness + mac value) which is present at the end of
 * secured message */
uint16_t SecOCVerify::SecOCGetAuthenticationLen()
{
    return m_utils.authenticationLengthInMsg(mVerifyCfg);
}
// coverity[autosar_cpp14_a7_1_5_violation] Cannot change - function with trailing return type
auto SecOCVerify::ExtractFreshnessAndAuth(uint8_t* pSecuredMsg, uint32_t securedMsgLength) const
    -> ara::core::Result<MsgExtraction>
{

    std::uint16_t authLenInBits {mVerifyCfg.authInfoTxLength};
    std::uint16_t fvLenInBits {mVerifyCfg.freshnessValueLength};
    if (mVerifyCfg.authInfoTxLength == 0U)
    {
        authLenInBits = k_macLength;
    }
    if (mVerifyCfg.freshnessValueTxLength != 0U)
    {
        fvLenInBits = mVerifyCfg.freshnessValueTxLength;
    }
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] #52378: type auto shall not be initialized with {} AUTOSAR.8.5.3A
    auto authLenInBytes = getMinBytesToStoreBits(authLenInBits);
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] #52378: type auto shall not be initialized with {} AUTOSAR.8.5.3A
    auto fvLenInBytes = getMinBytesToStoreBits(fvLenInBits);

    ara::com::secoc::FVContainer fvc{};
    fvc.length = fvLenInBits;
    // coverity[autosar_cpp14_m5_0_15_violation:FALSE] -> False positive, bracket operator is used, not pointer arithmetic
    // coverity[autosar_cpp14_a4_7_1_violation] -> pSecuredMsg cannot hold data more than uint8
	#if 0
    fvc.value.assign(&pSecuredMsg[securedMsgLength - authLenInBytes - fvLenInBytes],
                     // coverity[autosar_cpp14_m5_0_15_violation:FALSE] -> False positive, bracket operator is used, not pointer arithmetic
                     // coverity[autosar_cpp14_a4_7_1_violation] -> pSecuredMsg cannot hold data more than uint8
                     &pSecuredMsg[securedMsgLength - authLenInBytes]);
	#else
    //SEM: Changed to insert to avoid compiler warning w.r.t. argument 1 null
    // coverity[autosar_cpp14_m5_0_15_violation:FALSE] -> False positive, bracket operator is used, not pointer arithmetic
    // coverity[autosar_cpp14_a4_7_1_violation] -> pSecuredMsg cannot hold data more than uint8
    fvc.value.insert(fvc.value.end(),
                     &pSecuredMsg[securedMsgLength - authLenInBytes - fvLenInBytes],
                     // coverity[autosar_cpp14_m5_0_15_violation:FALSE] -> False positive, bracket operator is used, not pointer arithmetic
                     // coverity[autosar_cpp14_a4_7_1_violation] -> pSecuredMsg cannot hold data more than uint8
                     &pSecuredMsg[securedMsgLength - authLenInBytes]);
#endif

    ara::core::Vector<uint8_t> authenticator{};
    // coverity[autosar_cpp14_m5_0_15_violation:FALSE] -> False positive, bracket operator is used, not pointer arithmetic
    // coverity[autosar_cpp14_a4_7_1_violation] -> pSecuredMsg cannot hold data more than uint8
#if 0
    authenticator.assign(&pSecuredMsg[securedMsgLength - authLenInBytes],
                         // coverity[autosar_cpp14_m5_0_15_violation:FALSE] -> False positive, bracket operator is used, not pointer arithmetic
                         // coverity[autosar_cpp14_a4_7_1_violation] -> pSecuredMsg cannot hold data more than uint8
                         &pSecuredMsg[securedMsgLength]);
#else
    //SEM: Changed to insert to avoid compiler warning w.r.t. argument 1 null
    authenticator.insert(authenticator.end(),
                         &pSecuredMsg[securedMsgLength - authLenInBytes],
                         // coverity[autosar_cpp14_m5_0_15_violation:FALSE] -> False positive, bracket operator is used, not pointer arithmetic
                         // coverity[autosar_cpp14_a4_7_1_violation] -> pSecuredMsg cannot hold data more than uint8
                         &pSecuredMsg[securedMsgLength]);
#endif

    return ara::core::Result<MsgExtraction>::FromValue({fvc, authenticator, authLenInBits});
}

SecOcStatusResult SecOCVerify::SecOCVerifyMessage(uint8_t* pSecuredMsg, uint32_t securedMsgLength)
{
    LOG_DEBUG << "SecOCVerifyMessage\n";
    if (!mSecOCMac)
    {
        LOG_ERROR << "Error in mSecOCMac object (not properly initialized)\n";
        return SecOcStatusResult::kSecOcVerificationFailure;
    }

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] #52378: type auto shall not be initialized with {} AUTOSAR.8.5.3A
    auto extract = ExtractFreshnessAndAuth(pSecuredMsg, securedMsgLength);

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] #52378: type auto shall not be initialized with {} AUTOSAR.8.5.3A
    auto fvcTx = extract.Value().fv;
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] #52378: type auto shall not be initialized with {} AUTOSAR.8.5.3A
    auto txAuthenticator = extract.Value().auth;
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] #52378: type auto shall not be initialized with {} AUTOSAR.8.5.3A
    auto authLenInMsgInBytes = getMinBytesToStoreBits(extract.Value().authLenInBits);

    ara::core::Vector<std::uint8_t> completeFV{};
    
    bosch::vrte::sec::secoc::SecOcStatusResult verificationStatus {SecOcStatusResult::kSecOcVerificationFailure};

    // PRS_SECOC_00301 and PRS_SECOC_00302
    std::uint16_t authenticationBuildCounter {0U};
    std::uint16_t verificationAttemptCounter {0U};
    while ((authenticationBuildCounter < mAuthenticationBuildCounterMax) &&
           (verificationAttemptCounter < mVerificationAttemptCounterMax))
    {
        // coverity[autosar_cpp14_a8_5_2_violation:FALSE] #52378: type auto shall not be initialized with {} AUTOSAR.8.5.3A
        auto rxFvcResult = mFvm.GetRxFreshness(
            mVerifyCfg.freshnessValID,
            fvcTx,
            verificationAttemptCounter); // PRS_SecOc_00305 when executed in next iteration
        if (!rxFvcResult.HasValue())
        {
            if (ara::com::secoc::SecOcFvmErrc::kFVNotAvailable == rxFvcResult.Error())
            {
                authenticationBuildCounter++; // PRS_SecOc_00303
                continue;
            }
            else
            {
                // non recoverable
                verificationStatus =
                    SecOcStatusResult::kSecOcFreshnessFailure; // PRS_SECOC_00312
                LOG_ERROR << " [SecOCVerify][SecOCVerifyMessage] FVM non recoverable error (no "
                            << "result) \n";
                authenticationBuildCounter = 0U;
                verificationAttemptCounter++;
                continue;
            }
        }

        // coverity[autosar_cpp14_a8_5_2_violation:FALSE] #52378: type auto shall not be initialized with {} AUTOSAR.8.5.3A
        auto completeFVRes =
            getCompleteFvAsPerLength(rxFvcResult.Value(), mVerifyCfg.freshnessValueLength);
        if (!completeFVRes.HasValue())
        {
            // non recoverable
            verificationStatus = SecOcStatusResult::kSecOcFreshnessFailure;
            LOG_ERROR << " [SecOCVerify][SecOCVerifyMessage] FVM non recoverable error \n";
            authenticationBuildCounter = 0U;
            verificationAttemptCounter++;
            continue;
        }
#if 0            
        completeFV.assign(completeFVRes.Value().value.begin(),
                            completeFVRes.Value().value.end());
#else
            completeFV.insert(completeFV.end(),
                              completeFVRes.Value().value.begin(),
                              completeFVRes.Value().value.end());
#endif


        // verify the message by calculating the MAC using the Secured message
        ara::core::Vector<uint8_t> dataToAuthenticator{};
        dataToAuthenticator.emplace_back(
            static_cast<std::uint8_t>(((mVerifyCfg.dataID >> 8U) & 0xFFU)));
        dataToAuthenticator.emplace_back(static_cast<std::uint8_t>((mVerifyCfg.dataID & 0xFFU)));
        // coverity[autosar_cpp14_a4_7_1_violation] Data loss not possible
        size_t authMsgLength{securedMsgLength -
                             // coverity[autosar_cpp14_a4_7_1_violation] getMinBytesToStoreBits never stores a value larger than uint16
                             getMinBytesToStoreBits(static_cast<uint16_t>(fvcTx.length)) -
                             authLenInMsgInBytes};
        static_cast<void>(dataToAuthenticator.insert(dataToAuthenticator.cend(),
                                                     pSecuredMsg,
                                                     // coverity[autosar_cpp14_m5_0_15_violation:FALSE] -> False positive, bracket operator is used, not pointer arithmetic
                                                     &pSecuredMsg[authMsgLength]));
        static_cast<void>(dataToAuthenticator.insert(dataToAuthenticator.cend(),
                                                     completeFV.cbegin(),
                                                     completeFV.cend()));

        // For MAC Verification Crypto does not define any recoverable error, thus we do not need
        // any retries. see SecOCVerify.hpp Design Decision 3
        verificationStatus =
            mSecOCMac.SecOCVerifyMAC(ara::core::Span<uint8_t>{txAuthenticator},
                                     ara::core::Span<uint8_t>{dataToAuthenticator});
        if (SecOcStatusResult::kSecOcVerificationSuccess == verificationStatus)
        {
            return SecOcStatusResult::kSecOcVerificationSuccess;
        }
        break;
    }

    // Handling in case no successful verification was possible
    LOG_ERROR << " [SecOCVerify][SecOCVerifyMessage] failure ! \n";

    if (SecOcStatusResult::kSecOcFreshnessFailure == verificationStatus)
    {
        return SecOcStatusResult::kSecOcFreshnessFailure;
    }
    else if (authenticationBuildCounter >= mAuthenticationBuildCounterMax)
    {
        return SecOcStatusResult::kSecOcAuthenticationBuildFailure;
    }
    else
    {
        return SecOcStatusResult::kSecOcVerificationFailure;
    }
}

SecOCVerify::operator bool() const
{
    bool ret {true};

    // TODO: 16 should be replaced by a digest length, depending on chosen cmac algorithm
    // coverity[autosar_cpp14_m0_1_2_violation] Corresponding variable name required as per PRS_SecOc_00315
    // coverity[autosar_cpp14_m0_1_9_violation] Corresponding variable name required as per PRS_SecOc_00315
    ret = ret && (k_macLength >= mVerifyCfg.authInfoTxLength);
    ret = ret && (mVerifyCfg.freshnessValueLength >= mVerifyCfg.freshnessValueTxLength);
    ret = ret && (k_freshnessLength >= mVerifyCfg.freshnessValueLength);

    // Current Limitations
    ret = ret && ((mVerifyCfg.authInfoTxLength % 8U) == 0U);
    ret = ret && ((mVerifyCfg.freshnessValueLength % 8U) == 0U);
    ret = ret && ((mVerifyCfg.freshnessValueTxLength % 8U) == 0U);

    // then check crypto config (use boolean operator)
    ret = ret && mSecOCMac;

    return ret;
}

} // namespace secoc
} // namespace sec
} // namespace vrte
} // namespace bosch
