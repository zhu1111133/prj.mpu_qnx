/// @file SecOCVerify.cpp
/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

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

ara::com::secoc::VerificationStatusResult SecOCVerify::SecOCUpdateOverrideStatus(uint16_t dataId)
{
    mLogger.LogDebug() << "SecOCUpdateOverrideStatus \n";

    ara::com::secoc::VerificationStatusResult retCode =
        ara::com::secoc::VerificationStatusResult::kSecOcVerificationFailure;

    // meaning of  parameter "dataId"?
    if (mSecOCOverrideStatusWithDataId)
    {
        // check if dataId (== dataId) is available, otherwise return error
        auto authCfg = mAuthCfg.find(dataId);

        if (mAuthCfg.end() != authCfg)
        {
            // check if valueId (== dataId) override has ben configured
            auto overrideCfg = mOverrideStatus.find(dataId);

            if (mOverrideStatus.end() != overrideCfg)
            {
                mLogger.LogDebug() << "update the override status for dataId " << dataId << "\n";
                // update the override status for dataId
                switch (mOverrideStatus[dataId].overrideStatus)
                {
                case OverrideStatus::kSecOcOverrideCancel:
                    // nothing to be done
                    retCode = ara::com::secoc::VerificationStatusResult::kSecOcVerificationSuccess;
                    break;

                case OverrideStatus::kSecOcOverrideDropUntilNotice:
                case OverrideStatus::kSecOcOverrideSkipUntilNotice:
                    // do not verify
                    retCode = ara::com::secoc::VerificationStatusResult::kSecOcNoVerification;
                    break;

                case OverrideStatus::kSecOcOverrideDropUntilLimit:
                case OverrideStatus::kSecOcOverrideSkipUntilLimit:
                    // do not verify, update counter
                    retCode = ara::com::secoc::VerificationStatusResult::kSecOcNoVerification;
                    mOverrideStatus[dataId].currentMessagesOverridden++;
                    if (mOverrideStatus[dataId].currentMessagesOverridden >=
                        mOverrideStatus[dataId].numberOfMessagesToOverride)
                    {
                        mOverrideStatus[dataId].overrideStatus =
                            OverrideStatus::kSecOcOverrideCancel;
                        mOverrideStatus[dataId].currentMessagesOverridden = 0U;
                    }
                    break;

                case OverrideStatus::kSecOcOverridePassUntilNotice:
                    // verify, and replace error if verification fails
                    retCode = ara::com::secoc::VerificationStatusResult::
                        kSecOcVerificationFailureOverwritten;
                    break;

                case OverrideStatus::kSecOcOverridePassUntilLimit:
                    // verify, and replace error if verification fails, update counter
                    retCode = ara::com::secoc::VerificationStatusResult::
                        kSecOcVerificationFailureOverwritten;
                    mOverrideStatus[dataId].currentMessagesOverridden++;
                    if (mOverrideStatus[dataId].currentMessagesOverridden >=
                        mOverrideStatus[dataId].numberOfMessagesToOverride)
                    {
                        mOverrideStatus[dataId].overrideStatus =
                            OverrideStatus::kSecOcOverrideCancel;
                        mOverrideStatus[dataId].currentMessagesOverridden = 0U;
                    }
                    break;

                default:
                    // unknown override status, this shouldn't happen
                    retCode = ara::com::secoc::VerificationStatusResult::kSecOcVerificationFailure;
                    break;
                }
            }
            else
            {
                mLogger.LogError() << "cannot override, dataId does not exist " << dataId << "\n";
            }
        }
    }
    else
    {
        // FreshnessValueID
        // TODO: not supported yet. we need to clarify how this works. shall we check every
        // FreshnessValueID set? what if two different DataIDs have the same FreshnessValueID, is
        // this possible at all?
        mLogger.LogError() << "not supported, mSecOCOverrideStatusWithDataId is false\n";
    }
    return retCode;
}

