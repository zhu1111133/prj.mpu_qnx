/// @copyright 2022 Robert Bosch GmbH. All rights reserved.

// Default includes
#include "ara/core/string.h"

// Include the flatcfg header. This is needed always.
#include "flatcfg/flatcfg.h"

// Include the flatbuffer-header for the used configurations
// This can also be multiple includes
#include "str_flatcfg_generated.h"

// Make namespaces known
// This can also be done for the flatbuffers config if only one config is used
using namespace ara::core;

/// @brief   Helper function that converts flatbuffers::String to ara::core::String and does nullptr checking
/// @details 1. As it is not guaranteed that flatbuffers returns a pointer to a valid string,
///             this has to be checked before the string is used.
///          2. There is no conversion available from flatbuffers::String to ara::core::String, so this
///             has to be done manually for now
///
///          Note: It is planned to replace the flatbuffers:: datatypes with ara::core:: datatypes
inline ara::core::String outputString(const flatbuffers::String* fbStr)
{
    if (nullptr == fbStr)
    {
        return ara::core::String("<NULL>");
    }
    else
    {
        return ara::core::String(fbStr->c_str());
    }
}

/// @brief     Demo code that outputs the configuration to console
/// @details   This function outputs the whole configuration to the console.
///            It shall demonstrate, how to access the configuration items
///            with the example config for STR.
///            All DSL files can be downloaded from
///            https://dev.azure.com/bosch-denso-common/VRTE-AdaptiveTooling/_git/vrte-adaptive-core?path=/plugins/com.bosch.vrte.adaptive.ecucfg.dsl.generator/dsls
/// @attention This code is only valid for STR - please do not blindly reuse it
void outputAllData(const STRFlatBuffer::STREcuCfg* buffer)
{
    // ~~~~~~~~~~~~
    // Get some generic information (should be available in all configurations)

    std::cout << std::endl;
    std::cout << "------------------------------------------------------------" << std::endl;
    std::cout << " Output of the configuration data: Generic information      " << std::endl;
    std::cout << "------------------------------------------------------------" << std::endl;
    std::cout << std::endl;

    // DSL for Version number and FC:
    // \code
    //     structure(STR, 3.0) {
    //         [...]
    //     }
    // \endcode

    // Function Cluster name
    std::cout << "Configuration for FC: " << outputString(buffer->functionCluster()) << std::endl;

    // Version number
    std::cout << "Version of the config: " << buffer->versionMajor() << "." << buffer->versionMinor() << std::endl;

    std::cout << std::endl;
    std::cout << "------------------------------------------------------------" << std::endl;
    std::cout << " Output of the configuration data: STR data                 " << std::endl;
    std::cout << "------------------------------------------------------------" << std::endl;
    std::cout << std::endl;

    // DSL for Process:
    // \code
    //     [...]
    //     container<Process> Process(3)
    //     [...]
    //     node Process(ARPATH, 10) {
    //         string shortName(0)
    //     }
    //     [...]
    // \endcode

    // Check that there is only one process in the configuration
    if (buffer->Process()->Length() != 1)
    {
        std::cout << "Number of processes is wrong (" << buffer->Process()->Length() << "!= 1)" << std::endl;
        return;
    }
    else
    {
        // Output the process name for which this configuration was created
        std::cout << "Process: " << outputString(buffer->Process()->Get(0)->shortName()) << std::endl;
    }

    // ~~~~
    // Output the KVS configurations

    std::cout << std::endl;
    std::cout << "----------------------" << std::endl;
    std::cout << " Key-value storage(s):" << std::endl;
    std::cout << "----------------------" << std::endl;
    std::cout << std::endl;

    // DSL for KVS (only highest level, more to be seen in the DSL):
    // clang-format off
    // \code
    //     [...]
    //     container<PersistencyPortPrototypeToKeyValueStorageMapping> PersistencyPortPrototypeToKeyValueStorageMapping(7)
    //     [...]
    //     node PersistencyPortPrototypeToKeyValueStorageMapping(ARPATH, 45) {
    //         string shortName(0)
    //         reference<PersistencyKeyValueStorage> keyValueStorage(0)
    //         reference<Process> process(1)
    //         reference<IREF4KeyValueStoragePortPrototype> iref(2)
    //     }
    //     [...]
    // \endcode
    // clang-format on

    for (auto portToKVSmapping : *buffer->PersistencyPortPrototypeToKeyValueStorageMapping())
    {
        // Process name for which this KVS is for
        auto process = outputString(portToKVSmapping->process()->shortName());

        // Application design information (DSL: <IREF4KeyValueStoragePortPrototype> iref)
        auto portShortName = outputString(portToKVSmapping->iref()->port()->shortName());
        auto appDesignCfg = portToKVSmapping->iref()->requiredInterface();

        // Deployment design information (DSL: <PersistencyKeyValueStorage> keyValueStorage)
        auto deploymentTimeCfg = portToKVSmapping->keyValueStorage();

        std::cout << "  Instance specifier: " << process << "|" << portShortName << std::endl;
        std::cout << "    AppDesignCfg: " << std::endl;
        std::cout << "      MinimumSustainedSize: " << appDesignCfg->minimumSustainedSize() << std::endl;
        std::cout << "      UpdateStrategy......: " << appDesignCfg->updateStrategy() << std::endl;
        std::cout << "      Redundancy..........: " << appDesignCfg->redundancy() << std::endl;
        std::cout << "      Initial content: " << std::endl;

        if (appDesignCfg->dataElement())
        {
            // INFO:
            // First possibility to get all elements: use an index at iterator
            // This way Get(index) has to be used to access the content
            for (unsigned int idx = 0; idx < appDesignCfg->dataElement()->Length(); idx++)
            {
                auto dataElement = portToKVSmapping->iref()->port()->requiredComSpec()->Get(idx);

                std::cout << "        Name: " << outputString(appDesignCfg->dataElement()->Get(idx)->shortName())
                          << ", updateStrategy: " << appDesignCfg->dataElement()->Get(idx)->updateStrategy()
                          << ", typeName: " << outputString(appDesignCfg->dataElement()->Get(idx)->typeName());

                if (dataElement->initValue_numerical())
                {
                    std::cout << ", value: " << dataElement->initValue_numerical();
                }
                if (dataElement->initValue_text())
                {
                    std::cout << ", value: " << outputString(dataElement->initValue_text());
                }
                std::cout << std::endl;
            }
        }

        std::cout << "    DeploymentTimeCfg: " << std::endl;
        std::cout << "      Uri: " << outputString(deploymentTimeCfg->uri()) << std::endl;
        std::cout << "      SW-Cluster Version..: " << outputString(deploymentTimeCfg->swcl_version()) << std::endl;
        std::cout << "      UpdateStrategy......: " << deploymentTimeCfg->updateStrategy() << std::endl;

        // Output redundancy data if redundancy handling is configured
        if (deploymentTimeCfg->redundancyHandling())
        {
            std::cout << "      Redundancy" << std::endl;
            for (auto redundancy : *deploymentTimeCfg->redundancyHandling())
            {
                if (redundancy->kind())
                {
                    std::cout << "        Redundancy kind...: " << outputString(redundancy->kind()) << std::endl;
                }
            }
        }
        else
        {
            std::cout << "      Redundancy..........: not configured" << std::endl;
        }

        std::cout << "      Initial content: " << std::endl;

        if (deploymentTimeCfg->keyValuePair())
        {
            // INFO:
            // Second possibility to get all elements: use an iterator
            // This way the data can be directly accessed
            for (auto keyValuePair : *deploymentTimeCfg->keyValuePair())
            {
                std::cout << "        Name: " << outputString(keyValuePair->shortName())
                          << ", updateStrategy: " << keyValuePair->updateStrategy()
                          << ", typeName: " << outputString(keyValuePair->initValue_typeName());

                if (keyValuePair->initValue_numerical())
                {
                    std::cout << ", value: " << keyValuePair->initValue_numerical();
                }
                if (keyValuePair->initValue_text())
                {
                    std::cout << ", value: " << outputString(keyValuePair->initValue_text());
                }
                std::cout << std::endl;
            }
        }

        std::cout << std::endl;
    }

    // ~~~~
    // Output the FS configurations

    std::cout << "----------------------" << std::endl;
    std::cout << " File storage(s):     " << std::endl;
    std::cout << "----------------------" << std::endl;
    std::cout << std::endl;

    // DSL for FS (only highest level, more to be seen in the DSL):
    // clang-format off
    // \code
    //     [...]
    //     container<PersistencyPortPrototypeToFileStorageMapping> PersistencyPortPrototypeToFileStorageMapping(9)
    //     [...]
    //     node PersistencyPortPrototypeToFileStorageMapping(ARPATH, 55) {
    //         string shortName(0)
    //         reference<PersistencyFileStorage> fileStorage(0)
    //         reference<Process> process(1)
    //         reference<IREF4FileStoragePortPrototype> iref(2)
    //     }
    //     [...]
    // \endcode
    // clang-format on

    for (auto portToFSmapping : *buffer->PersistencyPortPrototypeToFileStorageMapping())
    {
        auto process = outputString(portToFSmapping->process()->shortName());

        // Application design information (DSL: <IREF4FileStoragePortPrototype> iref)
        auto portShortName = outputString(portToFSmapping->iref()->port_shortName());
        auto appDesignCfg = portToFSmapping->iref()->requiredInterface();

        // Deployment design information (DSL: <PersistencyFileStorage> fileStorage)
        auto deploymentTimeCfg = portToFSmapping->fileStorage();

        std::cout << "  Instance specifier: " << process << "|" << portShortName << std::endl;
        std::cout << "    AppDesignCfg: " << std::endl;
        std::cout << "      MinimumSustainedSize: " << appDesignCfg->minimumSustainedSize() << std::endl;
        std::cout << "      UpdateStrategy......: " << appDesignCfg->updateStrategy() << std::endl;
        std::cout << "      Redundancy..........: " << appDesignCfg->redundancy() << std::endl;
        std::cout << "      Initial content: " << std::endl;

        if (appDesignCfg->fileElement())
        {
            for (auto fileElement : *appDesignCfg->fileElement())
            {
                std::cout << "        ShortName: " << outputString(fileElement->shortName())
                          << ", fileName: " << outputString(fileElement->fileName())
                          << ", updateStrategy: " << fileElement->updateStrategy()
                          << ", contentUri: " << outputString(fileElement->contentUri()) << std::endl;
            }
        }

        std::cout << "    DeploymentTimeCfg: " << std::endl;
        std::cout << "      Uri: " << outputString(deploymentTimeCfg->uri()) << std::endl;
        std::cout << "      MinimumSustainedSize: " << deploymentTimeCfg->minimumSustainedSize() << std::endl;
        std::cout << "      MaximumAllowedSize..: " << deploymentTimeCfg->maximumAllowedSize() << std::endl;
        std::cout << "      SW-Cluster Version..: " << outputString(deploymentTimeCfg->swcl_version()) << std::endl;
        std::cout << "      UpdateStrategy......: " << deploymentTimeCfg->updateStrategy() << std::endl;

        // Output redundancy data if redundancy handling is configured
        if (deploymentTimeCfg->redundancyHandling())
        {
            std::cout << "      Redundancy" << std::endl;
            for (auto redundancy : *deploymentTimeCfg->redundancyHandling())
            {
                if (redundancy->kind())
                {
                    std::cout << "        Redundancy kind...: " << outputString(redundancy->kind()) << std::endl;
                }
            }
        }
        else
        {
            std::cout << "      Redundancy..........: not configured" << std::endl;
        }

        std::cout << "      Initial content: " << std::endl;

        if (deploymentTimeCfg->file())
        {
            for (auto fileElement : *deploymentTimeCfg->file())
            {
                std::cout << "        ShortName: " << outputString(fileElement->shortName())
                          << ", fileName: " << outputString(fileElement->fileName())
                          << ", updateStrategy: " << fileElement->updateStrategy()
                          << ", contentUri: " << outputString(fileElement->contentUri()) << std::endl;
            }
        }
    }

    std::cout << std::endl;
    std::cout << "------------------------------------------------------------" << std::endl;
    std::cout << "End of configuration output" << std::endl;
    std::cout << "------------------------------------------------------------" << std::endl;
}

