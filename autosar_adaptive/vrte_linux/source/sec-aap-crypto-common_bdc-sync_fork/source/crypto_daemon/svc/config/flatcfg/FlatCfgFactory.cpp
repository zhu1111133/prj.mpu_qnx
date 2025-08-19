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
ara::core::Result<void> FlatCfgParser::Parse(
    std::string path,
    ara::core::Map<keystore::KeySlotIdType, KeySlotConfigurationType>& keySlotConfiguration)
{
    CLOG_INFO("~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~");
    CLOG_INFO(" flatcfg Crypto : Loading and using a flatbuffer configuration ");
    CLOG_INFO("~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~");

    // Set environment variable that contains the path to the configuration files
    // This might be done by ExM
    // This example assumes that either the ENV-VAR is already set,
    // or that the files are located where install puts them (for easier use)

    const char* configPathEnv = getenv("ECUCFG_ENV_VAR_ROOTFOLDER");
    if (configPathEnv == nullptr)
    {
        static_cast<int>(setenv("ECUCFG_ENV_VAR_ROOTFOLDER", path.c_str(), 1));
    }
    CLOG_INFO("Getting configurations from %s ", getenv("ECUCFG_ENV_VAR_ROOTFOLDER"));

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
        CLOG_ERROR(
            "Getting the list of SW Clusters failed with error: %s.\n"
            "Please place a valid flatbuffer file in the location: %s",
            listSwClusters.Error().Message().data(),
            getenv("ECUCFG_ENV_VAR_ROOTFOLDER"));
        return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kEmptyContainer);
    }

    // Check that there is at least one SWCluster available
    if (listSwClusters.Value().empty())
    {
        CLOG_ERROR("No SW Cluster found - aborting");
        return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kEmptyContainer);
    }

    // Now some magic has to happen:
    // The application has to select the desired SWCluster.
    // ----
    // Here this is done simply by selecting the first one :)
    for (ara::core::String swClusterToLoad: listSwClusters.Value())
    {
        // ara::core::String swClusterToLoad = listSwClusters.Value()[0];

        CLOG_INFO("Software Cluster Name is %s ", swClusterToLoad.c_str());

        // Load the configuration for the selected SWCluster
        ara::core::Result<std::shared_ptr<void>> configResult = myFlatCfg.load(swClusterToLoad);

        // Check that the loading was successful
        if (false == configResult.HasValue())
        {
            CLOG_ERROR("Loading the configuration failed with error:%s ",
                       configResult.Error().Message().data());
            return ara::core::Result<void>::FromError(configResult.Error());
        }
        else if (!configResult.Value())
        {
            CLOG_ERROR("Loading the configuration returned nullptr");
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

        auto ret = parseCryptoAllData(cryptoFB, keySlotConfiguration);
        switch (ret)
        {
        case FlatCfgParsingStatus::kParseSuccess:
            break;
        case FlatCfgParsingStatus::kNoKeySlots:

            break;
        case FlatCfgParsingStatus::kEmptyConfig:
        {
            CLOG_ERROR("Unable to get crypto config for software cluster = %s",
                       swClusterToLoad.c_str());
            return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kEmptyContainer);
        }

        break;
        case FlatCfgParsingStatus::kNoModuleInstantiation:
        {
            CLOG_ERROR("No CryptoModuleInstantiation configured for software cluster = %s",
                       swClusterToLoad.c_str());
            return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kEmptyContainer);
        }
        break;
        case FlatCfgParsingStatus::kNoProvider:
        {
            CLOG_ERROR(" No Crypto Providers configured for software cluster = %s",
                       swClusterToLoad.c_str());
            return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kEmptyContainer);
        }

        break;
        default: // this case should not be hit
            break;
        }
    }

    return {};
}

} // namespace config
} // namespace crypto
} // namespace svc
