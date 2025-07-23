//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2022 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include "FlatCfgParser.hpp"

#include "CryptoLog.hpp"
#include "ara/crypto/common/crypto_error_domain.h"

// FlatCfg header - always needed
#include "flatcfg/flatcfg.h"

namespace svc
{
namespace crypto
{
namespace config
{

FlatCfgParser& FlatCfgParser::GetInstance()
{
    // clang-format off
    // RULECHECKER_comment(2, 1, check_static_object_dynamic_initialization, "singleton implemented with construct on first use idiom, init/deinit order problems not possible", true)
    // clang-format on
    static FlatCfgParser instance{};
    return instance;
}

ara::core::Result<void> FlatCfgParser::Parse(
    std::string path,
    ara::core::Map<ksp::KeySlotId, KeySlotConfigurationType>& keySlotConfiguration,
    ara::core::Map<std::string,FlatCfgParser::CryptoProviderConfiguration>& cryptoProviderConfiguration,
    ara::core::Map<ara::core::InstanceSpecifier, ksp::KeySlotId>& mIspecToKeySlotIdMap)
{
    /// Before parsing flattbuffer bin file clear local Cert Slot configurations.
    pcertSlotConfiguration.clear();

    // Before parsing flattbuffer bin file clear local KeySlotARPath to KeySlotId Mapping and
    // set pKeySlotIdCounter to 1
    pKeySlotARPathToIdMap.clear();
    pKeySlotIdCounter = 1;

    LOG_INFO << "~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~";
    LOG_INFO << " flatcfg Crypto : Loading and using a flatbuffer configuration ";
    LOG_INFO << "~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~";

    // Set environment variable that contains the path to the configuration files
    // This might be done by ExM
    // This example assumes that either the ENV-VAR is already set,
    // or that the files are located where install puts them (for easier use)

    const char* configPathEnv = getenv("ECUCFG_ENV_VAR_ROOTFOLDER");
    if (configPathEnv == nullptr)
    {
        // coverity[autosar_cpp14_m0_3_2_violation] GetPrimitiveId doesn't generates error information
        static_cast<int>(setenv("ECUCFG_ENV_VAR_ROOTFOLDER", path.c_str(), 1));
    }
    // coverity[cert_err33_c_violation] the string handling and comparison are robust and do not lead to any undefined behavior.
    LOG_INFO << "Getting configurations from  "<< getenv("ECUCFG_ENV_VAR_ROOTFOLDER");

    // Create a flatcfg for the function cluster crypto
    flatcfg::FlatCfg myFlatCfg(flatbuffers::vrte::CRYPTO{});

    // Get the list of SWClusters that are available for the function cluster
    ara::core::Result<ara::core::Vector<ara::core::String>> listSwClusters =
        myFlatCfg.getSwClusterList();

    // Check that the operation was successful
    if (!listSwClusters)
    {
        /* Design decision:
         * This path reached if the flatbuffer binary file is not found or is invalid/incomplete.
         * Currently, the flatbuffer contains KeySlot configuration.
         * Parts of Crypto stack can work without keyslots e.g. volatile container, keyless algs etc
         * So, failing to load the configuration, shall not be treated as error.
         * The decision shall be revisited when we have more elements in configuration. e.g.
         * crypto provider.
         */
        LOG_ERROR << 
            "Getting the list of SW Clusters failed with error: " << listSwClusters.Error().Message().data() << "\n" << 
            // coverity[cert_err33_c_violation] the string handling and comparison are robust and do not lead to any undefined behavior.
            "Please place a valid flatbuffer file in the location: " << getenv("ECUCFG_ENV_VAR_ROOTFOLDER");
        return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kEmptyContainer);
    }

    // Check that there is at least one SWCluster available
    if (listSwClusters.Value().empty())
    {
        LOG_ERROR << "No SW Cluster found - aborting";
        return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kEmptyContainer);
    }

    // Default FlatCfg Parsing Status value indicating success
    auto status = ara::core::Result<void>::FromValue();

    // Now some magic has to happen:
    // The application has to select the desired SWCluster.
    // ----
    // Here this is done simply by selecting the first one :)
    for (ara::core::String swClusterToLoad: listSwClusters.Value())
    {
        // ara::core::String swClusterToLoad = listSwClusters.Value()[0];

        LOG_INFO << "Software Cluster Name is " << swClusterToLoad.c_str();

        // Load the configuration for the selected SWCluster
        ara::core::Result<std::shared_ptr<void>> configResult = myFlatCfg.load(swClusterToLoad);

        // Check that the loading was successful
        if (false == configResult.HasValue())
        {
            LOG_ERROR << "Loading the configuration failed with error: " <<
                       configResult.Error().Message().data();
            return ara::core::Result<void>::FromError(configResult.Error());
        }
        else if (!configResult.Value())
        {
            LOG_ERROR << "Loading the configuration returned nullptr";
            return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kEmptyContainer);
        }
        else
        {
            // Added to fix SCA warning
        }

        // Convert the loaded data to a usable flatbuffers-structure
        const CRYPTOFlatBuffer::CRYPTOEcuCfg* cryptoFB =
            CRYPTOFlatBuffer::GetCRYPTOEcuCfg(configResult.Value().get());

        // Example usage: Output all data of the configuration

        auto ret = parseCryptoAllData(cryptoFB, keySlotConfiguration, cryptoProviderConfiguration, mIspecToKeySlotIdMap);

        switch (ret)
        {
        case FlatCfgParsingStatus::kParseSuccess:
            break;
        case FlatCfgParsingStatus::kNoKeySlots:
            break;
        case FlatCfgParsingStatus::kNoCertSlots:
            break;
        case FlatCfgParsingStatus::kEmptyConfig:
        {
            LOG_ERROR << "Unable to get crypto config for software cluster = " <<
                       swClusterToLoad.c_str();
            status = ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kEmptyContainer);
        }

        break;
        case FlatCfgParsingStatus::kNoModuleInstantiation:
        {
            LOG_ERROR << "No CryptoModuleInstantiation configured for software cluster = " <<
                       swClusterToLoad.c_str();
            status = ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kEmptyContainer);
        }
        break;
        case FlatCfgParsingStatus::kNoProvider:
        {
            LOG_ERROR << " No Crypto Providers configured for software cluster = " <<
                       swClusterToLoad.c_str();
            status = ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kEmptyContainer);
        }
        break;
        default: // this case should not be hit
            break;
        }
    }

    return status;
}

ara::core::Result<void> FlatCfgParser::GetCertSlotConfiguration(
    ara::core::Map<certstore::CertSlotId, config::CertConfigurationType::CertSlotConfiguration>&
        mCertSlotConfig)
{
    // Inserting the certificate slot configuration obtained from the FlattBuffer binary file.
    for(const auto&pair : pcertSlotConfiguration)
    {
        mCertSlotConfig.insert(pair);
    }
    // Clear pcertSlotConfiguration after Inserting its contents.
    pcertSlotConfiguration.clear();

    return ara::core::Result<void>::FromValue();
}

} // namespace config
} // namespace crypto
} // namespace svc
