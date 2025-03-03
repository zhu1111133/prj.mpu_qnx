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
#include <iostream>
#include <memory>
#include <secoc/SecOC.hpp>
#include <secoc/SecOCAuthenticate.hpp>
#include <secoc/SecOCHelper.hpp>
#include <secoc/SecOCMAC.hpp>

namespace bosch
{
namespace vrte
{
namespace sec
{
namespace secoc
{
SecOCAuthenticate::SecOCAuthenticate(const AuthCfg authCfg, SecOCCryptoCfg cryptoCfg):
    mAuthCfg{authCfg.authenticatorCfg},
    mAuthenticationBuildCounter{authCfg.SecOCAuthenticationBuildAttempts},
    mSecOCMac{cryptoCfg},
    mFvm{},
    m_utils{}
{
    LOG_DEBUG << "SecOCAuthenticate Constructor Called....\n";
    if (authCfg.SecOCAuthenticationBuildAttempts == 0U)
    {
        LOG_ERROR << "Authentication build counter should not be 0, hence setting it to 1\n";
        mAuthenticationBuildCounter = 1U;
    }
    // clang-format off
// RULECHECKER_comment(2, 1, check_function_return_unused, "Function return value not used", true)
    // clang-format on
    mFvm.Initialize();
}

SecOCAuthenticate::SecOCAuthenticate(const AuthCfg authCfg,
                                     const ara::core::String& authenticationAlgorithm,
                                     const ara::core::InstanceSpecifier& keySlotISpec
                                    ):
    SecOCAuthenticate(
        authCfg,
        SecOCCryptoCfg{authenticationAlgorithm.c_str(), "", {keySlotISpec.ToString().data()}})
{
}

SecOCAuthenticate::operator bool() const
{
bool ret {true};
    // do error checking for configuration
    // first check authentication
    // k_macLength: 16 should be replaced by a digest length, depending on cmac algorithm chosen
    // coverity[autosar_cpp14_m0_1_2_violation] Corresponding variable name required as per PRS_SecOc_00315
    // coverity[autosar_cpp14_m0_1_9_violation] Corresponding variable name required as per PRS_SecOc_00315
    ret = ret && (k_macLength >= mAuthCfg.authInfoTxLength);
    ret = ret && (mAuthCfg.freshnessValueLength >= mAuthCfg.freshnessValueTxLength);
    ret = ret && (k_freshnessLength >= mAuthCfg.freshnessValueLength);

    // Current Limitations
    ret = ret && ((mAuthCfg.authInfoTxLength % 8U) == 0U);
    ret = ret && ((mAuthCfg.freshnessValueLength % 8U) == 0U);
    ret = ret && ((mAuthCfg.freshnessValueTxLength % 8U) == 0U);

    // then check crypto config (use boolean operator)
    ret = ret && mSecOCMac;

    return ret;
}

/* Frame the final response with given authentic data , freshness value and authenticator */
void SecOCAuthenticate::createSecuredMsg(
    uint8_t* pAuthenticMsg,
    uint32_t authenticMsgLength,
    const ara::core::Vector<uint8_t>& freshnessValue,
    ara::core::Array<uint8_t, k_macLengthBytes>& authenticator) const
{
    // TODO: Currently we limit truncAuth and complete FV to multiples of 8. Thus only full bytes
    // are copied.
    std::uint16_t authLenInBits {mAuthCfg.authInfoTxLength};
    std::uint16_t fvLenInBits {mAuthCfg.freshnessValueLength};
    if (mAuthCfg.authInfoTxLength == 0U)
    {
        authLenInBits = k_macLength;
    }
    if (mAuthCfg.freshnessValueTxLength != 0U)
    {
        fvLenInBits = mAuthCfg.freshnessValueTxLength;
    }
    
    std::uint16_t authLenInBytes {getMinBytesToStoreBits(authLenInBits)};
    std::uint16_t fvLenInBytes {getMinBytesToStoreBits(fvLenInBits)};

    /* secured packet = authentic-pdu | freshness(truncated/optional) | authenticator (truncated) */
    // coverity[autosar_cpp14_a4_7_1_violation] -> Static cast required since vector cannot be comapred to integer
    if(static_cast<uint8_t>(freshnessValue.size()) > 0U)
    {
    static_cast<void>(std::copy(freshnessValue.end() - static_cast<ssize_t>(fvLenInBytes),
                                freshnessValue.end(),
                                // coverity[autosar_cpp14_m5_0_15_violation:FALSE] -> False positive, bracket operator is used, not pointer arithmetic
                                &pAuthenticMsg[authenticMsgLength]));
    }

    static_cast<void>(std::copy(authenticator.begin(),
                                // coverity[autosar_cpp14_m5_0_15_violation:FALSE] -> False positive, bracket operator is used, not pointer arithmetic
                                &(authenticator.begin()[authLenInBytes]),
                                // coverity[autosar_cpp14_m5_0_15_violation:FALSE] -> False positive, bracket operator is used, not pointer arithmetic
                                // coverity[autosar_cpp14_a4_7_1_violation] -> pAuthenticMsg cannot hold data more than uint8
                                &pAuthenticMsg[authenticMsgLength + fvLenInBytes]));
}

/* Returns the length of freshness value + authenticator which will be added by SecOC at the end of
 * authentic message */
uint16_t SecOCAuthenticate::SecOCGetAuthenticationLen()
{
    return m_utils.authenticationLengthInMsg(mAuthCfg);
}

SecOcStatusResult SecOCAuthenticate::SecOCAuthenticateMessage(uint8_t* pAuthenticMsg,
                                                              uint32_t authenticMsgLength)
{
    // If not setup correctly, we cannot perform any MAC operation
    if (!mSecOCMac)
    {
        LOG_ERROR << "Error in mSecOCMac object (not properly initialized)\n";
        return SecOcStatusResult::kSecOcVerificationFailure;
    }

    // Check whether the buffer given is valid and there is atleast one byte of authentic data to be
    // secured
    if ((pAuthenticMsg == nullptr) || (authenticMsgLength == 0U))
    {
        LOG_ERROR << "Invalid Buffer passed\n";
        return SecOcStatusResult::kSecOcVerificationFailure;
    }

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] #52378: type auto shall not be initialized with {} AUTOSAR.8.5.3A
    auto freshnessValueResult =
        ara::core::Result<ara::com::secoc::FVContainer, ara::com::secoc::SecOcFvmErrc>::FromError(
            ara::com::secoc::SecOcFvmErrc::kFVNotAvailable);
    for (uint16_t counter {0U}; counter < mAuthenticationBuildCounter; counter++)
    {
        (void)counter;
        if (!freshnessValueResult.HasValue())
        {
            freshnessValueResult = mFvm.GetTxFreshness(mAuthCfg.freshnessValID);

            if (!freshnessValueResult.HasValue())
            {
                if (ara::com::secoc::SecOcFvmErrc::kFVNotAvailable == freshnessValueResult.Error())
                {
                    LOG_WARN << "recoverable error\n";
                    continue;
                }
                LOG_ERROR << "non recoverable error\n";
                return SecOcStatusResult::kSecOcVerificationFailure;
            }
        }

        // Complete FV as per Config -> Currently only multiples of 8 (whole bytes) supported
        ara::core::Vector<uint8_t> completeFv{};
        // coverity[autosar_cpp14_a8_5_2_violation:FALSE] #52378: type auto shall not be initialized with {} AUTOSAR.8.5.3A
        auto relevantFv =
            getCompleteFvAsPerLength(freshnessValueResult.Value(), mAuthCfg.freshnessValueLength);
        if (!relevantFv.HasValue())
        {
            LOG_ERROR << "non recoverable error\n";
            return SecOcStatusResult::kSecOcVerificationFailure;
        }
        #if 0
        completeFv.assign(relevantFv.Value().value.begin(), relevantFv.Value().value.end());
		#else
        //SEM: Changed to insert to avoid compiler warning w.r.t. argument 1 null
        completeFv.insert(completeFv.end(), relevantFv.Value().value.begin(), relevantFv.Value().value.end());
		#endif

        LOG_DEBUG << "freshnessValue\n";
        LOG_DEBUG << util::bytes::ToHex(completeFv.data(), completeFv.size());

        // Generate dataToAuthenticator
        /* DataToAuthenticator = dataid|authentic-pdu|freshness(complete) */
        ara::core::Vector<std::uint8_t> dataToAuthenticator{};
        dataToAuthenticator.emplace_back(
            static_cast<std::uint8_t>((mAuthCfg.dataID >> 8U) & 0xFFU));
        dataToAuthenticator.emplace_back(static_cast<std::uint8_t>(mAuthCfg.dataID & 0xFFU));
        static_cast<void>(dataToAuthenticator.insert(dataToAuthenticator.cend(),
                                                     pAuthenticMsg,
                                                     // coverity[autosar_cpp14_m5_0_15_violation:FALSE] -> False positive, bracket operator is used, not pointer arithmetic
                                                     &pAuthenticMsg[authenticMsgLength]));
        static_cast<void>(dataToAuthenticator.insert(dataToAuthenticator.cend(),
                                                     completeFv.cbegin(),
                                                     completeFv.cend()));

        // Generate Authenticator
        ara::core::Array<std::uint8_t, k_macLengthBytes> Authenticator;
        LOG_DEBUG << "SecOCGenerateMAC\n";
        // coverity[autosar_cpp14_a8_5_2_violation:FALSE] #52378: type auto shall not be initialized with {} AUTOSAR.8.5.3A
        auto macRet = mSecOCMac.SecOCGenerateMAC({dataToAuthenticator}, {Authenticator});
        if (SecOcStatusResult::kSecOcAuthenticationBuildFailure == macRet)
        {
            LOG_ERROR << "Error in MAC calculation: Retrying\n";
            continue;
        }
        else if (SecOcStatusResult::kSecOcVerificationFailure == macRet)
        {
            LOG_ERROR << "Error in MAC calculation is a Non recoverable error: Failed\n";
            break;
        }

        LOG_DEBUG << "createSecuredMsg\n";
        createSecuredMsg(pAuthenticMsg, authenticMsgLength, completeFv, Authenticator);
        return SecOcStatusResult::kSecOcVerificationSuccess;
    }

    LOG_ERROR << "Error by reaching maximum authentication build attempts \n\n";
    return SecOcStatusResult::kSecOcVerificationFailure;
}
} // namespace secoc
} // namespace sec
} // namespace vrte
} // namespace bosch
