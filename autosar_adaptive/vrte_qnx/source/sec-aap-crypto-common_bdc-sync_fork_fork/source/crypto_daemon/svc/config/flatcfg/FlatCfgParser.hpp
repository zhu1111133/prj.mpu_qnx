#ifndef FLATCFGPARSER_HPP
#define FLATCFGPARSER_HPP

//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      FlatCfgParser.hpp
/// @brief     Definition of FlatCfgParser
/// @copyright Robert Bosch GmbH  2018
/// @author

#include <unordered_map>

#include "../IKeyManagerConfig.hpp" // FIXME: do NOT use relative path
#include "ara/core/instance_specifier.h"
#include "ara/core/map.h"
#include "ara/core/result.h"
#include "config/CertConfigurationType.hpp"

#include "crypto_flatcfg_generated.h"

namespace svc
{
namespace crypto
{
namespace config
{
enum class FlatCfgParsingStatus
{
    kParseSuccess = 0,
    kEmptyConfig = 1,
    kNoModuleInstantiation = 2,
    kNoProvider = 3,
    kNoKeySlots = 4,
    kNoCertSlots = 5
};

///	@brief Flatcfg parser class , has methods to parse flatcfg and return data structure
/// This makes use of flatcfg parser library which is based on google flatbuffers
class FlatCfgParser
{
public:

    static FlatCfgParser& GetInstance();

    using CryptoProviderHandleType = ara::crypto::ipc::crypto_providers::CryptoProviderId;

    using KeySlotConfigurationType = struct
    {
        ara::core::InstanceSpecifier KeySlotInstanceSpecifier;
        ara::crypto::keys::KeySlotPrototypeProps PrototypeProps;
        ksp::KeyDeploymentProperties DeploymentProps;
        CryptoProviderHandleType AssociatedCryptoProvider;
        uid_t rw_uid;
        ara::core::Vector<uid_t> ro_uids;
    };

    using CryptoProviderConfiguration = struct
    {
        ara::crypto::ipc::crypto_providers::CryptoProviderId providerId;
        ara::core::Map<ara::core::InstanceSpecifier, std::string> mappedInstanceSpecifiers;
    };
    ///	@brief Method to parse flatcfg
    ///
    /// @details Design Decision 1 - Handling of missing or incorrectly configured parameters in
    /// flatcfg :
    ///                              1.1: Missing mandatory parameters without which cryptographic
    ///                              functionality cannot be suported result in non tolerable errors
    ///                              and hence error shall be returned by the flatcfg parser. crypto
    ///                              daemon will have to halt / terminate gracefully in such cases
    ///                              No cryptographic operations can be supported without having
    ///                              CryptoModuleInstantiation and at least one CryptoProvider
    ///                              configured. CryptoModuleInstantiation and CryptoProvider are
    ///                              considered mandatory
    ///                              1.2: Missing Keyslots : ara::crypto stack
    ///                              supports cryptograhic operations without keys e.g RNG Hence,
    ///                              Keyslot not considered as mandatory parameter. Error will not
    ///                              be returned if no keyslots are configured.
    ///                              1.3: Missing / incorrectly configured configuration elements
    ///                              for a keyslot : Keyslots are not mandatory,
    ///                               However , if some parameters like deployment type, Object type
    ///                               are missing / incorrect then such keyslot becomes practically
    ///                               useless. in such cases , keyslots with incorrect parameters
    ///                               are discarded , some attributes like allowcate shadow copy may
    ///                               be considered with a default value in the future.
    ///
    ///	@param[in] path : path of the flatcfg bin file
    ///	@param[out] keySlotConfiguration : configuration map
    ///	@return  ara::core::Result<void> : result of the parse operation , no value but some errors
    /// ara::crypto::CryptoErrc::kEmptyContainer in case of empty / insufficient configuration
    /// elements

    ara::core::Result<void>
    Parse(std::string path,
          ara::core::Map<ksp::KeySlotId, KeySlotConfigurationType>& keySlotConfiguration,
          ara::core::Map<std::string,FlatCfgParser::CryptoProviderConfiguration>& cryptoProviderConfiguration,
          ara::core::Map<ara::core::InstanceSpecifier, ksp::KeySlotId>& ispecToKeySlotIdMap);

