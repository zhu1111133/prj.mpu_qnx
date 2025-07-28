/// @file SecOCAuthenticate.cpp
/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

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

SecOCAuthenticate::SecOCAuthenticate(const AuthCfg& authCfg,
                                     SecOCCryptoCfg& cryptoCfg,
                                     const std::shared_ptr<ISecOCUtils>& utils):
    mAuthCfg{authCfg.mAuthCfgMap},
    mAuthenticationBuildCounter{authCfg.SecOCAuthenticationBuildAttempts},
    mSecOCMac{cryptoCfg, utils},
    mFvm{},
    m_utils{utils},
    mLogger{logging::SecOCLogger::GetLogger()}
{
    mLogger.LogDebug() << "SecOCAuthenticate Constructor Called....\n";
    if (authCfg.SecOCAuthenticationBuildAttempts == 0U)
    {
        mLogger.LogError()
            << "Authentication build counter should not be 0, hence setting it to 1\n";
        mAuthenticationBuildCounter = 1U;
    }
}

SecOCAuthenticate::operator bool() const
{
    bool ret = true;
    // do error checking for configuration
    // first check authentication
    for (auto const& x: this->mAuthCfg)
    {
        // k_macLength: 16 should be replaced by a digest length, depending on cmac algorithm chosen
        ret = ret && (k_macLength >= x.second.authInfoTxLength);
        ret = ret && (x.second.freshnessValueLength >= x.second.freshnessValueTxLength);
        ret = ret && (k_freshnessLength >= x.second.freshnessValueLength);

        // Current Limitations
        ret = ret && ((x.second.authInfoTxLength % 8U) == 0U);
        ret = ret && ((x.second.freshnessValueLength % 8U) == 0U);
        ret = ret && ((x.second.freshnessValueTxLength % 8U) == 0U);
    }

    // then check crypto config (use boolean operator)
    ret = ret && (this->mSecOCMac);

    return ret;
}

/* Frame the final response with given authentic data , freshness value and authenticator */
void SecOCAuthenticate::createSecuredMsg(uint16_t dataID,
                                         uint8_t* pAuthenticMsg,
                                         uint32_t authenticMsgLength,
                                         const ara::core::Vector<uint8_t>& freshnessValue,
                                         ara::core::Array<uint8_t, k_macLengthBytes>& authenticator)
{
    // TODO: Currently we limit truncAuth and complete FV to multiples of 8. Thus only full bytes
    // are copied.
    auto authLenInBits = mAuthCfg[dataID].authInfoTxLength;
    auto fvLenInBits = mAuthCfg[dataID].freshnessValueLength;
    if (mAuthCfg[dataID].authInfoTxLength == 0U)
    {
        authLenInBits = k_macLength;
    }
    if (mAuthCfg[dataID].freshnessValueTxLength != 0U)
    {
        fvLenInBits = mAuthCfg[dataID].freshnessValueTxLength;
    }

    auto authLenInBytes = getMinBytesToStoreBits(authLenInBits);
    auto fvLenInBytes = getMinBytesToStoreBits(fvLenInBits);

    /* secured packet = authentic-pdu | freshness(truncated/optional) | authenticator (truncated) */
    static_cast<void>(std::copy(freshnessValue.end() - static_cast<ssize_t>(fvLenInBytes),
                                freshnessValue.end(),
                                pAuthenticMsg + authenticMsgLength));

    static_cast<void>(std::copy(authenticator.begin(),
                                authenticator.begin() + authLenInBytes,
                                pAuthenticMsg + authenticMsgLength + fvLenInBytes));
}

/* Returns the length of freshness value + authenticator which will be added by SecOC at the end of
 * authentic message */
uint16_t SecOCAuthenticate::SecOCGetAuthenticationLen(uint16_t dataID)
{
    return m_utils->authenticationLengthInMsg(mAuthCfg, dataID);
}

/* Invoked by COM to form a secured message from given authentic message
    @param[in]  pAuthenticMsg         Pointer to authentic message(Buffer large enough to
   accommodate the entire secured message)
    @param[in] authenticMsgLength     Length of the authentic message
    @param[in] dataID                 dataId of the authentic message */
