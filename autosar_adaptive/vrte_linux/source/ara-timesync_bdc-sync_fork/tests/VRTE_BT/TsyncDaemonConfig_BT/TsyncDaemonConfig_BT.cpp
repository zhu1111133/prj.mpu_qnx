//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// © [2023] Robert Bosch GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include <ara/core/result.h>
#include <ara/core/string.h>
#include <ara/core/vector.h>
#include <flatcfg/flatcfg.h>
#include <gtest/gtest.h>

#include "tsync_flatcfg_generated.h"

using namespace ara::core;

class TsyncFlatCfgTest : public ::testing::Test {
   protected:
    static void SetUpTestSuite() {
        // Set up the flatcfg instance for tsync function cluster
        flatcfg_ = std::make_unique<flatcfg::FlatCfg>(flatbuffers::vrte::TSYNC{});
    }

    static void TearDownTestSuite() {
        flatcfg_.reset();
    }

    static std::shared_ptr<void> LoadTsyncCfg() {
        if (!getenv("ECUCFG_ENV_VAR_ROOTFOLDER")) {
            std::cerr << "Error: ECUCFG_ENV_VAR_ROOTFOLDER value is not set."
                      << "\n";
            return nullptr;
        }

        // Get the list of SWClusters that are available for the function cluster
        Result<Vector<String>> list_sw_clusters = flatcfg_->getSwClusterList();

        // Check that the operation was successful
        if (!list_sw_clusters) {
            std::cerr << "Error: Getting the list of SW Clusters failed with error."
                      << "\n";
            return nullptr;
        }

        // Check that there is at least one SWCluster available
        if (list_sw_clusters.Value().empty()) {
            std::cerr << "Error: No SW Cluster found - exiting."
                      << "\n";
            return nullptr;
        }

        String sw_cluster_to_load = list_sw_clusters.Value()[0];
        std::cout << "Using SWCluster: " << sw_cluster_to_load << "\n";

        // Load the configuration for the selected SWCluster
        Result<std::shared_ptr<void>> config_result = flatcfg_->load(sw_cluster_to_load);

        // Check that the loading was successful
        if (!config_result) {
            std::cerr << "Error: Loading the configuration failed with error."
                      << "\n";
            return nullptr;
        }

        std::cout << "TSYNC configuration is loaded successfully."
                  << "\n";
        return config_result.Value();
    }

    static std::unique_ptr<flatcfg::FlatCfg> flatcfg_;
};

std::unique_ptr<flatcfg::FlatCfg> TsyncFlatCfgTest::flatcfg_;

TEST_F(TsyncFlatCfgTest, LoadConfigBuffer) {
    auto buf = LoadTsyncCfg();
    ASSERT_TRUE(buf != nullptr) << "Unable to load the configuration buffer.";

    auto fb = TSYNCFlatBuffer::GetTSYNCEcuCfg(buf.get());
    ASSERT_TRUE(fb != nullptr) << "Unable to parse the configuration values.";

    auto major = fb->versionMajor();
    auto minor = fb->versionMinor();
    auto fc_name = fb->functionCluster();
    ASSERT_EQ(major, 1) << "Configuration doesn't contain the FC model major version.";
    ASSERT_EQ(minor, 0) << "Configuration doesn't contain the FC model minor version.";
    ASSERT_STREQ(fc_name->c_str(), "TSYNC");

    // TimeSync
    auto tsync_module_inst_ptr = fb->TimeSyncModuleInstantiation();
    ASSERT_TRUE(tsync_module_inst_ptr != nullptr);
    ASSERT_TRUE(tsync_module_inst_ptr->size() == 1);

    auto tsync_module_inst = tsync_module_inst_ptr->Get(0);

    // synchronizedTimeBaseProvider
    auto providers = tsync_module_inst->synchronizedTimeBaseProvider();
    ASSERT_TRUE(providers != nullptr);
    ASSERT_TRUE(providers->size() == 1);

    auto provider = providers->Get(0);

    // networkTimeProvider
    auto ntp = provider->networkTimeProvider();
    ASSERT_TRUE(ntp != nullptr);

    // communicationConnector
    auto cc = ntp->communicationConnector();
    ASSERT_TRUE(cc != nullptr);

    // timeSyncCorrection
    auto time_sync_correction = provider->timeSyncCorrection();
    ASSERT_TRUE(time_sync_correction != nullptr);
    ASSERT_TRUE(time_sync_correction->size() == 1);

    // synchronizedTimeBaseConsumer
    auto consumers = tsync_module_inst->synchronizedTimeBaseConsumer();
    ASSERT_TRUE(consumers != nullptr);
    ASSERT_TRUE(consumers->size() == 1);

    auto consumer = consumers->Get(0);

    // networkTimeConsumer
    auto ntc = consumer->networkTimeConsumer();
    ASSERT_TRUE(ntc != nullptr);

    // communicationConnector
    cc = ntc->communicationConnector();
    ASSERT_TRUE(cc != nullptr);
}