    /**
     * @brief Method to retrieve and insert Cert slot configurations from a local configuration map into 
     *          the provided configration map.
     *
     * This function inserts the configuration information from a local map (`pcertSlotConfiguration`) into
     * the provided configuration map(`mCertSlotConfig`).
     * After the insertion, the local map (`pcertSlotConfiguration`) is cleared.
     *
     * @param[in,out] mCertSlotConfig : The function modifies this map to include the configurations from the
     *                                  the local configuration map.
    */
    ara::core::Result<void> GetCertSlotConfiguration(
        ara::core::Map<certstore::CertSlotId, config::CertConfigurationType::CertSlotConfiguration>& mCertSlotConfig);

private:

    /* RULECHECKER_comment(8, 1, check_min_instructions,
    "check_min_instructions is not a required rule in PWI. Empty constructor and destructor should\
    not be considered as a rule violation anyway", false) */
    // clang-format off
    /* RULECHECKER_comment(2, 1, check_incomplete_data_member_construction, "The default constructor member initialization is not required.", false) */
    // clang-format on
    FlatCfgParser() = default;
    ~FlatCfgParser() = default;

    FlatCfgParser(const FlatCfgParser&) = delete;
    FlatCfgParser& operator=(const FlatCfgParser&) = delete;
    FlatCfgParser(FlatCfgParser&&) = delete;
    FlatCfgParser& operator=(FlatCfgParser&&) = delete;

    // FlatCFG
    const std::unordered_map<std::string, ksp::KeyDeploymentType> kDeploymentConversionMap = {
        {"HWKeyFile", ksp::KeyDeploymentType::HARDWARE},
        {"SWKeyFile", ksp::KeyDeploymentType::FILESYSTEM},
        {"MemKeyFile", ksp::KeyDeploymentType::MEMORY},
        {"CustomKeyFile1", ksp::KeyDeploymentType::CUSTOM1},
        {"CustomKeyFile2", ksp::KeyDeploymentType::CUSTOM2}};

    ///	@brief Method to parse flatcfg , all data required for key config
    ///
    ///	@details this is a private function , to parse based on flatcfg buffer
    ///	@param[in]  buffer : pointer to flat buffer
    ///	@param[out] keySlotConfiguration : keyslot configuration map
    ///	@return  status of the parse enum

    FlatCfgParsingStatus parseCryptoAllData(
        const CRYPTOFlatBuffer::CRYPTOEcuCfg* buffer,
        ara::core::Map<ksp::KeySlotId, KeySlotConfigurationType>& keySlotConfiguration,
        ara::core::Map<std::string, FlatCfgParser::CryptoProviderConfiguration>& cryptoProviderConfiguration,
        ara::core::Map<ara::core::InstanceSpecifier, ksp::KeySlotId>& ispecToKeySlotIdMap);

    ///	@brief Method to parse Module instantiation part of crypto configuration
    ///
    ///	@details this is a private function , to parse based on flatcfg buffer
    ///	@param[in]  buffer : pointer to flat buffer
    ///	@param[out] keySlotConfiguration : keyslot configuration map
    ///	@return  status of the parse enum
    FlatCfgParsingStatus parseModuleInstantiation(
        const CRYPTOFlatBuffer::CRYPTOEcuCfg* buffer,
        ara::core::Map<ksp::KeySlotId, KeySlotConfigurationType>& keySlotConfiguration,
        ara::core::Map<std::string,FlatCfgParser::CryptoProviderConfiguration>& cryptoProviderConfiguration,
        ara::core::Map<ara::core::InstanceSpecifier, ksp::KeySlotId>& ispecToKeySlotIdMap);

    ///	@brief Method to parse providers in flatcfg
    ///
    ///	@details this is a private function , to parse based on flatcfg buffer
    ///	@param[in]  buffer : pointer to flat buffer
    ///	@param[out] keySlotConfiguration : keyslot configuration map
    ///	@return  status of the parse enum
    FlatCfgParsingStatus parseProviders(
        const CRYPTOFlatBuffer::CRYPTOEcuCfg* buffer,
        ara::core::Map<ksp::KeySlotId, KeySlotConfigurationType>& keySlotConfiguration,
        ara::core::Map<std::string,FlatCfgParser::CryptoProviderConfiguration>& cryptoProviderConfiguration,
        ara::core::Map<ara::core::InstanceSpecifier, ksp::KeySlotId>& ispecToKeySlotIdMap);