ara::com::secoc::VerificationStatusResult
SecOCAuthenticate::SecOCAuthenticateMessage(uint8_t* pAuthenticMsg,
                                            uint32_t authenticMsgLength,
                                            uint16_t dataID)
{
    // If not setup correctly, we cannot perform any MAC operation
    if (!mSecOCMac)
    {
        mLogger.LogError() << "Error in mSecOCMac object (not properly initialized)\n";
        return ara::com::secoc::VerificationStatusResult::kSecOcVerificationFailure;
    }

    // Check whether the buffer given is valid and there is atleast one byte of authentic data to be
    // secured
    if ((pAuthenticMsg == nullptr) || (authenticMsgLength == 0U))
    {
        mLogger.LogError() << "Invalid Buffer passed\n";
        return ara::com::secoc::VerificationStatusResult::kSecOcVerificationFailure;
    }

    // check whether the dataID passed is a valid one
    auto checkDataIdResult = m_utils->CheckMsgDataId(mAuthCfg, dataID);
    if (ara::com::secoc::VerificationStatusResult::kSecOcVerificationSuccess != checkDataIdResult)
    {
        mLogger.LogError() << "Data ID error\n";
        return ara::com::secoc::VerificationStatusResult::kSecOcVerificationFailure;
    }

    auto freshnessValueResult =
        ara::core::Result<ara::com::secoc::FVContainer, ara::com::secoc::SecOcFvmErrc>::FromError(
            ara::com::secoc::SecOcFvmErrc::kFVNotAvailable);
    for (uint16_t counter = 0U; counter < mAuthenticationBuildCounter; counter++)
    {
        if (!freshnessValueResult.HasValue())
        {
            freshnessValueResult = mFvm.GetTxFreshness(mAuthCfg[dataID].freshnessValID);

            if (!freshnessValueResult.HasValue())
            {
                if (ara::com::secoc::SecOcFvmErrc::kFVNotAvailable == freshnessValueResult.Error())
                {
                    mLogger.LogWarn() << "recoverable error\n";
                    continue;
                }
                mLogger.LogError() << "non recoverable error\n";
                return ara::com::secoc::VerificationStatusResult::kSecOcVerificationFailure;
            }
        }

        // Complete FV as per Config -> Currently only multiples of 8 (whole bytes) supported
        ara::core::Vector<uint8_t> completeFv{};
        auto relevantFv = getCompleteFvAsPerLength(freshnessValueResult.Value(),
                                                   mAuthCfg[dataID].freshnessValueLength);
        if (!relevantFv.HasValue())
        {
            mLogger.LogError() << "non recoverable error\n";
            return ara::com::secoc::VerificationStatusResult::kSecOcVerificationFailure;
        }
        completeFv.assign(relevantFv.Value().value.begin(), relevantFv.Value().value.end());

        mLogger.LogDebug() << "freshnessValue\n";
        for (const auto& val: completeFv)
        {
            mLogger.LogDebug() << ara::log::HexFormat(static_cast<unsigned int>(val));
        }
        mLogger.LogDebug() << "\n";

        // Generate dataToAuthenticator
        /* DataToAuthenticator = dataid|authentic-pdu|freshness(complete) */
        ara::core::Vector<std::uint8_t> dataToAuthenticator{};
        dataToAuthenticator.emplace_back(static_cast<std::uint8_t>((dataID >> 8U) & 0xFFU));
        dataToAuthenticator.emplace_back(static_cast<std::uint8_t>(dataID & 0xFFU));
        static_cast<void>(dataToAuthenticator.insert(dataToAuthenticator.end(),
                                                     pAuthenticMsg,
                                                     pAuthenticMsg + authenticMsgLength));
        static_cast<void>(dataToAuthenticator.insert(dataToAuthenticator.end(),
                                                     completeFv.begin(),
                                                     completeFv.end()));

        // Generate Authenticator
        ara::core::Array<std::uint8_t, k_macLengthBytes> Authenticator;
        mLogger.LogDebug() << "SecOCGenerateMAC\n";
        auto macRet = mSecOCMac.SecOCGenerateMAC({dataToAuthenticator}, {Authenticator});
        if (ara::com::secoc::VerificationStatusResult::kSecOcAuthenticationBuildFailure == macRet)
        {
            mLogger.LogError() << "Error in MAC calculation: Retrying\n";
            continue;
        }

        mLogger.LogDebug() << "createSecuredMsg\n";
        createSecuredMsg(dataID, pAuthenticMsg, authenticMsgLength, completeFv, Authenticator);
        return ara::com::secoc::VerificationStatusResult::kSecOcVerificationSuccess;
    }

    mLogger.LogError() << "Error by reaching maximum authentication build attempts \n\n";
    return ara::com::secoc::VerificationStatusResult::kSecOcVerificationFailure;
}
} // namespace secoc
} // namespace sec
} // namespace vrte
} // namespace bosch
