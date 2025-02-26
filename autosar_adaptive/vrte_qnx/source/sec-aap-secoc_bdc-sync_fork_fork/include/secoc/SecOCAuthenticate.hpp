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

#ifndef SECOCAUTHENTICATE_HPP_
#define SECOCAUTHENTICATE_HPP_

#include "secoc/SecOCUtils.hpp"
#include <fvm/FVMImpl.hpp>
#include <memory>
#include <mutex>
#include <secoc/SecOC.hpp>
#include <secoc/SecOCMAC.hpp>
#include <string>
#include <thread>
#include <unordered_map>

namespace bosch
{
namespace vrte
{
namespace sec
{
namespace secoc
{
enum class EAuthenticState : uint8_t
{
    kSecOcFreshnessCalc = 0x00U,
    kSecOCMacGeneration = 0x01U
};

/// @brief SecOCAuthenticate
class SecOCAuthenticate
{
private:
    SecOCAuthenticatorCfg mAuthCfg;
    std::uint16_t mAuthenticationBuildCounter = 1U;
    SecOCCryptoCfg mSecOCCryptoCfg = {"", "", ""};
    SecOCMac mSecOCMac;
    ara::com::secoc::FVMImpl mFvm;

    ///	@brief Creation of Secured Msg
    ///	This method creates the secured message by combining the original authentic message
    /// 	and the generated authenticator
    /// 	@param dataID : Data Id of msg
    /// 	@param pAuthenticMsg:Contains the input msg which will be embedded with Authenticator by
    /// SecOC
    /// 	@param authenticMsgLength:Msg length of i/p msg
    /// 	@param FreshnessBuffer : Buffer containing the freshness value
    /// 	@param Authenticator : Buffer containing  Authenticator Data for i/p msg

    void createSecuredMsg(uint8_t* pAuthenticMsg,
                          uint32_t authenticMsgLength,
                          const ara::core::Vector<uint8_t>& freshnessValue,
                          ara::core::Array<uint8_t, k_macLengthBytes>& authenticator) const;
    SecOCUtils m_utils;

public:
    ///	@brief SecOCAuthenticate constructor
    ///	Struct SecOCConfig is a struture which is combination of all the configuration values passed
    /// by COM.
    /// This constructor shall be deprecated in future.
    /// 	@param AuthCfg
    /// 	@param SecOCCryptoCfg
    /// 	@param shared_ptr<ISecOCUtils>
    SecOCAuthenticate(const AuthCfg authCfg, SecOCCryptoCfg cryptoCfg);

    ///	@brief SecOCAuthenticate constructor
    ///	Struct SecOCConfig is a struture which is combination of all the configuration values passed
    /// by COM
    /// 	@param [in] authCfg {Configuration of the SecOC Authenticator}
    /// 	@param [in] authenticationAlgorithm {Algorithm to be used for the cryptographic operations}
    /// 	@param [in] keySlotISpec {InstanceSpecifier of the KeySlot to use}
    SecOCAuthenticate(const AuthCfg authCfg,
                      const ara::core::String& authenticationAlgorithm,
                      const ara::core::InstanceSpecifier& keySlotISpec);

    SecOCAuthenticate(const SecOCAuthenticate&) = delete;
    SecOCAuthenticate& operator=(const SecOCAuthenticate&) = delete;
    SecOCAuthenticate(SecOCAuthenticate&&) = delete;
    SecOCAuthenticate& operator=(SecOCAuthenticate&&) = delete;

    ///	@brief SecOCAuthenticate destrcutor
    virtual ~SecOCAuthenticate() = default;

    ///	@brief The method which handles the entire authentication and returns the status.
    ///
    ///   @details Design Decision 1- The retry logic for FVM recoverable errors will be implemented
    ///   in the SecOC lib.
    ///	Probably it is ok that COM has to wait for some time till the max number has been reached.
    ///	For different SecOC instances, COM can configure different limits.
    ///	This way, COM can configure lower limits for more important messages.
    ///   Design Decision 2 -SecOC has to be implemented thread safe
    ///	Design Decision 3 All SecOC configuration parameters are passed to SecOC by COM.
    ///
    ///	@param[in/out] pAuthenticMsg :Contains the input msg which will be embedded with
    /// Authenticator by SecOC
    ///	@param[in] authenticMsgLength :Msg length of i/p msg
    ///  	@return : Status whether the authentication was successful or not

    SecOcStatusResult SecOCAuthenticateMessage(uint8_t* pAuthenticMsg, uint32_t authenticMsgLength);

    ///	@brief This method is invoked by COM
    ///
    ///	@details Design Decision : COM will provide Authentication Msg pointer large enough so that
    /// complete authenticator with  authentic message can be copied .
    /// 	No further length check will be performed by SecOC.
    ///   @return size of freshness value + authenticator which will be appended at the end of
    ///   secured message

    uint16_t SecOCGetAuthenticationLen();

    ///	@brief This method is the overloaded operator for bool operation
    explicit operator bool() const;
};

} // namespace secoc
} // namespace sec
} // namespace vrte
} // namespace bosch

#endif /*SECOCAUTHENTICATE_HPP_*/