    ///	@brief Method to parse keyslots in flatcfg
    ///
    ///	@details this is a private function , to parse based on flatcfg buffer
    ///	@param[in]  buffer : pointer to flat buffer
    ///	@param[out] keySlotConfiguration : keyslot configuration map
    ///	@return  status of the parse enum
    FlatCfgParsingStatus parseKeySlots(
        const CRYPTOFlatBuffer::CRYPTOEcuCfg* buffer,
        ara::core::Map<ksp::KeySlotId, KeySlotConfigurationType>& keySlotConfiguration,
        ara::core::Map<std::string,FlatCfgParser::CryptoProviderConfiguration>& cryptoProviderConfiguration,
        ara::core::Map<ara::core::InstanceSpecifier, ksp::KeySlotId>& ispecToKeySlotIdMap);

    ///	@brief Method to convert iref key to instance specifier
    ///
    ///	@details
    ///	@param[in] irefkey : iref key
    ///	@return  instance specifier in correct format

    ///	@brief Method to parse Certificate in flatcfg
    ///
    ///	@details this is a private function , to parse based on flatcfg buffer
    ///	@param[in]  buffer : pointer to flat buffer
    ///	@return  status of the parse enum
    FlatCfgParsingStatus parseCryptoCertificate(
        const CRYPTOFlatBuffer::CRYPTOEcuCfg* buffer,
        ara::core::Map<std::string,FlatCfgParser::CryptoProviderConfiguration>& cryptoProviderConfiguration);

    ///	@brief Method to convert iref to instance specifier
    ///
    ///	@details
    ///	@param[in] iref : iref (for Key, Cert and crypto provider)
    ///	@return  instance specifier in correct format
    static ara::core::InstanceSpecifier getInstanceSpecifierFromIref(std::string& iref);

    // to reduce number of extended SCA warnings
    template<typename T>
    bool isNull(const T& anytype)
    {
        return !anytype;
    }

    ara::core::Map<certstore::CertSlotId, config::CertConfigurationType::CertSlotConfiguration> pcertSlotConfiguration;

    // Map to store the keyslot AR Path to keyslot id mapping
    ara::core::Map<std::string, ksp::KeySlotId> pKeySlotARPathToIdMap;
    // keyslot id computed on Parsing the flatcfg
    ksp::KeySlotId pKeySlotIdCounter{0};

    ara::core::Map<std::string, ara::crypto::AllowedUsageFlags> mallowedKeyslotUsageFlags{
        {"ALLOW-KEY-IMPORTING", ara::crypto::kAllowKeyImporting},
        {"ALLOW-DATA-ENCRYPTION", ara::crypto::kAllowDataEncryption},
        {"ALLOW-DERIVED-VERIFICATION", ara::crypto::kAllowDerivedVerification},
        {"ALLOW-DERIVED-DATA-DECRYPTION", ara::crypto::kAllowDerivedDataEncryption},
        {"ALLOW-SIGNATURE", ara::crypto::kAllowSignature},
        {"ALLOW-DERIVED-DIVERSIFY", ara::crypto::kAllowDerivedKeyDiversify},
        {"ALLOW-DERIVED-DRNG-INIT", ara::crypto::kAllowDerivedRngInit},
        {"ALLOW-DRNG-INIT", ara::crypto::kAllowRngInit},
        {"ALLOW-EXACT-MODE-ONLY", ara::crypto::kAllowExactModeOnly},
        {"ALLOW-DERIVED-KEY-IMPORTING", ara::crypto::kAllowDerivedKeyImporting},
        {"ALLOW-KDF-MATERIAL", ara::crypto::kAllowKdfMaterial},
        {"ALLOW-DERIVED-DATA-ENCRYPTION", ara::crypto::kAllowDerivedDataEncryption},
        {"ALLOW-DERIVED-SIGNATURE", ara::crypto::kAllowDerivedSignature},
        {"ALLOW-KEY-DIVERSIFY", ara::crypto::kAllowKeyDiversify},
        {"ALLOW-DERIVED-KDF-MATERIAL", ara::crypto::kAllowDerivedKdfMaterial},
        {"ALLOW-DERIVED-EXACT-MODE-ONLY", ara::crypto::kAllowDerivedExactModeOnly},
        {"ALLOW-DATA-DECRYPTION", ara::crypto::kAllowDataDecryption},
        {"ALLOW-VERIFICATION", ara::crypto::kAllowVerification},
        {"ALLOW-KEY-AGREEMENT", ara::crypto::kAllowKeyAgreement},
        {"ALLOW-KEY-EXPORTING", ara::crypto::kAllowKeyExporting},
        {"ALLOW-DERIVED-KEY-EXPORTING", ara::crypto::kAllowDerivedKeyExporting}};
};

} // namespace config
} // namespace crypto
} // namespace svc

#endif /* ECUCFGKEYMANAGERCONFIG_HPP */