SecOCVerify::SecOCVerify(const VerifyCfg& authCfg,
                         SecOCCryptoCfg& cryptoCfg,
                         bool overrideStatusWithDataId,
                         const std::shared_ptr<ISecOCUtils>& utils):
    mAuthCfg{authCfg.mAuthCfgMap},
    mAuthenticationBuildCounterMax{authCfg.SecOCAuthenticationBuildAttempts},
    mVerificationAttemptCounterMax{authCfg.SecOCAuthenticationVerifyAttempts},
    mSecOCMac{cryptoCfg, utils},
    mSecOCOverrideStatusWithDataId{overrideStatusWithDataId},
    mFvm{},
    mOverrideStatus{},
    m_utils{utils},
    mLogger{logging::SecOCLogger::GetLogger()}
{
    // TODO: handle case that mSecOCOverrideStatusWithDataId is false is not implemented yet
    if (overrideStatusWithDataId)
    {
        for (auto const& x: mAuthCfg)
        {
            mOverrideStatus[x.first] = {OverrideStatus::kSecOcOverrideCancel, 0U, 0U};
        }
    }
    // minimum possible value is 1
    if (authCfg.SecOCAuthenticationBuildAttempts == 0U)
    {
        mLogger.LogDebug()
            << "[SecOCVerify][Constructor] SecOCAuthenticationBuildAttempts should not be 0 "
               ", hence setting to 1 \n";
        mAuthenticationBuildCounterMax = 1U;
    }
    if (authCfg.SecOCAuthenticationVerifyAttempts == 0U)
    {
        mLogger.LogDebug()
            << "[SecOCVerify][Constructor] SecOCAuthenticationVerifyAttempts should not be 0 "
               ", hence setting to 1 \n";
        mVerificationAttemptCounterMax = 1U;
    }
};

ara::com::secoc::VerificationStatusResult
SecOCVerify::SecOCVerifyStatusOverride(uint16_t valueId,
                                       OverrideStatus overrideStatus,
                                       uint8_t numberOfMessagesToOverride)
{
    mLogger.LogDebug() << "SecOCVerifyStatusOverride\n";

    ara::com::secoc::VerificationStatusResult retCode =
        ara::com::secoc::VerificationStatusResult::kSecOcVerificationFailure;

    // meaning of  parameter "valueId"?
    if (mSecOCOverrideStatusWithDataId)
    {
        // check if valueId (== dataId) is available, otherwise return error
        auto authCfg = mAuthCfg.find(valueId);

        if (mAuthCfg.end() != authCfg)
        {
            // update (or add!) the override configuration for valueId
            // TODO: we need to clarify what happens if the customers calls
            // SecOCVerifyStatusOverride, but sets the same state that was previously set. Currently
            // we don't check the previous status, we just overwrite the status and reset the
            // counter
            retCode = ara::com::secoc::VerificationStatusResult::kSecOcVerificationSuccess;
            mLogger.LogDebug() << "set/update override behavior for valueId " << valueId << "\n";
            mOverrideStatus[valueId] = {overrideStatus, 0U, numberOfMessagesToOverride};
        }
        else
        {
            mLogger.LogError() << "mSecOCOverrideStatusWithDataId is true, but  valueId not found"
                               << valueId << "\n";
        }
    }
    else
    {
        // FreshnessValueID
        // TODO: not supported yet. we need to clarify how this works. shall we check every
        // FreshnessValueID set? what if two different DataIDs have the same FreshnessValueID, is
        // this possible at all?
        mLogger.LogError()
            << "mSecOCOverrideStatusWithDataId is false - freshnessValueID to be used\n";
    }
    return retCode;
}

/* Returns the length of authenticator (freshness + mac value) which is present at the end of
 * secured message */
uint16_t SecOCVerify::SecOCGetAuthenticationLen(uint16_t dataID)
{
    return m_utils->authenticationLengthInMsg(mAuthCfg, dataID);
}

auto SecOCVerify::ExtractFreshnessAndAuth(uint16_t dataId,
                                          uint8_t* pSecuredMsg,
                                          uint32_t securedMsgLength)
    -> ara::core::Result<MsgExtraction>
{
    auto authLenInBits = mAuthCfg[dataId].authInfoTxLength;
    auto fvLenInBits = mAuthCfg[dataId].freshnessValueLength;
    if (mAuthCfg[dataId].authInfoTxLength == 0U)
    {
        authLenInBits = k_macLength;
    }
    if (mAuthCfg[dataId].freshnessValueTxLength != 0U)
    {
        fvLenInBits = mAuthCfg[dataId].freshnessValueTxLength;
    }
    auto authLenInBytes = getMinBytesToStoreBits(authLenInBits);
    auto fvLenInBytes = getMinBytesToStoreBits(fvLenInBits);

    ara::com::secoc::FVContainer fvc{};
    fvc.length = fvLenInBits;
    fvc.value.assign(pSecuredMsg + securedMsgLength - authLenInBytes - fvLenInBytes,
                     pSecuredMsg + securedMsgLength - authLenInBytes);

    ara::core::Vector<uint8_t> authenticator;
    authenticator.assign(pSecuredMsg + securedMsgLength - authLenInBytes,
                         pSecuredMsg + securedMsgLength);

    return ara::core::Result<MsgExtraction>::FromValue({fvc, authenticator, authLenInBits});
}