/// @brief   main function
/// @details Demonstrator that loads an ara-per (STR) configuration and outputs all values
int main(int, const char*[])
{
    std::cout << "~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~" << std::endl;
    std::cout << " flatcfg demo: Loading and using a flatbuffer configuration " << std::endl;
    std::cout << "~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~" << std::endl;
    std::cout << std::endl;

    // Set environment variable that contains the path to the configuration files
    // This might be done by ExM
    // This example assumes that either the ENV-VAR is already set,
    // or that the files are located where install puts them (for easier use)

    if (!getenv("ECUCFG_ENV_VAR_ROOTFOLDER"))
    {
        setenv("ECUCFG_ENV_VAR_ROOTFOLDER", "../etc/config/flatcfg_demo", 1);
    }
    std::cout << "Getting configurations from " << getenv("ECUCFG_ENV_VAR_ROOTFOLDER") << std::endl;

    // Create a flatcfg for the function cluster str
    flatcfg::FlatCfg myFlatCfg("str");

    // Get the list of SWClusters that are available for the function cluster
    Result<Vector<String>> listSwClusters = myFlatCfg.getSwClusterList();

    // Check that the operation was successful
    if (!listSwClusters)
    {
        std::cout << "Getting the list of SW Clusters failed with error: " << listSwClusters.Error().Message()
                  << std::endl;
        return 1;
    }

    // Check that there is at least one SWCluster available
    if (listSwClusters.Value().empty())
    {
        std::cout << "No SW Cluster found - aborting" << std::endl;
        return 1;
    }

    // Now some magic has to happen:
    // The application has to select the desired SWCluster.
    // ----
    // Here this is done simply by selecting the first one :)
    String swClusterToLoad = listSwClusters.Value()[0];

    // Load the configuration for the selected SWCluster
    Result<std::shared_ptr<void>> configResult = myFlatCfg.load(swClusterToLoad);

    // Check that the loading was successful
    if (!configResult)
    {
        std::cout << "Loading the configuration failed with error: " << configResult.Error().Message() << std::endl;
        return 1;
    }

    // Convert the loaded data to a usable flatbuffers-structure
    const STRFlatBuffer::STREcuCfg* strFB = STRFlatBuffer::GetSTREcuCfg(configResult.Value().get());

    // !
    // Now the str configuration can be used.
    // !

    // Example usage: Output all data of the configuration
    outputAllData(strFB);

    // As it is a shared pointer, going out of scope also cleans up

    // all done, bye bye
    return 0;
}
