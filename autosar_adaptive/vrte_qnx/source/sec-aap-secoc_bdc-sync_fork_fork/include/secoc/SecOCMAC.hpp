/// @file SecOCMAC.hpp
/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#ifndef INCLUDE_SECOC_SECOCMAC
#define INCLUDE_SECOC_SECOCMAC

#include "ara/crypto/common/entry_point.h"
#include "secoc/ISecOCMAC.hpp"
#include "secoc/SecOCUtils.hpp"
#include <memory>
#include <secoc/SecOC.hpp>
#include <string>
///	@brief secoc

namespace bosch
{
namespace vrte
{
namespace sec
{
namespace secoc
{
///	@brief SecOCMac class manages the generation and verification of CMAC
class SecOCMac : public ISecOCMac
{
private:
    SecOCCryptoCfg mSecocCryptoCfg;
    ara::crypto::cryp::SymmetricKey::Uptrc mSymKey;
    ara::crypto::cryp::MessageAuthnCodeCtx::Uptr mMessageAuthnCtx;
    ara::crypto::keys::KeySlot::Uptr mKeySlot;

public:
    ///	@brief SecOCMac constructor
    SecOCMac(SecOCCryptoCfg& secocCryptoCfg);
    SecOCMac(const SecOCMac&) = delete;
    SecOCMac(SecOCMac&&) = delete;
    SecOCMac& operator=(const SecOCMac&) = delete;
    SecOCMac& operator=(SecOCMac&&) = delete;
    ~SecOCMac() override = default;

    ///	@brief Method to generate MAC using crypto MAC interface
    ///
    ///	@details Design Decision -1  One SecOC instance has to provide  1 key slot mapped to n
    /// DataID's  and n
    /// FreshnessValueID's . 	This usecase will be further clarified with ARA::COM 	Design
    /// Decision -2 Interface used for MAC value generation/verification is synchronous.
    ///
    ///	@param[in] authenticMsg:Contains the input msg which will be embedded with Authenticator by
    /// SecOC
    ///	@param[in] securedMsg : Final msg containing Auth msg + Authenticator
    ///	@return SecOcStatusResult : Returns  Verification Status

    SecOcStatusResult SecOCGenerateMAC(ara::core::Span<uint8_t> authenticMsg,
                                       ara::core::Span<uint8_t> securedMsg) override;

    ///	@brief Method to verify the generated MAC
    ///
    ///	@details Design Decision -1  One SecOC instance has to provide  1 key slot mapped to n
    /// DataID's  and n
    /// FreshnessValueID's . 	This usecase will be further clarified with ARA::COM
    ///	Design Decision -2 Interface used for MAC value generation/verification is synchronous.
    ///
    ///	@param[in] pAuthExpected : Expected data as per configuration
    ///	@param[in]pDataToAuthenticator :Contains the input msg which will be embedded with
    /// Authenticator by SecOC
    ///	@return  Status of verification: Returns  Verification Status

    SecOcStatusResult SecOCVerifyMAC(ara::core::Span<uint8_t> pAuthExpected,
                                     ara::core::Span<uint8_t> pDataToAuthenticator) override;

    ///	@brief This method is the overloaded operator for bool operation
    explicit operator bool() const override;
};

} // namespace secoc
} // namespace sec
} // namespace vrte
} // namespace bosch

#endif /*INCLUDE_SECOC_SECOCMAC*/
