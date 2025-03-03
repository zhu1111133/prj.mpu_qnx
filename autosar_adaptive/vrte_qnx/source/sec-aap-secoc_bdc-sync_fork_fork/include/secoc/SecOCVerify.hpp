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

#ifndef SECOCVERIFY_HPP_
#define SECOCVERIFY_HPP_

#include "ara/core/instance_specifier.h"
#include "ara/core/string.h"
#include "secoc/SecOCUtils.hpp"
#include <fvm/FVMImpl.hpp>
#include <memory>
#include <mutex>
#include <secoc/SecOC.hpp>
#include <secoc/SecOCMAC.hpp>
#include <string>
#include <unordered_map>
#include <vector>

namespace bosch
{
namespace vrte
{
namespace sec
{
namespace secoc
{

///	@brief SecOC Verify class
class SecOCVerify
{
private:
    SecOCAuthenticatorCfg mVerifyCfg;
    std::uint16_t mAuthenticationBuildCounterMax;
    std::uint16_t mVerificationAttemptCounterMax;
    SecOCMac mSecOCMac;
    ara::com::secoc::FVMImpl mFvm;

    /// @brief Structure to hold elements extracted from a message received by SecOC
    struct MsgExtraction
    {
        ara::com::secoc::FVContainer fv;      ///< Extraced FV as FVContainer
        ara::core::Vector<std::uint8_t> auth; ///< Extraced Authenticator
        std::uint16_t authLenInBits;          ///< Length in Bits of the extraced Authenticator
    };

    /// @brief Extract and separate the FreshnessValue and the Authenticator from a message
    ///
    /// @param[in] dataId : Data Id of msg
    /// @param[in] pSecuredMsg : Pointer to the received msg
    /// @param[in] securedMsgLength : Length of the received msg
    ara::core::Result<MsgExtraction> ExtractFreshnessAndAuth(uint8_t* pSecuredMsg,
                                                             uint32_t securedMsgLength) const;

    SecOCUtils m_utils;

public:
    ///	@brief Constructor
    ///	Struct SecOCConfig is a structure which is combination of all the configuration values
    /// passed by COM
    /// This constructor shall be deprecated in future.
    SecOCVerify(const VerifyCfg authCfg, SecOCCryptoCfg cryptoCfg);

    ///	@brief SecOCVerify constructor
    ///	Struct SecOCConfig is a struture which is combination of all the configuration values passed
    /// by COM
    /// 	@param [in] authCfg {Configuration of the SecOC Authenticator for Verification}
    /// 	@param [in] verificationAlgorithm {Algorithm to be used for the crypto operations}
    /// 	@param [in] keySlotISpec {InstanceSpecifier of the KeySlot to use}
    SecOCVerify(const VerifyCfg authCfg,
                const ara::core::String& verificationAlgorithm,
                const ara::core::InstanceSpecifier& keySlotISpec);

    SecOCVerify(const SecOCVerify&) = delete;
    SecOCVerify& operator=(const SecOCVerify&) = delete;
    SecOCVerify(SecOCVerify&&) = delete;
    SecOCVerify& operator=(SecOCVerify&&) = delete;

    ///	@brief The method which is to be called by COM to verify the secured message and returns the
    /// status
    ///
    ///   @details Design Decision 1- The retry logic for FVM recoverable errors will be implemented
    ///   in the SecOC lib.
    ///	Probably it is ok that COM has to wait for some time till the max number has been reached.
    ///	For different SecOC instances, COM can configure different limits.
    ///	This way, COM can configure lower limits for more important messages.
    /// Design Decision 2 - SecOC has to be implemented thread safe
    /// Design Decision 3 - This is applicable for requirements in PRS_SECOC_00306
    /// Regarding the Recoverable errors from crypto stack which are used in retry logic,
    /// None of the errors listed as in R21-11 in ara::crypto stack are recoverable.
    /// Hence this perticular case is not handled in the code yet, but can be extended in the future
    /// Design Decision 4 - When kSecOcOverridePassUntilNotice/Limit is set, this is not during
    /// a normal use case, This is most probably a development use case when User is explicitly
    /// requesting to bypass SecOC Authentication result.In this case, there is no need to attempt
    /// Overriding, and keeping the user waiting for apparent no reason. Hence the expectation is
    /// not to retry upon failure as there is no  interest in the result of the verification
    /// operation
    ///	@param[in]pSecuredMsg Input buffer containing the secured message to be verified
    ///	@return  Status whether the verification was successful or not

    SecOcStatusResult SecOCVerifyMessage(uint8_t* pSecuredMsg, uint32_t securedMsgLength);

    /* RULECHECKER_comment(3, 1, check_min_instructions,
    "check_min_instructions is not a required rule in PWI. Empty destructor should not be  \
    considered as a rule violation anyway", false) */
    virtual ~SecOCVerify() = default;

    ///	@brief This method is invoked by COM
    ///
    ///	@details Design decision :During verification COM needs to know the size of
    /// authenticator(security tag) . 	SecOC to provide an API for this.
    ///   @return Returns the size of freshness value + authenticator which will be appended at the
    ///   end of secured message
    uint16_t SecOCGetAuthenticationLen();

    ///	@brief This method is the overloaded operator for bool operation
    explicit operator bool() const;
};

} // namespace secoc
} // namespace sec
} // namespace vrte
} // namespace bosch

#endif /*SECOCVERIFY_HPP_*/
