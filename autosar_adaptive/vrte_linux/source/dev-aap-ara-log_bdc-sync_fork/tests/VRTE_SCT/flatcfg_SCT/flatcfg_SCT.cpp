//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#include <flatcfg/flatcfg.h>
#include <ara/core/string.h>

#include "log_flatcfg_generated.h"

using namespace ara::core;

static std::shared_ptr<void> log_cfg_load() {
    // Create a flatcfg for the function cluster log
    flatcfg::FlatCfg myFlatCfg(flatbuffers::vrte::LOG{});

    // Get the list of SWClusters that are available for the function cluster
    Result<Vector<String>> listSwClusters = myFlatCfg.getSwClusterList();

    // Check that the operation was successful
    if (listSwClusters.HasValue() == false) {
        std::cerr << "Error: Getting the list of SW Clusters failed with error" << "\n";
        return nullptr;
    }

    // Check that there is at least one SWCluster available
    if (listSwClusters.Value().empty()) {
        std::cerr << "Error: No SW Cluster found - exiting" << "\n";
        return nullptr;
    }

    String swClusterToLoad = listSwClusters.Value()[0];
    std::cout << "Using SWCluster: " << swClusterToLoad << "\n";

    // Load the configuration for the selected SWCluster
    Result<std::shared_ptr<void>> configResult = myFlatCfg.load(swClusterToLoad);

    // Check that the loading was successful
    if (!configResult) {
        std::cerr << "Error: Loading the configuration failed with error" << "\n";
        return nullptr;
    }

    std::cout << "LOG configuration is loaded successfully" << "\n";
    return configResult.Value();
}

int main() {
    auto buf = log_cfg_load();
    if (!buf) {
        std::cerr << "Error: Unable to load the configuration buffer" << "\n";
        return -1;
    }

    auto fb = LOGFlatBuffer::GetLOGEcuCfg(buf.get());
    if (!fb) {
        std::cerr << "Error: Unable to parse the configuration values" << "\n";
        return -1;
    }

    auto major = fb->versionMajor();
    auto minor = fb->versionMinor();

    if (major != 3 || minor != 0) {
        std::cerr << "Error: Configuration doesn't contain the FC model version" << "\n";
        return -1;
    } else {
        std::cout << "FC Ver: " << major << "." << minor << "\n";
    }

    return 0;
}