ara::com::secoc::VerificationStatusResult
SecOCVerify::SecOCVerifyMessage(uint16_t dataId, uint8_t* pSecuredMsg, uint32_t securedMsgLength)
{
    mLogger.LogDebug() << "SecOCVerifyMessage\n";
    if (!mSecOCMac)
    {
        mLogger.LogError() << "Error in mSecOCMac object (not properly initialized)\n";
        return ara::com::secoc::VerificationStatusResult::kSecOcVerificationFailure;
    }
    // check valid data id
    if (ara::com::secoc::VerificationStatusResult::kSecOcVerificationSuccess !=
        m_utils->CheckMsgDataId(this->mAuthCfg, dataId))
    {
        mLogger.LogError() << "DataId invalid: " << dataId << "\n";
        ;
        return ara::com::secoc::VerificationStatusResult::kSecOcVerificationFailure;
    }
    auto overrideStatus = SecOCUpdateOverrideStatus(dataId);
    mLogger.LogError() << "SecOCUpdateOverrideStatus overrideStatus = "
                       << unsigned(static_cast<uint8_t>(overrideStatus)) << "\n";
    ;
    if (ara::com::secoc::VerificationStatusResult::kSecOcNoVerification == overrideStatus)
    {
        return overrideStatus;
    }

    auto extract = ExtractFreshnessAndAuth(dataId, pSecuredMsg, securedMsgLength);
    if (!extract.HasValue())
    {
        return ara::com::secoc::VerificationStatusResult::kSecOcVerificationFailure;
    }

    auto fvcTx = extract.Value().fv;
    auto txAuthenticator = extract.Value().auth;
    auto authLenInMsgInBytes = getMinBytesToStoreBits(extract.Value().authLenInBits);

    bool fvmSuccess = false;
    ara::core::Vector<std::uint8_t> completeFV{};
    auto verificationStatus = ara::com::secoc::VerificationStatusResult::kSecOcVerificationFailure;

    // PRS_SECOC_00301 and PRS_SECOC_00302
    std::uint16_t authenticationBuildCounter = 0U;
    std::uint16_t verificationAttemptCounter = 0U;
    while ((authenticationBuildCounter < mAuthenticationBuildCounterMax) &&
           (verificationAttemptCounter < mVerificationAttemptCounterMax))
    {
        if (!fvmSuccess)
        {
            auto rxFvcResult = mFvm.GetRxFreshness(
                mAuthCfg[dataId].freshnessValID,
                fvcTx,
                verificationAttemptCounter); // PRS_SecOc_00305 when executed in next iteration
            if (!rxFvcResult.HasValue())
            {
                if (ara::com::secoc::SecOcFvmErrc::kFVNotAvailable == rxFvcResult.Error())
                {
                    // recoverable
                    if (ara::com::secoc::VerificationStatusResult::
                            kSecOcVerificationFailureOverwritten != overrideStatus)
                    {
                        verificationStatus = ara::com::secoc::VerificationStatusResult::
                            kSecOcAuthenticationBuildFailure;
                    }
                    authenticationBuildCounter++; // PRS_SecOc_00303
                    continue;
                }
                else
                {
                    // non recoverable
                    verificationStatus = ara::com::secoc::VerificationStatusResult::
                        kSecOcFreshnessFailure; // PRS_SECOC_00312
                    mLogger.LogError()
                        << " [SecOCVerify][SecOCVerifyMessage] FVM non recoverable error (no "
                        << "result) \n";
                    authenticationBuildCounter = 0U;
                    verificationAttemptCounter++;
                    continue;
                }
            }

            auto completeFVRes = getCompleteFvAsPerLength(rxFvcResult.Value(),
                                                          mAuthCfg[dataId].freshnessValueLength);
            if (!completeFVRes.HasValue())
            {
                // non recoverable
                verificationStatus =
                    ara::com::secoc::VerificationStatusResult::kSecOcFreshnessFailure;
                mLogger.LogError()
                    << " [SecOCVerify][SecOCVerifyMessage] FVM non recoverable error \n";
                authenticationBuildCounter = 0U;
                verificationAttemptCounter++;
                continue;
            }
            completeFV.assign(completeFVRes.Value().value.begin(),
                              completeFVRes.Value().value.end());
            fvmSuccess = true;
        }

        // verify the message by calculating the MAC using the Secured message
        ara::core::Vector<uint8_t> dataToAuthenticator{};
        dataToAuthenticator.emplace_back(static_cast<std::uint8_t>(((dataId >> 8U) & 0xFFU)));
        dataToAuthenticator.emplace_back(static_cast<std::uint8_t>((dataId & 0xFFU)));
        auto authMsgLength = securedMsgLength -
                             getMinBytesToStoreBits(static_cast<uint16_t>(fvcTx.length)) -
                             authLenInMsgInBytes;
        static_cast<void>(dataToAuthenticator.insert(dataToAuthenticator.end(),
                                                     pSecuredMsg,
                                                     pSecuredMsg + authMsgLength));
        static_cast<void>(dataToAuthenticator.insert(dataToAuthenticator.end(),
                                                     completeFV.begin(),
                                                     completeFV.end()));

        // For MAC Verification Crypto does not define any recoverable error, thus we do not need
        // any retries. see SecOCVerify.hpp Design Decision 3
        verificationStatus =
            mSecOCMac.SecOCVerifyMAC(ara::core::Span<uint8_t>{txAuthenticator},
                                     ara::core::Span<uint8_t>{dataToAuthenticator});
        if (ara::com::secoc::VerificationStatusResult::kSecOcVerificationSuccess ==
            verificationStatus)
        {
            return ara::com::secoc::VerificationStatusResult::kSecOcVerificationSuccess;
        }
        break;
    }

    // Handling in case no successful verification was possible
    mLogger.LogError() << " [SecOCVerify][SecOCVerifyMessage] failure ! \n";
    if (ara::com::secoc::VerificationStatusResult::kSecOcVerificationFailureOverwritten ==
        overrideStatus)
    {
        mLogger.LogError() << " [SecOCVerify][SecOCVerifyMessage] failure overwritten \n";
        return ara::com::secoc::VerificationStatusResult::kSecOcVerificationFailureOverwritten;
    }
    else if (ara::com::secoc::VerificationStatusResult::kSecOcFreshnessFailure ==
             verificationStatus)
    {
        return ara::com::secoc::VerificationStatusResult::kSecOcFreshnessFailure;
    }
    else if (authenticationBuildCounter >= mAuthenticationBuildCounterMax)
    {
        return ara::com::secoc::VerificationStatusResult::kSecOcAuthenticationBuildFailure;
    }
    else if (verificationAttemptCounter >= mVerificationAttemptCounterMax)
    {
        return ara::com::secoc::VerificationStatusResult::kSecOcVerificationFailure;
    }
    else
    {
        return ara::com::secoc::VerificationStatusResult::kSecOcVerificationFailure;
    }
}

SecOCVerify::operator bool() const
{
    bool ret = true;
    // do error checking for configuration
    // first check authentication
    for (auto const& x: this->mAuthCfg)
    {
        // TODO: 16 should be replaced by a digest length, depending on chosen cmac algorithm
        ret = ret && (k_macLength >= x.second.authInfoTxLength);
        ret = ret && (x.second.freshnessValueLength >= x.second.freshnessValueTxLength);
        ret = ret && (k_freshnessLength >= x.second.freshnessValueLength);

        // TODO: clarify how to deal with mSecOCOverrideStatusWithDataId false
        ret = ret && mSecOCOverrideStatusWithDataId;

        // Current Limitations
        ret = ret && ((x.second.authInfoTxLength % 8U) == 0U);
        ret = ret && ((x.second.freshnessValueLength % 8U) == 0U);
        ret = ret && ((x.second.freshnessValueTxLength % 8U) == 0U);
    }

    // then check crypto config (use boolean operator)
    ret = ret && (this->mSecOCMac);

    return ret;
}

} // namespace secoc
} // namespace sec
} // namespace vrte
} // namespace bosch
