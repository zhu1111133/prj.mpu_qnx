// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
// (c) [2021-2024] by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
// =============================================================================
#include <gtest/gtest.h>
#include "ara/tsync/tsync_error_domain.h"

#include "flatcfg/flatcfg.h"
#include "tsync_flatcfg_generated.h"

#define private public
#include "daemon/ConfigLoader.cpp"
#undef private
#include "ara/core/abort.h"
#include <memory>

using namespace ara::core;

using ara::tsync::ConfigLoader;
using testing::ContainsRegex;

using ::testing::_;
using ::testing::AnyNumber;
using ::testing::Return;
using ::testing::ReturnRef;
using ::testing::HasSubstr;

extern "C" void abort_handler(int signo) {
    (void)signo;
#ifdef __CTC__
    _Pragma("CTC APPEND");
#endif
}

flatcfg::Mock_Flatcfg* flatcfg::FlatCfg::mock_flat_cfg_ = nullptr;
namespace testing {
namespace daemon_configparser_ut {

class TSyncConfigLoaderTestFixture : public ::testing::Test {
   protected:

    void SetUp() override {
        // install abort handler for our death tests
        signal(SIGABRT, &abort_handler);
    }

    void TearDown() override {
        signal(SIGABRT, nullptr);
    }
};

TEST_F(TSyncConfigLoaderTestFixture, Construction_WithNoConfig_Dies) {
    // Arrange
    EXPECT_EXIT({
        flatcfg::Mock_Flatcfg mockFlatCfg;
        flatcfg::FlatCfg::mock_flat_cfg_ = &mockFlatCfg;
        EXPECT_CALL(mockFlatCfg, getSwClusterList)
        .WillOnce(Return(Result<Vector<String>>::FromError(flatcfg::FlatCfgErrorCode::kInvalidConfigPath)));
        std::shared_ptr<ConfigLoader> pConfig = std::make_shared<ConfigLoader>(); },
        ::testing::KilledBySignal(SIGABRT), "getSwClusterList\\(\\) failed");
}

TEST_F(TSyncConfigLoaderTestFixture, Construction_WithNoClusterInConfig_Dies) {
    // Arrange

    EXPECT_EXIT({
        flatcfg::Mock_Flatcfg mockFlatCfg;
        flatcfg::FlatCfg::mock_flat_cfg_ = &mockFlatCfg;
        EXPECT_CALL(mockFlatCfg, getSwClusterList).WillOnce(Return(Result<Vector<String>>::FromValue(Vector<String>{})));
        std::shared_ptr<ConfigLoader> pConfig = std::make_shared<ConfigLoader>(); },
        ::testing::KilledBySignal(SIGABRT), "ConfigLoader: cluster list is empty");
}

TEST_F(TSyncConfigLoaderTestFixture, Construction_loadConfigFail_Dies) {
    // Arrange

    EXPECT_EXIT({
        flatcfg::Mock_Flatcfg mockFlatCfg;
        flatcfg::FlatCfg::mock_flat_cfg_ = &mockFlatCfg;
        Vector<String> configs{"swcl1"};
        EXPECT_CALL(mockFlatCfg, getSwClusterList).WillOnce(Return(Result<Vector<String>>::FromValue(configs)));
        EXPECT_CALL(mockFlatCfg, load(_)).WillOnce(Return(Result<std::shared_ptr<void>>::FromError(flatcfg::FlatCfgErrorCode::kInvalidSWCLName)));
        std::shared_ptr<ConfigLoader> pConfig = std::make_shared<ConfigLoader>();},
        ::testing::KilledBySignal(SIGABRT), "ConfigLoader: load\\(\\) failed");
}

TEST_F(TSyncConfigLoaderTestFixture, Construction_GetEcuCfgReturnNull_Dies) {

    g_GetTSYNCEcuCfg_nullptr = true;
    // Arrange
    EXPECT_EXIT({
        flatcfg::Mock_Flatcfg mockFlatCfg;
        flatcfg::FlatCfg::mock_flat_cfg_ = &mockFlatCfg;

        std::shared_ptr<TSYNCFlatBuffer::TSYNCEcuCfg> p_TsyncEcucfg = std::make_shared<TSYNCFlatBuffer::TSYNCEcuCfg>();
        std::shared_ptr<void> void_ptr(p_TsyncEcucfg);
        Vector<String> configs{"swcl1"};

        EXPECT_CALL(mockFlatCfg, getSwClusterList).WillOnce(Return(Result<Vector<String>>::FromValue(configs)));
        EXPECT_CALL(mockFlatCfg, load(_)).WillOnce(Return(Result<std::shared_ptr<void>>::FromValue(void_ptr)));
        std::shared_ptr<ConfigLoader> pConfig = std::make_shared<ConfigLoader>();},
        ::testing::KilledBySignal(SIGABRT), "GetTSYNCEcuCfg returned nullptr.");
}

TEST_F(TSyncConfigLoaderTestFixture, Construction_WithNoTimeDomain_Dies) {

    g_GetTSYNCEcuCfg_nullptr = false;
    // Arrange
    EXPECT_EXIT({
        flatcfg::Mock_Flatcfg mockFlatCfg;
        flatcfg::FlatCfg::mock_flat_cfg_ = &mockFlatCfg;

        std::shared_ptr<TSYNCFlatBuffer::TSYNCEcuCfg> p_TsyncEcucfg = std::make_shared<TSYNCFlatBuffer::TSYNCEcuCfg>();
        std::shared_ptr<void> void_ptr(p_TsyncEcucfg);
        Vector<String> configs{"swcl1"};

        EXPECT_CALL(mockFlatCfg, getSwClusterList).WillOnce(Return(Result<Vector<String>>::FromValue(configs)));
        EXPECT_CALL(mockFlatCfg, load(_)).WillOnce(Return(Result<std::shared_ptr<void>>::FromValue(void_ptr)));
        EXPECT_CALL(*p_TsyncEcucfg.get(), globalTimeDomain()).WillOnce(Return(nullptr));
        std::shared_ptr<ConfigLoader> pConfig = std::make_shared<ConfigLoader>();},
        ::testing::KilledBySignal(SIGABRT), "No time domains found.");
}

TEST_F(TSyncConfigLoaderTestFixture, Construction_DomainShortnameNull_and_IdExceed_Dies) {
    // Arrange
    EXPECT_EXIT({
        flatcfg::Mock_Flatcfg mockFlatCfg;
        flatcfg::FlatCfg::mock_flat_cfg_ = &mockFlatCfg;

        flatbuffers::Offset<TSYNCFlatBuffer::GlobalTimeDomain> domain1;

        EXPECT_CALL(*domain1.data.get(), shortName()).WillOnce(Return(nullptr));
        EXPECT_CALL(*domain1.data.get(), domainId()).WillOnce(Return(32));

        flatbuffers::Vector<flatbuffers::Offset<TSYNCFlatBuffer::GlobalTimeDomain>> domains;
        domains.push_back(domain1);

        std::shared_ptr<TSYNCFlatBuffer::TSYNCEcuCfg> p_TsyncEcucfg = std::make_shared<TSYNCFlatBuffer::TSYNCEcuCfg>();
        std::shared_ptr<void> void_ptr(p_TsyncEcucfg);
        Vector<String> configs{"swcl1"};

        EXPECT_CALL(mockFlatCfg, getSwClusterList).WillOnce(Return(Result<Vector<String>>::FromValue(configs)));
        EXPECT_CALL(mockFlatCfg, load(_)).WillOnce(Return(Result<std::shared_ptr<void>>::FromValue(void_ptr)));
        EXPECT_CALL(*p_TsyncEcucfg.get(), globalTimeDomain()).WillOnce(Return(&domains));

        std::shared_ptr<ConfigLoader> pConfig = std::make_shared<ConfigLoader>();},
        ::testing::KilledBySignal(SIGABRT), "invalid domain id set for domain");
}

TEST_F(TSyncConfigLoaderTestFixture, Construction_ethGlobalTimeDomainPropsNull_Dies) {
    // Arrange
    EXPECT_EXIT({
        flatcfg::Mock_Flatcfg mockFlatCfg;
        flatcfg::FlatCfg::mock_flat_cfg_ = &mockFlatCfg;

        flatbuffers::Offset<TSYNCFlatBuffer::GlobalTimeDomain> domain1;
        flatbuffers::String name{"domain1"};
        EXPECT_CALL(*domain1.data.get(), shortName()).WillOnce(Return(&name));
        EXPECT_CALL(*domain1.data.get(), domainId()).WillOnce(Return(31));
        EXPECT_CALL(*domain1.data.get(), syncLossTimeout()).WillOnce(Return(5.0));
        EXPECT_CALL(*domain1.data.get(), debounceTime()).WillOnce(Return(5.0));
        EXPECT_CALL(*domain1.data.get(), ethGlobalTimeDomainProps()).WillOnce(Return(nullptr));
        flatbuffers::Vector<flatbuffers::Offset<TSYNCFlatBuffer::GlobalTimeDomain>> domains;
        domains.push_back(domain1);

        std::shared_ptr<TSYNCFlatBuffer::TSYNCEcuCfg> p_TsyncEcucfg = std::make_shared<TSYNCFlatBuffer::TSYNCEcuCfg>();
        std::shared_ptr<void> void_ptr(p_TsyncEcucfg);
        Vector<String> configs{"swcl1"};

        EXPECT_CALL(mockFlatCfg, getSwClusterList).WillOnce(Return(Result<Vector<String>>::FromValue(configs)));
        EXPECT_CALL(mockFlatCfg, load(_)).WillOnce(Return(Result<std::shared_ptr<void>>::FromValue(void_ptr)));
        EXPECT_CALL(*p_TsyncEcucfg.get(), globalTimeDomain()).WillOnce(Return(&domains));

        std::shared_ptr<ConfigLoader> pConfig = std::make_shared<ConfigLoader>();},
        ::testing::KilledBySignal(SIGABRT), "ethernet global time properties not set for domain");
}

TEST_F(TSyncConfigLoaderTestFixture, Construction_withNoEthGlobalTimeDomainProp_Dies) {
    // Arrange
    EXPECT_EXIT({
        flatcfg::Mock_Flatcfg mockFlatCfg;
        flatcfg::FlatCfg::mock_flat_cfg_ = &mockFlatCfg;

        flatbuffers::Vector<flatbuffers::Offset<TSYNCFlatBuffer::EthGlobalTimeDomainProps>> domainProps;
        flatbuffers::Offset<TSYNCFlatBuffer::GlobalTimeDomain> domain1;
        flatbuffers::String name{"domain1"};

        EXPECT_CALL(*domain1.data.get(), shortName()).WillOnce(Return(&name));
        EXPECT_CALL(*domain1.data.get(), domainId()).WillOnce(Return(31));
        EXPECT_CALL(*domain1.data.get(), syncLossTimeout()).WillOnce(Return(5.0));
        EXPECT_CALL(*domain1.data.get(), debounceTime()).WillOnce(Return(5.0));
        EXPECT_CALL(*domain1.data.get(), ethGlobalTimeDomainProps()).WillOnce(Return(&domainProps));

        flatbuffers::Vector<flatbuffers::Offset<TSYNCFlatBuffer::GlobalTimeDomain>> domains;
        domains.push_back(domain1);

        std::shared_ptr<TSYNCFlatBuffer::TSYNCEcuCfg> p_TsyncEcucfg = std::make_shared<TSYNCFlatBuffer::TSYNCEcuCfg>();
        std::shared_ptr<void> void_ptr(p_TsyncEcucfg);
        Vector<String> configs{"swcl1"};

        EXPECT_CALL(mockFlatCfg, getSwClusterList).WillOnce(Return(Result<Vector<String>>::FromValue(configs)));
        EXPECT_CALL(mockFlatCfg, load(_)).WillOnce(Return(Result<std::shared_ptr<void>>::FromValue(void_ptr)));
        EXPECT_CALL(*p_TsyncEcucfg.get(), globalTimeDomain()).WillOnce(Return(&domains));

        std::shared_ptr<ConfigLoader> pConfig = std::make_shared<ConfigLoader>();},
        ::testing::KilledBySignal(SIGABRT), "ethernet global time properties not set for domain");
}

TEST_F(TSyncConfigLoaderTestFixture, Construction_WithParseEthernetDomainConfig_invalidData1_Dies) {
    // Arrange
    EXPECT_EXIT({
        flatcfg::Mock_Flatcfg mockFlatCfg;
        flatcfg::FlatCfg::mock_flat_cfg_ = &mockFlatCfg;

        flatbuffers::Offset<TSYNCFlatBuffer::EthGlobalTimeDomainProps> domainProp1;
        TSYNCFlatBuffer::EthGlobalTimeMessageFormatEnum msg{TSYNCFlatBuffer::EthGlobalTimeMessageFormatEnum::EthGlobalTimeMessageFormatEnum_INVALID};
        EXPECT_CALL(*domainProp1.data.get(), messageCompliance()).WillOnce(Return(msg));

        flatbuffers::Vector<flatbuffers::Offset<TSYNCFlatBuffer::EthGlobalTimeDomainProps>> domainProps;
        domainProps.push_back(domainProp1);

        flatbuffers::Offset<TSYNCFlatBuffer::GlobalTimeDomain> domain1;
        flatbuffers::String name{"domain1"};

        EXPECT_CALL(*domain1.data.get(), shortName()).WillOnce(Return(&name));
        EXPECT_CALL(*domain1.data.get(), domainId()).WillOnce(Return(31));
        EXPECT_CALL(*domain1.data.get(), syncLossTimeout()).WillOnce(Return(5.0));
        EXPECT_CALL(*domain1.data.get(), debounceTime()).WillOnce(Return(5.0));
        EXPECT_CALL(*domain1.data.get(), ethGlobalTimeDomainProps()).WillOnce(Return(&domainProps));

        flatbuffers::Vector<flatbuffers::Offset<TSYNCFlatBuffer::GlobalTimeDomain>> domains;
        domains.push_back(domain1);

        std::shared_ptr<TSYNCFlatBuffer::TSYNCEcuCfg> p_TsyncEcucfg = std::make_shared<TSYNCFlatBuffer::TSYNCEcuCfg>();
        std::shared_ptr<void> void_ptr(p_TsyncEcucfg);
        Vector<String> configs{"swcl1"};

        EXPECT_CALL(mockFlatCfg, getSwClusterList).WillOnce(Return(Result<Vector<String>>::FromValue(configs)));
        EXPECT_CALL(mockFlatCfg, load(_)).WillOnce(Return(Result<std::shared_ptr<void>>::FromValue(void_ptr)));
        EXPECT_CALL(*p_TsyncEcucfg.get(), globalTimeDomain()).WillOnce(Return(&domains));

        std::shared_ptr<ConfigLoader> pConfig = std::make_shared<ConfigLoader>();},
        ::testing::KilledBySignal(SIGABRT), "unknown messageCompliance enum set for EthGlobalTimeDomainProps");
}

TEST_F(TSyncConfigLoaderTestFixture, Construction_WithParseEthernetDomainConfig_invalidData2_Dies) {
    // Arrange
    EXPECT_EXIT({
        flatcfg::Mock_Flatcfg mockFlatCfg;
        flatcfg::FlatCfg::mock_flat_cfg_ = &mockFlatCfg;

        flatbuffers::Vector<uint8_t> fupDatas;
        fupDatas.push_back(8);
        flatbuffers::Offset<TSYNCFlatBuffer::EthGlobalTimeDomainProps> domainProp1;
        TSYNCFlatBuffer::EthGlobalTimeMessageFormatEnum msg{TSYNCFlatBuffer::EthGlobalTimeMessageFormatEnum::EthGlobalTimeMessageFormatEnum_IEEE802_1AS};
        EXPECT_CALL(*domainProp1.data.get(), messageCompliance()).WillOnce(Return(msg));
        EXPECT_CALL(*domainProp1.data.get(), destinationPhysicalAddress()).WillOnce(Return(nullptr));
        EXPECT_CALL(*domainProp1.data.get(), fupDataIdList()).WillOnce(Return(&fupDatas));
        EXPECT_CALL(*domainProp1.data.get(), vlanPriority()).WillOnce(Return(10));

        flatbuffers::Vector<flatbuffers::Offset<TSYNCFlatBuffer::EthGlobalTimeDomainProps>> domainProps;
        domainProps.push_back(domainProp1);

        flatbuffers::Offset<TSYNCFlatBuffer::GlobalTimeDomain> domain1;
        flatbuffers::String name{"domain1"};

        EXPECT_CALL(*domain1.data.get(), shortName()).WillOnce(Return(&name));
        EXPECT_CALL(*domain1.data.get(), domainId()).WillOnce(Return(31));
        EXPECT_CALL(*domain1.data.get(), syncLossTimeout()).WillOnce(Return(5.0));
        EXPECT_CALL(*domain1.data.get(), debounceTime()).WillOnce(Return(5.0));
        EXPECT_CALL(*domain1.data.get(), ethGlobalTimeDomainProps()).WillOnce(Return(&domainProps));

        flatbuffers::Vector<flatbuffers::Offset<TSYNCFlatBuffer::GlobalTimeDomain>> domains;
        domains.push_back(domain1);

        std::shared_ptr<TSYNCFlatBuffer::TSYNCEcuCfg> p_TsyncEcucfg = std::make_shared<TSYNCFlatBuffer::TSYNCEcuCfg>();
        std::shared_ptr<void> void_ptr(p_TsyncEcucfg);
        Vector<String> configs{"swcl1"};

        EXPECT_CALL(mockFlatCfg, getSwClusterList).WillOnce(Return(Result<Vector<String>>::FromValue(configs)));
        EXPECT_CALL(mockFlatCfg, load(_)).WillOnce(Return(Result<std::shared_ptr<void>>::FromValue(void_ptr)));
        EXPECT_CALL(*p_TsyncEcucfg.get(), globalTimeDomain()).WillOnce(Return(&domains));

        std::shared_ptr<ConfigLoader> pConfig = std::make_shared<ConfigLoader>();},
        ::testing::KilledBySignal(SIGABRT), "The number of fupDataIdList entries must be either 0 or 16");
}

TEST_F(TSyncConfigLoaderTestFixture, Construction_WithTimeBaseProvider_and_TimeBaseConsumer_Null) {
    // Arrange
    {
        flatcfg::Mock_Flatcfg mockFlatCfg;
        flatcfg::FlatCfg::mock_flat_cfg_ = &mockFlatCfg;

        flatbuffers::Vector<uint8_t> fupDatas;
        flatbuffers::String macAddr{"00B0D063C226"};
        flatbuffers::Offset<TSYNCFlatBuffer::EthGlobalTimeDomainProps> domainProp1;
        TSYNCFlatBuffer::EthGlobalTimeMessageFormatEnum msg{TSYNCFlatBuffer::EthGlobalTimeMessageFormatEnum::EthGlobalTimeMessageFormatEnum_IEEE802_1AS};
        EXPECT_CALL(*domainProp1.data.get(), messageCompliance()).WillOnce(Return(msg));
        EXPECT_CALL(*domainProp1.data.get(), destinationPhysicalAddress()).WillOnce(Return(&macAddr));
        EXPECT_CALL(*domainProp1.data.get(), fupDataIdList()).WillOnce(Return(&fupDatas));
        EXPECT_CALL(*domainProp1.data.get(), vlanPriority()).WillOnce(Return(10));
        EXPECT_CALL(*domainProp1.data.get(), crcFlags()).WillOnce(Return(nullptr));
        flatbuffers::Vector<flatbuffers::Offset<TSYNCFlatBuffer::EthGlobalTimeDomainProps>> domainProps;
        domainProps.push_back(domainProp1);

        flatbuffers::Offset<TSYNCFlatBuffer::GlobalTimeDomain> domain1;
        flatbuffers::String name{"domain1"};

        EXPECT_CALL(*domain1.data.get(), shortName()).WillOnce(Return(&name));
        EXPECT_CALL(*domain1.data.get(), domainId()).WillOnce(Return(31));
        EXPECT_CALL(*domain1.data.get(), syncLossTimeout()).WillOnce(Return(5.0));
        EXPECT_CALL(*domain1.data.get(), debounceTime()).WillOnce(Return(5.0));
        EXPECT_CALL(*domain1.data.get(), ethGlobalTimeDomainProps()).WillOnce(Return(&domainProps));
        EXPECT_CALL(*domain1.data.get(), synchronizedTimeBaseProviders()).WillOnce(Return(nullptr));
        EXPECT_CALL(*domain1.data.get(), synchronizedTimeBaseConsumers()).WillOnce(Return(nullptr));

        flatbuffers::Vector<flatbuffers::Offset<TSYNCFlatBuffer::GlobalTimeDomain>> domains;
        domains.push_back(domain1);

        std::shared_ptr<TSYNCFlatBuffer::TSYNCEcuCfg> p_TsyncEcucfg = std::make_shared<TSYNCFlatBuffer::TSYNCEcuCfg>();
        std::shared_ptr<void> void_ptr(p_TsyncEcucfg);
        Vector<String> configs{"swcl1"};

        EXPECT_CALL(mockFlatCfg, getSwClusterList).WillOnce(Return(Result<Vector<String>>::FromValue(configs)));
        EXPECT_CALL(mockFlatCfg, load(_)).WillOnce(Return(Result<std::shared_ptr<void>>::FromValue(void_ptr)));
        EXPECT_CALL(*p_TsyncEcucfg.get(), globalTimeDomain()).WillOnce(Return(&domains));

        std::shared_ptr<ConfigLoader> pConfig = std::make_shared<ConfigLoader>();
    }
}

TEST_F(TSyncConfigLoaderTestFixture, Construction_ParseProviderConfig_invalidData) {
    // Arrange
    {
        flatcfg::Mock_Flatcfg mockFlatCfg;
        flatcfg::FlatCfg::mock_flat_cfg_ = &mockFlatCfg;

        flatbuffers::Vector<uint8_t> fupDatas;
        fupDatas.resize(16, 8);
        flatbuffers::String macAddr{"00B0D063C226"};
        flatbuffers::Offset<TSYNCFlatBuffer::EthGlobalTimeDomainProps> domainProp1;
        TSYNCFlatBuffer::EthGlobalTimeMessageFormatEnum msg{TSYNCFlatBuffer::EthGlobalTimeMessageFormatEnum::EthGlobalTimeMessageFormatEnum_IEEE802_1AS_AUTOSAR};

        flatbuffers::Offset<TSYNCFlatBuffer::CrcFlags> crcFlag;
        EXPECT_CALL(*crcFlag.data.get(), crcCorrectionField()).WillOnce(Return(true));
        EXPECT_CALL(*crcFlag.data.get(), crcDomainNumber()).WillOnce(Return(true));
        EXPECT_CALL(*crcFlag.data.get(), crcMessageLength()).WillOnce(Return(true));
        EXPECT_CALL(*crcFlag.data.get(), crcPreciseOriginTimestamp()).WillOnce(Return(true));
        EXPECT_CALL(*crcFlag.data.get(), crcSequenceId()).WillOnce(Return(true));
        EXPECT_CALL(*crcFlag.data.get(), crcSourcePortIdentity()).WillOnce(Return(true));

        flatbuffers::Vector<flatbuffers::Offset<TSYNCFlatBuffer::CrcFlags>> crc_flags;
        crc_flags.push_back(crcFlag);
        EXPECT_CALL(*domainProp1.data.get(), messageCompliance()).WillOnce(Return(msg));
        EXPECT_CALL(*domainProp1.data.get(), destinationPhysicalAddress()).WillOnce(Return(&macAddr));
        EXPECT_CALL(*domainProp1.data.get(), fupDataIdList()).WillOnce(Return(&fupDatas));
        EXPECT_CALL(*domainProp1.data.get(), vlanPriority()).WillOnce(Return(10));
        EXPECT_CALL(*domainProp1.data.get(), crcFlags()).WillOnce(Return(&crc_flags));

        flatbuffers::Vector<flatbuffers::Offset<TSYNCFlatBuffer::EthGlobalTimeDomainProps>> domainProps;
        domainProps.push_back(domainProp1);

        flatbuffers::Offset<TSYNCFlatBuffer::GlobalTimeDomain> domain1;
        flatbuffers::String name{"domain1"};

        flatbuffers::Offset<TSYNCFlatBuffer::SynchronizedTimeBaseProvider> provider;
        EXPECT_CALL(*provider.data.get(), shortName()).WillOnce(Return(nullptr));
        EXPECT_CALL(*provider.data.get(), networkTimeProvider()).WillOnce(Return(nullptr));

        flatbuffers::Vector<flatbuffers::Offset<TSYNCFlatBuffer::SynchronizedTimeBaseProvider>> providers;
        providers.push_back(provider);

        EXPECT_CALL(*domain1.data.get(), shortName()).WillOnce(Return(&name));
        EXPECT_CALL(*domain1.data.get(), domainId()).WillOnce(Return(31));
        EXPECT_CALL(*domain1.data.get(), syncLossTimeout()).WillOnce(Return(5.0));
        EXPECT_CALL(*domain1.data.get(), debounceTime()).WillOnce(Return(5.0));
        EXPECT_CALL(*domain1.data.get(), ethGlobalTimeDomainProps()).WillOnce(Return(&domainProps));
        EXPECT_CALL(*domain1.data.get(), synchronizedTimeBaseProviders()).WillOnce(Return(&providers));
        EXPECT_CALL(*domain1.data.get(), synchronizedTimeBaseConsumers()).WillOnce(Return(nullptr));

        flatbuffers::Vector<flatbuffers::Offset<TSYNCFlatBuffer::GlobalTimeDomain>> domains;
        domains.push_back(domain1);

        std::shared_ptr<TSYNCFlatBuffer::TSYNCEcuCfg> p_TsyncEcucfg = std::make_shared<TSYNCFlatBuffer::TSYNCEcuCfg>();
        std::shared_ptr<void> void_ptr(p_TsyncEcucfg);
        Vector<String> configs{"swcl1"};

        EXPECT_CALL(mockFlatCfg, getSwClusterList).WillOnce(Return(Result<Vector<String>>::FromValue(configs)));
        EXPECT_CALL(mockFlatCfg, load(_)).WillOnce(Return(Result<std::shared_ptr<void>>::FromValue(void_ptr)));
        EXPECT_CALL(*p_TsyncEcucfg.get(), globalTimeDomain()).WillOnce(Return(&domains));

        std::shared_ptr<ConfigLoader> pConfig = std::make_shared<ConfigLoader>();
    }
}

TEST_F(TSyncConfigLoaderTestFixture, Construction_ParseProviderConfig_invalidData_Dies) {
    // Arrange
    EXPECT_EXIT({
        flatcfg::Mock_Flatcfg mockFlatCfg;
        flatcfg::FlatCfg::mock_flat_cfg_ = &mockFlatCfg;

        flatbuffers::String macAddr{"00B0D063C226"};
        flatbuffers::Offset<TSYNCFlatBuffer::EthGlobalTimeDomainProps> domainProp1;
        TSYNCFlatBuffer::EthGlobalTimeMessageFormatEnum msg{TSYNCFlatBuffer::EthGlobalTimeMessageFormatEnum::EthGlobalTimeMessageFormatEnum_IEEE802_1AS_AUTOSAR};
        EXPECT_CALL(*domainProp1.data.get(), messageCompliance()).WillOnce(Return(msg));
        EXPECT_CALL(*domainProp1.data.get(), destinationPhysicalAddress()).WillOnce(Return(&macAddr));
        EXPECT_CALL(*domainProp1.data.get(), fupDataIdList()).WillOnce(Return(nullptr));
        EXPECT_CALL(*domainProp1.data.get(), vlanPriority()).WillOnce(Return(10));
        EXPECT_CALL(*domainProp1.data.get(), crcFlags()).WillOnce(Return(nullptr));

        flatbuffers::Vector<flatbuffers::Offset<TSYNCFlatBuffer::EthGlobalTimeDomainProps>> domainProps;
        domainProps.push_back(domainProp1);

        flatbuffers::Offset<TSYNCFlatBuffer::GlobalTimeDomain> domain1;
        flatbuffers::String name{"domain1"};

        flatbuffers::String provider_name{"provider_name"};
        TSYNCFlatBuffer::GlobalTimeEthMaster nw_provider;
        EXPECT_CALL(nw_provider, immediateResumeTime()).WillOnce(Return(100.0));
        EXPECT_CALL(nw_provider, syncPeriod()).WillOnce(Return(100.0));
        EXPECT_CALL(nw_provider, isSystemWideGlobalTimeMaster()).WillOnce(Return(true));
        EXPECT_CALL(nw_provider, crcSecured()).WillOnce(Return(TSYNCFlatBuffer::GlobalTimeCrcSupportEnum::GlobalTimeCrcSupportEnum_INVALID));

        flatbuffers::Offset<TSYNCFlatBuffer::SynchronizedTimeBaseProvider> provider;
        EXPECT_CALL(*provider.data.get(), shortName()).WillOnce(Return(&provider_name));
        EXPECT_CALL(*provider.data.get(), networkTimeProvider()).WillOnce(Return(&nw_provider));

        flatbuffers::Vector<flatbuffers::Offset<TSYNCFlatBuffer::SynchronizedTimeBaseProvider>> providers;
        providers.push_back(provider);

        EXPECT_CALL(*domain1.data.get(), shortName()).WillOnce(Return(&name));
        EXPECT_CALL(*domain1.data.get(), domainId()).WillOnce(Return(31));
        EXPECT_CALL(*domain1.data.get(), syncLossTimeout()).WillOnce(Return(5.0));
        EXPECT_CALL(*domain1.data.get(), debounceTime()).WillOnce(Return(5.0));
        EXPECT_CALL(*domain1.data.get(), ethGlobalTimeDomainProps()).WillOnce(Return(&domainProps));
        EXPECT_CALL(*domain1.data.get(), synchronizedTimeBaseProviders()).WillOnce(Return(&providers));
        EXPECT_CALL(*domain1.data.get(), synchronizedTimeBaseConsumers()).WillOnce(Return(nullptr));

        flatbuffers::Vector<flatbuffers::Offset<TSYNCFlatBuffer::GlobalTimeDomain>> domains;
        domains.push_back(domain1);

        std::shared_ptr<TSYNCFlatBuffer::TSYNCEcuCfg> p_TsyncEcucfg = std::make_shared<TSYNCFlatBuffer::TSYNCEcuCfg>();
        std::shared_ptr<void> void_ptr(p_TsyncEcucfg);
        Vector<String> configs{"swcl1"};

        EXPECT_CALL(mockFlatCfg, getSwClusterList).WillOnce(Return(Result<Vector<String>>::FromValue(configs)));
        EXPECT_CALL(mockFlatCfg, load(_)).WillOnce(Return(Result<std::shared_ptr<void>>::FromValue(void_ptr)));
        EXPECT_CALL(*p_TsyncEcucfg.get(), globalTimeDomain()).WillOnce(Return(&domains));

        std::shared_ptr<ConfigLoader> pConfig = std::make_shared<ConfigLoader>();},
    ::testing::KilledBySignal(SIGABRT), "crcSecured not set for networkTimeProvider");
}

TEST_F(TSyncConfigLoaderTestFixture, Construction_ParseProviderConfig_timeSyncCorrectionNull) {
    // Arrange
    {
        flatcfg::Mock_Flatcfg mockFlatCfg;
        flatcfg::FlatCfg::mock_flat_cfg_ = &mockFlatCfg;

        flatbuffers::String macAddr{"00B0D063C226"};
        flatbuffers::Offset<TSYNCFlatBuffer::EthGlobalTimeDomainProps> domainProp1;
        TSYNCFlatBuffer::EthGlobalTimeMessageFormatEnum msg{TSYNCFlatBuffer::EthGlobalTimeMessageFormatEnum::EthGlobalTimeMessageFormatEnum_IEEE802_1AS_AUTOSAR};
        EXPECT_CALL(*domainProp1.data.get(), messageCompliance()).WillOnce(Return(msg));
        EXPECT_CALL(*domainProp1.data.get(), destinationPhysicalAddress()).WillOnce(Return(&macAddr));
        EXPECT_CALL(*domainProp1.data.get(), fupDataIdList()).WillOnce(Return(nullptr));
        EXPECT_CALL(*domainProp1.data.get(), vlanPriority()).WillOnce(Return(10));
        EXPECT_CALL(*domainProp1.data.get(), crcFlags()).WillOnce(Return(nullptr));

        flatbuffers::Vector<flatbuffers::Offset<TSYNCFlatBuffer::EthGlobalTimeDomainProps>> domainProps;
        domainProps.push_back(domainProp1);

        flatbuffers::Offset<TSYNCFlatBuffer::GlobalTimeDomain> domain1;
        flatbuffers::String name{"domain1"};

        flatbuffers::String provider_name{"provider_name"};
        TSYNCFlatBuffer::GlobalTimeEthMaster nw_provider;
        EXPECT_CALL(nw_provider, immediateResumeTime()).WillOnce(Return(100.0));
        EXPECT_CALL(nw_provider, syncPeriod()).WillOnce(Return(100.0));
        EXPECT_CALL(nw_provider, isSystemWideGlobalTimeMaster()).WillOnce(Return(true));
        EXPECT_CALL(nw_provider, crcSecured()).WillOnce(Return(TSYNCFlatBuffer::GlobalTimeCrcSupportEnum::GlobalTimeCrcSupportEnum_CrcNotSupported));

        flatbuffers::Offset<TSYNCFlatBuffer::SynchronizedTimeBaseProvider> provider;
        EXPECT_CALL(*provider.data.get(), shortName()).WillOnce(Return(&provider_name));
        EXPECT_CALL(*provider.data.get(), networkTimeProvider()).WillOnce(Return(&nw_provider));
        EXPECT_CALL(*provider.data.get(), timeSyncCorrection()).WillOnce(Return(nullptr));

        flatbuffers::Vector<flatbuffers::Offset<TSYNCFlatBuffer::SynchronizedTimeBaseProvider>> providers;
        providers.push_back(provider);

        EXPECT_CALL(*domain1.data.get(), shortName()).WillOnce(Return(&name));
        EXPECT_CALL(*domain1.data.get(), domainId()).WillOnce(Return(31));
        EXPECT_CALL(*domain1.data.get(), syncLossTimeout()).WillOnce(Return(5.0));
        EXPECT_CALL(*domain1.data.get(), debounceTime()).WillOnce(Return(5.0));
        EXPECT_CALL(*domain1.data.get(), ethGlobalTimeDomainProps()).WillOnce(Return(&domainProps));
        EXPECT_CALL(*domain1.data.get(), synchronizedTimeBaseProviders()).WillOnce(Return(&providers));
        EXPECT_CALL(*domain1.data.get(), synchronizedTimeBaseConsumers()).WillOnce(Return(nullptr));

        flatbuffers::Vector<flatbuffers::Offset<TSYNCFlatBuffer::GlobalTimeDomain>> domains;
        domains.push_back(domain1);

        std::shared_ptr<TSYNCFlatBuffer::TSYNCEcuCfg> p_TsyncEcucfg = std::make_shared<TSYNCFlatBuffer::TSYNCEcuCfg>();
        std::shared_ptr<void> void_ptr(p_TsyncEcucfg);
        Vector<String> configs{"swcl1"};

        EXPECT_CALL(mockFlatCfg, getSwClusterList).WillOnce(Return(Result<Vector<String>>::FromValue(configs)));
        EXPECT_CALL(mockFlatCfg, load(_)).WillOnce(Return(Result<std::shared_ptr<void>>::FromValue(void_ptr)));
        EXPECT_CALL(*p_TsyncEcucfg.get(), globalTimeDomain()).WillOnce(Return(&domains));

        std::shared_ptr<ConfigLoader> pConfig = std::make_shared<ConfigLoader>();
    }
}

TEST_F(TSyncConfigLoaderTestFixture, Construction_ParseProviderConfig_timeSyncCorrectionEmpty) {
    // Arrange
    {
        flatcfg::Mock_Flatcfg mockFlatCfg;
        flatcfg::FlatCfg::mock_flat_cfg_ = &mockFlatCfg;

        flatbuffers::String macAddr{"00B0D063C226"};
        flatbuffers::Offset<TSYNCFlatBuffer::EthGlobalTimeDomainProps> domainProp1;
        TSYNCFlatBuffer::EthGlobalTimeMessageFormatEnum msg{TSYNCFlatBuffer::EthGlobalTimeMessageFormatEnum::EthGlobalTimeMessageFormatEnum_IEEE802_1AS_AUTOSAR};
        EXPECT_CALL(*domainProp1.data.get(), messageCompliance()).WillOnce(Return(msg));
        EXPECT_CALL(*domainProp1.data.get(), destinationPhysicalAddress()).WillOnce(Return(&macAddr));
        EXPECT_CALL(*domainProp1.data.get(), fupDataIdList()).WillOnce(Return(nullptr));
        EXPECT_CALL(*domainProp1.data.get(), vlanPriority()).WillOnce(Return(10));
        EXPECT_CALL(*domainProp1.data.get(), crcFlags()).WillOnce(Return(nullptr));

        flatbuffers::Vector<flatbuffers::Offset<TSYNCFlatBuffer::EthGlobalTimeDomainProps>> domainProps;
        domainProps.push_back(domainProp1);

        flatbuffers::Offset<TSYNCFlatBuffer::GlobalTimeDomain> domain1;
        flatbuffers::String name{"domain1"};

        flatbuffers::String provider_name{"provider_name"};
        TSYNCFlatBuffer::GlobalTimeEthMaster nw_provider;
        EXPECT_CALL(nw_provider, immediateResumeTime()).WillOnce(Return(100.0));
        EXPECT_CALL(nw_provider, syncPeriod()).WillOnce(Return(100.0));
        EXPECT_CALL(nw_provider, isSystemWideGlobalTimeMaster()).WillOnce(Return(true));
        EXPECT_CALL(nw_provider, crcSecured()).WillOnce(Return(TSYNCFlatBuffer::GlobalTimeCrcSupportEnum::GlobalTimeCrcSupportEnum_CrcNotSupported));

        flatbuffers::Vector<flatbuffers::Offset<TSYNCFlatBuffer::TimeSyncCorrection>> timeSyncCorrects;

        flatbuffers::Offset<TSYNCFlatBuffer::SynchronizedTimeBaseProvider> provider;
        EXPECT_CALL(*provider.data.get(), shortName()).WillOnce(Return(&provider_name));
        EXPECT_CALL(*provider.data.get(), networkTimeProvider()).WillOnce(Return(&nw_provider));
        EXPECT_CALL(*provider.data.get(), timeSyncCorrection()).WillOnce(Return(&timeSyncCorrects));

        flatbuffers::Vector<flatbuffers::Offset<TSYNCFlatBuffer::SynchronizedTimeBaseProvider>> providers;
        providers.push_back(provider);

        EXPECT_CALL(*domain1.data.get(), shortName()).WillOnce(Return(&name));
        EXPECT_CALL(*domain1.data.get(), domainId()).WillOnce(Return(31));
        EXPECT_CALL(*domain1.data.get(), syncLossTimeout()).WillOnce(Return(5.0));
        EXPECT_CALL(*domain1.data.get(), debounceTime()).WillOnce(Return(5.0));
        EXPECT_CALL(*domain1.data.get(), ethGlobalTimeDomainProps()).WillOnce(Return(&domainProps));
        EXPECT_CALL(*domain1.data.get(), synchronizedTimeBaseProviders()).WillOnce(Return(&providers));
        EXPECT_CALL(*domain1.data.get(), synchronizedTimeBaseConsumers()).WillOnce(Return(nullptr));

        flatbuffers::Vector<flatbuffers::Offset<TSYNCFlatBuffer::GlobalTimeDomain>> domains;
        domains.push_back(domain1);

        std::shared_ptr<TSYNCFlatBuffer::TSYNCEcuCfg> p_TsyncEcucfg = std::make_shared<TSYNCFlatBuffer::TSYNCEcuCfg>();
        std::shared_ptr<void> void_ptr(p_TsyncEcucfg);
        Vector<String> configs{"swcl1"};

        EXPECT_CALL(mockFlatCfg, getSwClusterList).WillOnce(Return(Result<Vector<String>>::FromValue(configs)));
        EXPECT_CALL(mockFlatCfg, load(_)).WillOnce(Return(Result<std::shared_ptr<void>>::FromValue(void_ptr)));
        EXPECT_CALL(*p_TsyncEcucfg.get(), globalTimeDomain()).WillOnce(Return(&domains));

        std::shared_ptr<ConfigLoader> pConfig = std::make_shared<ConfigLoader>();
    }
}

TEST_F(TSyncConfigLoaderTestFixture, Construction_ParseProviderConfig_subTlvConfigNull) {
    // Arrange
    {
        flatcfg::Mock_Flatcfg mockFlatCfg;
        flatcfg::FlatCfg::mock_flat_cfg_ = &mockFlatCfg;

        flatbuffers::String macAddr{"00B0D063C226"};
        flatbuffers::Offset<TSYNCFlatBuffer::EthGlobalTimeDomainProps> domainProp1;
        TSYNCFlatBuffer::EthGlobalTimeMessageFormatEnum msg{TSYNCFlatBuffer::EthGlobalTimeMessageFormatEnum::EthGlobalTimeMessageFormatEnum_IEEE802_1AS_AUTOSAR};
        EXPECT_CALL(*domainProp1.data.get(), messageCompliance()).WillOnce(Return(msg));
        EXPECT_CALL(*domainProp1.data.get(), destinationPhysicalAddress()).WillOnce(Return(&macAddr));
        EXPECT_CALL(*domainProp1.data.get(), fupDataIdList()).WillOnce(Return(nullptr));
        EXPECT_CALL(*domainProp1.data.get(), vlanPriority()).WillOnce(Return(10));
        EXPECT_CALL(*domainProp1.data.get(), crcFlags()).WillOnce(Return(nullptr));

        flatbuffers::Vector<flatbuffers::Offset<TSYNCFlatBuffer::EthGlobalTimeDomainProps>> domainProps;
        domainProps.push_back(domainProp1);

        flatbuffers::Offset<TSYNCFlatBuffer::GlobalTimeDomain> domain1;
        flatbuffers::String name{"domain1"};

        flatbuffers::String provider_name{"provider_name"};
        TSYNCFlatBuffer::GlobalTimeEthMaster nw_provider;
        EXPECT_CALL(nw_provider, immediateResumeTime()).WillOnce(Return(100.0));
        EXPECT_CALL(nw_provider, syncPeriod()).WillOnce(Return(100.0));
        EXPECT_CALL(nw_provider, isSystemWideGlobalTimeMaster()).WillOnce(Return(true));
        EXPECT_CALL(nw_provider, subTlvConfig()).WillOnce(Return(nullptr));
        EXPECT_CALL(nw_provider, crcSecured()).WillOnce(Return(TSYNCFlatBuffer::GlobalTimeCrcSupportEnum::GlobalTimeCrcSupportEnum_CrcNotSupported));

        flatbuffers::Offset<TSYNCFlatBuffer::TimeSyncCorrection> timeSyncCorrect;
        EXPECT_CALL(*timeSyncCorrect.data.get(), allowProviderRateCorrection()).WillOnce(Return(true));
        EXPECT_CALL(*timeSyncCorrect.data.get(), rateCorrectionsPerMeasurementDuration()).WillOnce(Return(1));
        EXPECT_CALL(*timeSyncCorrect.data.get(), offsetCorrectionAdaptionInterval()).WillOnce(Return(100.0));
        EXPECT_CALL(*timeSyncCorrect.data.get(), offsetCorrectionJumpThreshold()).WillOnce(Return(100.0));
        EXPECT_CALL(*timeSyncCorrect.data.get(), rateDeviationMeasurementDuration()).WillOnce(Return(100.0));
        flatbuffers::Vector<flatbuffers::Offset<TSYNCFlatBuffer::TimeSyncCorrection>> timeSyncCorrects;
        timeSyncCorrects.push_back(timeSyncCorrect);

        flatbuffers::Offset<TSYNCFlatBuffer::SynchronizedTimeBaseProvider> provider;
        EXPECT_CALL(*provider.data.get(), shortName()).WillOnce(Return(&provider_name));
        EXPECT_CALL(*provider.data.get(), networkTimeProvider()).WillOnce(Return(&nw_provider));
        EXPECT_CALL(*provider.data.get(), timeSyncCorrection()).WillOnce(Return(&timeSyncCorrects));

        flatbuffers::Vector<flatbuffers::Offset<TSYNCFlatBuffer::SynchronizedTimeBaseProvider>> providers;
        providers.push_back(provider);

        EXPECT_CALL(*domain1.data.get(), shortName()).WillOnce(Return(&name));
        EXPECT_CALL(*domain1.data.get(), domainId()).WillOnce(Return(31));
        EXPECT_CALL(*domain1.data.get(), syncLossTimeout()).WillOnce(Return(5.0));
        EXPECT_CALL(*domain1.data.get(), debounceTime()).WillOnce(Return(5.0));
        EXPECT_CALL(*domain1.data.get(), ethGlobalTimeDomainProps()).WillOnce(Return(&domainProps));
        EXPECT_CALL(*domain1.data.get(), synchronizedTimeBaseProviders()).WillOnce(Return(&providers));
        EXPECT_CALL(*domain1.data.get(), synchronizedTimeBaseConsumers()).WillOnce(Return(nullptr));

        flatbuffers::Vector<flatbuffers::Offset<TSYNCFlatBuffer::GlobalTimeDomain>> domains;
        domains.push_back(domain1);

        std::shared_ptr<TSYNCFlatBuffer::TSYNCEcuCfg> p_TsyncEcucfg = std::make_shared<TSYNCFlatBuffer::TSYNCEcuCfg>();
        std::shared_ptr<void> void_ptr(p_TsyncEcucfg);
        Vector<String> configs{"swcl1"};

        EXPECT_CALL(mockFlatCfg, getSwClusterList).WillOnce(Return(Result<Vector<String>>::FromValue(configs)));
        EXPECT_CALL(mockFlatCfg, load(_)).WillOnce(Return(Result<std::shared_ptr<void>>::FromValue(void_ptr)));
        EXPECT_CALL(*p_TsyncEcucfg.get(), globalTimeDomain()).WillOnce(Return(&domains));

        std::shared_ptr<ConfigLoader> pConfig = std::make_shared<ConfigLoader>();
        pConfig->DumpConfig();
    }
}

TEST_F(TSyncConfigLoaderTestFixture, Construction_ParseProviderConfig_validData) {
    // Arrange
    {
        flatcfg::Mock_Flatcfg mockFlatCfg;
        flatcfg::FlatCfg::mock_flat_cfg_ = &mockFlatCfg;

        flatbuffers::String macAddr{"00B0D063C226"};
        flatbuffers::Offset<TSYNCFlatBuffer::EthGlobalTimeDomainProps> domainProp1;
        TSYNCFlatBuffer::EthGlobalTimeMessageFormatEnum msg{TSYNCFlatBuffer::EthGlobalTimeMessageFormatEnum::EthGlobalTimeMessageFormatEnum_IEEE802_1AS_AUTOSAR};
        EXPECT_CALL(*domainProp1.data.get(), messageCompliance()).WillOnce(Return(msg));
        EXPECT_CALL(*domainProp1.data.get(), destinationPhysicalAddress()).WillOnce(Return(&macAddr));
        EXPECT_CALL(*domainProp1.data.get(), fupDataIdList()).WillOnce(Return(nullptr));
        EXPECT_CALL(*domainProp1.data.get(), vlanPriority()).WillOnce(Return(10));
        EXPECT_CALL(*domainProp1.data.get(), crcFlags()).WillOnce(Return(nullptr));

        flatbuffers::Vector<flatbuffers::Offset<TSYNCFlatBuffer::EthGlobalTimeDomainProps>> domainProps;
        domainProps.push_back(domainProp1);

        flatbuffers::Offset<TSYNCFlatBuffer::GlobalTimeDomain> domain1;
        flatbuffers::String name{"domain1"};

        flatbuffers::Offset<TSYNCFlatBuffer::SubTlvConfig> subTlvConfig1;
        EXPECT_CALL(*subTlvConfig1.data.get(), statusSubTlv()).WillOnce(Return(true));
        EXPECT_CALL(*subTlvConfig1.data.get(), timeSubTlv()).WillOnce(Return(true));
        EXPECT_CALL(*subTlvConfig1.data.get(), userDataSubTlv()).WillOnce(Return(true));

        flatbuffers::Vector<flatbuffers::Offset<TSYNCFlatBuffer::SubTlvConfig>> subTlvConfigs;
        subTlvConfigs.push_back(subTlvConfig1);

        flatbuffers::String provider_name{"provider_name"};
        TSYNCFlatBuffer::GlobalTimeEthMaster nw_provider;
        EXPECT_CALL(nw_provider, immediateResumeTime()).WillOnce(Return(100.0));
        EXPECT_CALL(nw_provider, syncPeriod()).WillOnce(Return(100.0));
        EXPECT_CALL(nw_provider, isSystemWideGlobalTimeMaster()).WillOnce(Return(true));
        EXPECT_CALL(nw_provider, subTlvConfig()).WillOnce(Return(&subTlvConfigs));
        EXPECT_CALL(nw_provider, crcSecured()).WillOnce(Return(TSYNCFlatBuffer::GlobalTimeCrcSupportEnum::GlobalTimeCrcSupportEnum_CrcSupported));

        flatbuffers::Offset<TSYNCFlatBuffer::TimeSyncCorrection> timeSyncCorrect;
        EXPECT_CALL(*timeSyncCorrect.data.get(), allowProviderRateCorrection()).WillOnce(Return(true));
        EXPECT_CALL(*timeSyncCorrect.data.get(), rateCorrectionsPerMeasurementDuration()).WillOnce(Return(1));
        EXPECT_CALL(*timeSyncCorrect.data.get(), offsetCorrectionAdaptionInterval()).WillOnce(Return(100.0));
        EXPECT_CALL(*timeSyncCorrect.data.get(), offsetCorrectionJumpThreshold()).WillOnce(Return(100.0));
        EXPECT_CALL(*timeSyncCorrect.data.get(), rateDeviationMeasurementDuration()).WillOnce(Return(100.0));
        flatbuffers::Vector<flatbuffers::Offset<TSYNCFlatBuffer::TimeSyncCorrection>> timeSyncCorrects;
        timeSyncCorrects.push_back(timeSyncCorrect);

        flatbuffers::Offset<TSYNCFlatBuffer::SynchronizedTimeBaseProvider> provider;
        EXPECT_CALL(*provider.data.get(), shortName()).WillOnce(Return(&provider_name));
        EXPECT_CALL(*provider.data.get(), networkTimeProvider()).WillOnce(Return(&nw_provider));
        EXPECT_CALL(*provider.data.get(), timeSyncCorrection()).WillOnce(Return(&timeSyncCorrects));

        flatbuffers::Vector<flatbuffers::Offset<TSYNCFlatBuffer::SynchronizedTimeBaseProvider>> providers;
        providers.push_back(provider);

        flatbuffers::Offset<TSYNCFlatBuffer::SynchronizedTimeBaseConsumer> consumer;
        EXPECT_CALL(*consumer.data.get(), shortName()).WillOnce(Return(nullptr));
        EXPECT_CALL(*consumer.data.get(), networkTimeConsumer()).WillOnce(Return(nullptr));

        flatbuffers::Vector<flatbuffers::Offset<TSYNCFlatBuffer::SynchronizedTimeBaseConsumer>> consumers;
        consumers.push_back(consumer);

        EXPECT_CALL(*domain1.data.get(), shortName()).WillOnce(Return(&name));
        EXPECT_CALL(*domain1.data.get(), domainId()).WillOnce(Return(31));
        EXPECT_CALL(*domain1.data.get(), syncLossTimeout()).WillOnce(Return(5.0));
        EXPECT_CALL(*domain1.data.get(), debounceTime()).WillOnce(Return(5.0));
        EXPECT_CALL(*domain1.data.get(), ethGlobalTimeDomainProps()).WillOnce(Return(&domainProps));
        EXPECT_CALL(*domain1.data.get(), synchronizedTimeBaseProviders()).WillOnce(Return(&providers));
        EXPECT_CALL(*domain1.data.get(), synchronizedTimeBaseConsumers()).WillOnce(Return(&consumers));

        flatbuffers::Vector<flatbuffers::Offset<TSYNCFlatBuffer::GlobalTimeDomain>> domains;
        domains.push_back(domain1);

        std::shared_ptr<TSYNCFlatBuffer::TSYNCEcuCfg> p_TsyncEcucfg = std::make_shared<TSYNCFlatBuffer::TSYNCEcuCfg>();
        std::shared_ptr<void> void_ptr(p_TsyncEcucfg);
        Vector<String> configs{"swcl1"};

        EXPECT_CALL(mockFlatCfg, getSwClusterList).WillOnce(Return(Result<Vector<String>>::FromValue(configs)));
        EXPECT_CALL(mockFlatCfg, load(_)).WillOnce(Return(Result<std::shared_ptr<void>>::FromValue(void_ptr)));
        EXPECT_CALL(*p_TsyncEcucfg.get(), globalTimeDomain()).WillOnce(Return(&domains));

        std::shared_ptr<ConfigLoader> pConfig = std::make_shared<ConfigLoader>();
    }
}

TEST_F(TSyncConfigLoaderTestFixture, Construction_ParseConsumerConfig_invalidCRC_Dies) {
    // Arrange
    EXPECT_EXIT({
        flatcfg::Mock_Flatcfg mockFlatCfg;
        flatcfg::FlatCfg::mock_flat_cfg_ = &mockFlatCfg;

        flatbuffers::String macAddr{"00B0D063C226"};
        flatbuffers::Offset<TSYNCFlatBuffer::EthGlobalTimeDomainProps> domainProp1;
        TSYNCFlatBuffer::EthGlobalTimeMessageFormatEnum msg{TSYNCFlatBuffer::EthGlobalTimeMessageFormatEnum::EthGlobalTimeMessageFormatEnum_IEEE802_1AS_AUTOSAR};
        EXPECT_CALL(*domainProp1.data.get(), messageCompliance()).WillOnce(Return(msg));
        EXPECT_CALL(*domainProp1.data.get(), destinationPhysicalAddress()).WillOnce(Return(&macAddr));
        EXPECT_CALL(*domainProp1.data.get(), fupDataIdList()).WillOnce(Return(nullptr));
        EXPECT_CALL(*domainProp1.data.get(), vlanPriority()).WillOnce(Return(10));
        EXPECT_CALL(*domainProp1.data.get(), crcFlags()).WillOnce(Return(nullptr));

        flatbuffers::Vector<flatbuffers::Offset<TSYNCFlatBuffer::EthGlobalTimeDomainProps>> domainProps;
        domainProps.push_back(domainProp1);

        flatbuffers::Offset<TSYNCFlatBuffer::GlobalTimeDomain> domain1;
        flatbuffers::String name{"domain1"};

        flatbuffers::Offset<TSYNCFlatBuffer::SubTlvConfig> subTlvConfig1;
        EXPECT_CALL(*subTlvConfig1.data.get(), statusSubTlv()).WillOnce(Return(true));
        EXPECT_CALL(*subTlvConfig1.data.get(), timeSubTlv()).WillOnce(Return(true));
        EXPECT_CALL(*subTlvConfig1.data.get(), userDataSubTlv()).WillOnce(Return(true));

        flatbuffers::Vector<flatbuffers::Offset<TSYNCFlatBuffer::SubTlvConfig>> subTlvConfigs;
        subTlvConfigs.push_back(subTlvConfig1);

        flatbuffers::String consumer_name{"consumer_name"};
        TSYNCFlatBuffer::GlobalTimeEthSlave nw_consumer;
        EXPECT_CALL(nw_consumer, crcValidated()).WillOnce(Return(TSYNCFlatBuffer::GlobalTimeCrcValidationEnum::GlobalTimeCrcValidationEnum_INVALID));

        flatbuffers::Offset<TSYNCFlatBuffer::TimeSyncCorrection> timeSyncCorrect;
        EXPECT_CALL(*timeSyncCorrect.data.get(), allowProviderRateCorrection()).WillOnce(Return(true));
        EXPECT_CALL(*timeSyncCorrect.data.get(), rateCorrectionsPerMeasurementDuration()).WillOnce(Return(1));
        EXPECT_CALL(*timeSyncCorrect.data.get(), offsetCorrectionAdaptionInterval()).WillOnce(Return(100.0));
        EXPECT_CALL(*timeSyncCorrect.data.get(), offsetCorrectionJumpThreshold()).WillOnce(Return(100.0));
        EXPECT_CALL(*timeSyncCorrect.data.get(), rateDeviationMeasurementDuration()).WillOnce(Return(100.0));
        flatbuffers::Vector<flatbuffers::Offset<TSYNCFlatBuffer::TimeSyncCorrection>> timeSyncCorrects;
        timeSyncCorrects.push_back(timeSyncCorrect);

        flatbuffers::Offset<TSYNCFlatBuffer::SynchronizedTimeBaseConsumer> consumer;
        EXPECT_CALL(*consumer.data.get(), shortName()).WillOnce(Return(&consumer_name));
        EXPECT_CALL(*consumer.data.get(), networkTimeConsumer()).WillOnce(Return(&nw_consumer));

        flatbuffers::Vector<flatbuffers::Offset<TSYNCFlatBuffer::SynchronizedTimeBaseConsumer>> consumers;
        consumers.push_back(consumer);

        EXPECT_CALL(*domain1.data.get(), shortName()).WillOnce(Return(&name));
        EXPECT_CALL(*domain1.data.get(), domainId()).WillOnce(Return(31));
        EXPECT_CALL(*domain1.data.get(), syncLossTimeout()).WillOnce(Return(5.0));
        EXPECT_CALL(*domain1.data.get(), debounceTime()).WillOnce(Return(5.0));
        EXPECT_CALL(*domain1.data.get(), ethGlobalTimeDomainProps()).WillOnce(Return(&domainProps));
        EXPECT_CALL(*domain1.data.get(), synchronizedTimeBaseProviders()).WillOnce(Return(nullptr));
        EXPECT_CALL(*domain1.data.get(), synchronizedTimeBaseConsumers()).WillOnce(Return(&consumers));

        flatbuffers::Vector<flatbuffers::Offset<TSYNCFlatBuffer::GlobalTimeDomain>> domains;
        domains.push_back(domain1);

        std::shared_ptr<TSYNCFlatBuffer::TSYNCEcuCfg> p_TsyncEcucfg = std::make_shared<TSYNCFlatBuffer::TSYNCEcuCfg>();
        std::shared_ptr<void> void_ptr(p_TsyncEcucfg);
        Vector<String> configs{"swcl1"};

        EXPECT_CALL(mockFlatCfg, getSwClusterList).WillOnce(Return(Result<Vector<String>>::FromValue(configs)));
        EXPECT_CALL(mockFlatCfg, load(_)).WillOnce(Return(Result<std::shared_ptr<void>>::FromValue(void_ptr)));
        EXPECT_CALL(*p_TsyncEcucfg.get(), globalTimeDomain()).WillOnce(Return(&domains));

        std::shared_ptr<ConfigLoader> pConfig = std::make_shared<ConfigLoader>();},
    ::testing::KilledBySignal(SIGABRT), "unknown crcValidated enum set for networkTimeConsumer");
}

TEST_F(TSyncConfigLoaderTestFixture, Construction_ParseConsumerConfig_subTlvConfigNull) {
    // Arrange
    {
        flatcfg::Mock_Flatcfg mockFlatCfg;
        flatcfg::FlatCfg::mock_flat_cfg_ = &mockFlatCfg;

        flatbuffers::String macAddr{"00B0D063C226"};
        flatbuffers::Offset<TSYNCFlatBuffer::EthGlobalTimeDomainProps> domainProp1;
        TSYNCFlatBuffer::EthGlobalTimeMessageFormatEnum msg{TSYNCFlatBuffer::EthGlobalTimeMessageFormatEnum::EthGlobalTimeMessageFormatEnum_IEEE802_1AS_AUTOSAR};
        EXPECT_CALL(*domainProp1.data.get(), messageCompliance()).WillOnce(Return(msg));
        EXPECT_CALL(*domainProp1.data.get(), destinationPhysicalAddress()).WillOnce(Return(&macAddr));
        EXPECT_CALL(*domainProp1.data.get(), fupDataIdList()).WillOnce(Return(nullptr));
        EXPECT_CALL(*domainProp1.data.get(), vlanPriority()).WillOnce(Return(10));
        EXPECT_CALL(*domainProp1.data.get(), crcFlags()).WillOnce(Return(nullptr));

        flatbuffers::Vector<flatbuffers::Offset<TSYNCFlatBuffer::EthGlobalTimeDomainProps>> domainProps;
        domainProps.push_back(domainProp1);

        flatbuffers::Offset<TSYNCFlatBuffer::GlobalTimeDomain> domain1;
        flatbuffers::String name{"domain1"};

        flatbuffers::String consumer_name{"consumer_name"};
        TSYNCFlatBuffer::GlobalTimeEthSlave nw_consumer;
        EXPECT_CALL(nw_consumer, crcValidated()).WillOnce(Return(TSYNCFlatBuffer::GlobalTimeCrcValidationEnum::GlobalTimeCrcValidationEnum_CrcIgnored));
        EXPECT_CALL(nw_consumer, timeLeapHealingCounter()).WillOnce(Return(1));
        EXPECT_CALL(nw_consumer, followUpTimeoutValue()).WillOnce(Return(100.0));
        EXPECT_CALL(nw_consumer, timeLeapFutureThreshold()).WillOnce(Return(100.0));
        EXPECT_CALL(nw_consumer, timeLeapPastThreshold()).WillOnce(Return(100.0));
        EXPECT_CALL(nw_consumer, subTlvConfig()).WillOnce(Return(nullptr));

        flatbuffers::Offset<TSYNCFlatBuffer::SynchronizedTimeBaseConsumer> consumer;
        EXPECT_CALL(*consumer.data.get(), shortName()).WillOnce(Return(&consumer_name));
        EXPECT_CALL(*consumer.data.get(), networkTimeConsumer()).WillOnce(Return(&nw_consumer));

        flatbuffers::Vector<flatbuffers::Offset<TSYNCFlatBuffer::SynchronizedTimeBaseConsumer>> consumers;
        consumers.push_back(consumer);

        EXPECT_CALL(*domain1.data.get(), shortName()).WillOnce(Return(&name));
        EXPECT_CALL(*domain1.data.get(), domainId()).WillOnce(Return(31));
        EXPECT_CALL(*domain1.data.get(), syncLossTimeout()).WillOnce(Return(5.0));
        EXPECT_CALL(*domain1.data.get(), debounceTime()).WillOnce(Return(5.0));
        EXPECT_CALL(*domain1.data.get(), ethGlobalTimeDomainProps()).WillOnce(Return(&domainProps));
        EXPECT_CALL(*domain1.data.get(), synchronizedTimeBaseProviders()).WillOnce(Return(nullptr));
        EXPECT_CALL(*domain1.data.get(), synchronizedTimeBaseConsumers()).WillOnce(Return(&consumers));

        flatbuffers::Vector<flatbuffers::Offset<TSYNCFlatBuffer::GlobalTimeDomain>> domains;
        domains.push_back(domain1);

        std::shared_ptr<TSYNCFlatBuffer::TSYNCEcuCfg> p_TsyncEcucfg = std::make_shared<TSYNCFlatBuffer::TSYNCEcuCfg>();
        std::shared_ptr<void> void_ptr(p_TsyncEcucfg);
        Vector<String> configs{"swcl1"};

        EXPECT_CALL(mockFlatCfg, getSwClusterList).WillOnce(Return(Result<Vector<String>>::FromValue(configs)));
        EXPECT_CALL(mockFlatCfg, load(_)).WillOnce(Return(Result<std::shared_ptr<void>>::FromValue(void_ptr)));
        EXPECT_CALL(*p_TsyncEcucfg.get(), globalTimeDomain()).WillOnce(Return(&domains));

        std::shared_ptr<ConfigLoader> pConfig = std::make_shared<ConfigLoader>();
        pConfig->DumpConfig();
    }
}

TEST_F(TSyncConfigLoaderTestFixture, Construction_ParseConsumerConfig_validData) {
    // Arrange
    {
        flatcfg::Mock_Flatcfg mockFlatCfg;
        flatcfg::FlatCfg::mock_flat_cfg_ = &mockFlatCfg;

        flatbuffers::String macAddr{"00B0D063C226"};
        flatbuffers::Offset<TSYNCFlatBuffer::EthGlobalTimeDomainProps> domainProp1;
        TSYNCFlatBuffer::EthGlobalTimeMessageFormatEnum msg{TSYNCFlatBuffer::EthGlobalTimeMessageFormatEnum::EthGlobalTimeMessageFormatEnum_IEEE802_1AS_AUTOSAR};
        EXPECT_CALL(*domainProp1.data.get(), messageCompliance()).WillOnce(Return(msg));
        EXPECT_CALL(*domainProp1.data.get(), destinationPhysicalAddress()).WillOnce(Return(&macAddr));
        EXPECT_CALL(*domainProp1.data.get(), fupDataIdList()).WillOnce(Return(nullptr));
        EXPECT_CALL(*domainProp1.data.get(), vlanPriority()).WillOnce(Return(10));
        EXPECT_CALL(*domainProp1.data.get(), crcFlags()).WillOnce(Return(nullptr));

        flatbuffers::Vector<flatbuffers::Offset<TSYNCFlatBuffer::EthGlobalTimeDomainProps>> domainProps;
        domainProps.push_back(domainProp1);

        flatbuffers::Offset<TSYNCFlatBuffer::GlobalTimeDomain> domain1;
        flatbuffers::String name{"domain1"};

        flatbuffers::Offset<TSYNCFlatBuffer::SubTlvConfig> subTlvConfig1;
        EXPECT_CALL(*subTlvConfig1.data.get(), statusSubTlv()).WillOnce(Return(true));
        EXPECT_CALL(*subTlvConfig1.data.get(), timeSubTlv()).WillOnce(Return(true));
        EXPECT_CALL(*subTlvConfig1.data.get(), userDataSubTlv()).WillOnce(Return(true));

        flatbuffers::Vector<flatbuffers::Offset<TSYNCFlatBuffer::SubTlvConfig>> subTlvConfigs;
        subTlvConfigs.push_back(subTlvConfig1);

        flatbuffers::String consumer_name{"consumer_name"};
        TSYNCFlatBuffer::GlobalTimeEthSlave nw_consumer;
        EXPECT_CALL(nw_consumer, crcValidated()).WillOnce(Return(TSYNCFlatBuffer::GlobalTimeCrcValidationEnum::GlobalTimeCrcValidationEnum_CrcValidated));
        EXPECT_CALL(nw_consumer, timeLeapHealingCounter()).WillOnce(Return(1));
        EXPECT_CALL(nw_consumer, followUpTimeoutValue()).WillOnce(Return(100.0));
        EXPECT_CALL(nw_consumer, timeLeapFutureThreshold()).WillOnce(Return(100.0));
        EXPECT_CALL(nw_consumer, timeLeapPastThreshold()).WillOnce(Return(100.0));
        EXPECT_CALL(nw_consumer, subTlvConfig()).WillOnce(Return(&subTlvConfigs));

        flatbuffers::Offset<TSYNCFlatBuffer::SynchronizedTimeBaseConsumer> consumer;
        EXPECT_CALL(*consumer.data.get(), shortName()).WillOnce(Return(&consumer_name));
        EXPECT_CALL(*consumer.data.get(), networkTimeConsumer()).WillOnce(Return(&nw_consumer));

        flatbuffers::Vector<flatbuffers::Offset<TSYNCFlatBuffer::SynchronizedTimeBaseConsumer>> consumers;
        consumers.push_back(consumer);

        EXPECT_CALL(*domain1.data.get(), shortName()).WillOnce(Return(&name));
        EXPECT_CALL(*domain1.data.get(), domainId()).WillOnce(Return(31));
        EXPECT_CALL(*domain1.data.get(), syncLossTimeout()).WillOnce(Return(5.0));
        EXPECT_CALL(*domain1.data.get(), debounceTime()).WillOnce(Return(5.0));
        EXPECT_CALL(*domain1.data.get(), ethGlobalTimeDomainProps()).WillOnce(Return(&domainProps));
        EXPECT_CALL(*domain1.data.get(), synchronizedTimeBaseProviders()).WillOnce(Return(nullptr));
        EXPECT_CALL(*domain1.data.get(), synchronizedTimeBaseConsumers()).WillOnce(Return(&consumers));

        flatbuffers::Vector<flatbuffers::Offset<TSYNCFlatBuffer::GlobalTimeDomain>> domains;
        domains.push_back(domain1);

        std::shared_ptr<TSYNCFlatBuffer::TSYNCEcuCfg> p_TsyncEcucfg = std::make_shared<TSYNCFlatBuffer::TSYNCEcuCfg>();
        std::shared_ptr<void> void_ptr(p_TsyncEcucfg);
        Vector<String> configs{"swcl1"};

        EXPECT_CALL(mockFlatCfg, getSwClusterList).WillOnce(Return(Result<Vector<String>>::FromValue(configs)));
        EXPECT_CALL(mockFlatCfg, load(_)).WillOnce(Return(Result<std::shared_ptr<void>>::FromValue(void_ptr)));
        EXPECT_CALL(*p_TsyncEcucfg.get(), globalTimeDomain()).WillOnce(Return(&domains));

        std::shared_ptr<ConfigLoader> pConfig = std::make_shared<ConfigLoader>();
    }
}

TEST_F(TSyncConfigLoaderTestFixture, DumpConfig_remainingCase1) {
    // Arrange
    {
        flatcfg::Mock_Flatcfg mockFlatCfg;
        flatcfg::FlatCfg::mock_flat_cfg_ = &mockFlatCfg;

        flatbuffers::String macAddr{"00B0D063C226"};
        flatbuffers::Offset<TSYNCFlatBuffer::EthGlobalTimeDomainProps> domainProp1;
        TSYNCFlatBuffer::EthGlobalTimeMessageFormatEnum msg{TSYNCFlatBuffer::EthGlobalTimeMessageFormatEnum::EthGlobalTimeMessageFormatEnum_IEEE802_1AS_AUTOSAR};
        EXPECT_CALL(*domainProp1.data.get(), messageCompliance()).WillOnce(Return(msg));
        EXPECT_CALL(*domainProp1.data.get(), destinationPhysicalAddress()).WillOnce(Return(&macAddr));
        EXPECT_CALL(*domainProp1.data.get(), fupDataIdList()).WillOnce(Return(nullptr));
        EXPECT_CALL(*domainProp1.data.get(), vlanPriority()).WillOnce(Return(10));
        EXPECT_CALL(*domainProp1.data.get(), crcFlags()).WillOnce(Return(nullptr));

        flatbuffers::Vector<flatbuffers::Offset<TSYNCFlatBuffer::EthGlobalTimeDomainProps>> domainProps;
        domainProps.push_back(domainProp1);

        flatbuffers::Offset<TSYNCFlatBuffer::GlobalTimeDomain> domain1;
        flatbuffers::String name{"domain1"};
        flatbuffers::Offset<TSYNCFlatBuffer::SubTlvConfig> subTlvConfig1;
        EXPECT_CALL(*subTlvConfig1.data.get(), statusSubTlv()).WillOnce(Return(false));
        EXPECT_CALL(*subTlvConfig1.data.get(), timeSubTlv()).WillOnce(Return(false));
        EXPECT_CALL(*subTlvConfig1.data.get(), userDataSubTlv()).WillOnce(Return(false));

        // providers
        flatbuffers::Vector<flatbuffers::Offset<TSYNCFlatBuffer::SubTlvConfig>> subTlvConfigs_provider;
        subTlvConfigs_provider.push_back(subTlvConfig1);

        flatbuffers::String provider_name{"provider_name"};
        TSYNCFlatBuffer::GlobalTimeEthMaster nw_provider;
        EXPECT_CALL(nw_provider, immediateResumeTime()).WillOnce(Return(100.0));
        EXPECT_CALL(nw_provider, syncPeriod()).WillOnce(Return(100.0));
        EXPECT_CALL(nw_provider, isSystemWideGlobalTimeMaster()).WillOnce(Return(false));
        EXPECT_CALL(nw_provider, subTlvConfig()).WillOnce(Return(&subTlvConfigs_provider));
        EXPECT_CALL(nw_provider, crcSecured()).WillOnce(Return(TSYNCFlatBuffer::GlobalTimeCrcSupportEnum::GlobalTimeCrcSupportEnum_CrcSupported));

        flatbuffers::Offset<TSYNCFlatBuffer::TimeSyncCorrection> timeSyncCorrect;
        EXPECT_CALL(*timeSyncCorrect.data.get(), allowProviderRateCorrection()).WillOnce(Return(false));
        EXPECT_CALL(*timeSyncCorrect.data.get(), rateCorrectionsPerMeasurementDuration()).WillOnce(Return(1));
        EXPECT_CALL(*timeSyncCorrect.data.get(), offsetCorrectionAdaptionInterval()).WillOnce(Return(100.0));
        EXPECT_CALL(*timeSyncCorrect.data.get(), offsetCorrectionJumpThreshold()).WillOnce(Return(100.0));
        EXPECT_CALL(*timeSyncCorrect.data.get(), rateDeviationMeasurementDuration()).WillOnce(Return(100.0));
        flatbuffers::Vector<flatbuffers::Offset<TSYNCFlatBuffer::TimeSyncCorrection>> timeSyncCorrects;
        timeSyncCorrects.push_back(timeSyncCorrect);

        flatbuffers::Offset<TSYNCFlatBuffer::SynchronizedTimeBaseProvider> provider;
        EXPECT_CALL(*provider.data.get(), shortName()).WillOnce(Return(&provider_name));
        EXPECT_CALL(*provider.data.get(), networkTimeProvider()).WillOnce(Return(&nw_provider));
        EXPECT_CALL(*provider.data.get(), timeSyncCorrection()).WillOnce(Return(&timeSyncCorrects));

        flatbuffers::Vector<flatbuffers::Offset<TSYNCFlatBuffer::SynchronizedTimeBaseProvider>> providers;
        providers.push_back(provider);

        // consumers
        flatbuffers::Offset<TSYNCFlatBuffer::SubTlvConfig> subTlvConfig2;
        EXPECT_CALL(*subTlvConfig2.data.get(), statusSubTlv()).WillOnce(Return(false));
        EXPECT_CALL(*subTlvConfig2.data.get(), timeSubTlv()).WillOnce(Return(false));
        EXPECT_CALL(*subTlvConfig2.data.get(), userDataSubTlv()).WillOnce(Return(false));

        flatbuffers::Vector<flatbuffers::Offset<TSYNCFlatBuffer::SubTlvConfig>> subTlvConfigs_consumer;
        subTlvConfigs_consumer.push_back(subTlvConfig2);

        flatbuffers::String consumer_name{"consumer_name"};
        TSYNCFlatBuffer::GlobalTimeEthSlave nw_consumer;
        EXPECT_CALL(nw_consumer, crcValidated()).WillOnce(Return(TSYNCFlatBuffer::GlobalTimeCrcValidationEnum::GlobalTimeCrcValidationEnum_CrcNotValidated));
        EXPECT_CALL(nw_consumer, timeLeapHealingCounter()).WillOnce(Return(1));
        EXPECT_CALL(nw_consumer, followUpTimeoutValue()).WillOnce(Return(100.0));
        EXPECT_CALL(nw_consumer, timeLeapFutureThreshold()).WillOnce(Return(100.0));
        EXPECT_CALL(nw_consumer, timeLeapPastThreshold()).WillOnce(Return(100.0));
        EXPECT_CALL(nw_consumer, subTlvConfig()).WillOnce(Return(&subTlvConfigs_consumer));

        flatbuffers::Offset<TSYNCFlatBuffer::SynchronizedTimeBaseConsumer> consumer;
        EXPECT_CALL(*consumer.data.get(), shortName()).WillOnce(Return(&consumer_name));
        EXPECT_CALL(*consumer.data.get(), networkTimeConsumer()).WillOnce(Return(&nw_consumer));

        flatbuffers::Vector<flatbuffers::Offset<TSYNCFlatBuffer::SynchronizedTimeBaseConsumer>> consumers;
        consumers.push_back(consumer);

        EXPECT_CALL(*domain1.data.get(), shortName()).WillOnce(Return(&name));
        EXPECT_CALL(*domain1.data.get(), domainId()).WillOnce(Return(31));
        EXPECT_CALL(*domain1.data.get(), syncLossTimeout()).WillOnce(Return(5.0));
        EXPECT_CALL(*domain1.data.get(), debounceTime()).WillOnce(Return(5.0));
        EXPECT_CALL(*domain1.data.get(), ethGlobalTimeDomainProps()).WillOnce(Return(&domainProps));
        EXPECT_CALL(*domain1.data.get(), synchronizedTimeBaseProviders()).WillOnce(Return(&providers));
        EXPECT_CALL(*domain1.data.get(), synchronizedTimeBaseConsumers()).WillOnce(Return(&consumers));

        // domains
        flatbuffers::Vector<flatbuffers::Offset<TSYNCFlatBuffer::GlobalTimeDomain>> domains;
        domains.push_back(domain1);

        std::shared_ptr<TSYNCFlatBuffer::TSYNCEcuCfg> p_TsyncEcucfg = std::make_shared<TSYNCFlatBuffer::TSYNCEcuCfg>();
        std::shared_ptr<void> void_ptr(p_TsyncEcucfg);
        Vector<String> configs{"swcl1"};

        EXPECT_CALL(mockFlatCfg, getSwClusterList).WillOnce(Return(Result<Vector<String>>::FromValue(configs)));
        EXPECT_CALL(mockFlatCfg, load(_)).WillOnce(Return(Result<std::shared_ptr<void>>::FromValue(void_ptr)));
        EXPECT_CALL(*p_TsyncEcucfg.get(), globalTimeDomain()).WillOnce(Return(&domains));

        std::shared_ptr<ConfigLoader> pConfig = std::make_shared<ConfigLoader>();
        pConfig->DumpConfig();
        pConfig->GetConfig();
    }
}

TEST_F(TSyncConfigLoaderTestFixture, DumpConfig_remainingCase2) {
    // Arrange
    {
        flatcfg::Mock_Flatcfg mockFlatCfg;
        flatcfg::FlatCfg::mock_flat_cfg_ = &mockFlatCfg;

        flatbuffers::String macAddr{"00B0D063C226"};
        flatbuffers::Offset<TSYNCFlatBuffer::EthGlobalTimeDomainProps> domainProp1;
        TSYNCFlatBuffer::EthGlobalTimeMessageFormatEnum msg{TSYNCFlatBuffer::EthGlobalTimeMessageFormatEnum::EthGlobalTimeMessageFormatEnum_IEEE802_1AS_AUTOSAR};

        flatbuffers::Offset<TSYNCFlatBuffer::CrcFlags> crcFlag;
        EXPECT_CALL(*crcFlag.data.get(), crcCorrectionField()).WillOnce(Return(false));
        EXPECT_CALL(*crcFlag.data.get(), crcDomainNumber()).WillOnce(Return(false));
        EXPECT_CALL(*crcFlag.data.get(), crcMessageLength()).WillOnce(Return(false));
        EXPECT_CALL(*crcFlag.data.get(), crcPreciseOriginTimestamp()).WillOnce(Return(false));
        EXPECT_CALL(*crcFlag.data.get(), crcSequenceId()).WillOnce(Return(false));
        EXPECT_CALL(*crcFlag.data.get(), crcSourcePortIdentity()).WillOnce(Return(false));

        flatbuffers::Vector<flatbuffers::Offset<TSYNCFlatBuffer::CrcFlags>> crc_flags;
        crc_flags.push_back(crcFlag);

        EXPECT_CALL(*domainProp1.data.get(), messageCompliance()).WillOnce(Return(msg));
        EXPECT_CALL(*domainProp1.data.get(), destinationPhysicalAddress()).WillOnce(Return(&macAddr));
        EXPECT_CALL(*domainProp1.data.get(), fupDataIdList()).WillOnce(Return(nullptr));
        EXPECT_CALL(*domainProp1.data.get(), vlanPriority()).WillOnce(Return(10));
        EXPECT_CALL(*domainProp1.data.get(), crcFlags()).WillOnce(Return(&crc_flags));

        flatbuffers::Vector<flatbuffers::Offset<TSYNCFlatBuffer::EthGlobalTimeDomainProps>> domainProps;
        domainProps.push_back(domainProp1);

        flatbuffers::Offset<TSYNCFlatBuffer::GlobalTimeDomain> domain1;
        flatbuffers::String name{"domain1"};
        flatbuffers::Offset<TSYNCFlatBuffer::SubTlvConfig> subTlvConfig1;
        EXPECT_CALL(*subTlvConfig1.data.get(), statusSubTlv()).WillOnce(Return(true));
        EXPECT_CALL(*subTlvConfig1.data.get(), timeSubTlv()).WillOnce(Return(true));
        EXPECT_CALL(*subTlvConfig1.data.get(), userDataSubTlv()).WillOnce(Return(true));

        // providers
        flatbuffers::Vector<flatbuffers::Offset<TSYNCFlatBuffer::SubTlvConfig>> subTlvConfigs_provider;
        subTlvConfigs_provider.push_back(subTlvConfig1);

        flatbuffers::String provider_name{"provider_name"};
        TSYNCFlatBuffer::GlobalTimeEthMaster nw_provider;
        EXPECT_CALL(nw_provider, immediateResumeTime()).WillOnce(Return(100.0));
        EXPECT_CALL(nw_provider, syncPeriod()).WillOnce(Return(100.0));
        EXPECT_CALL(nw_provider, isSystemWideGlobalTimeMaster()).WillOnce(Return(false));
        EXPECT_CALL(nw_provider, subTlvConfig()).WillOnce(Return(&subTlvConfigs_provider));
        EXPECT_CALL(nw_provider, crcSecured()).WillOnce(Return(TSYNCFlatBuffer::GlobalTimeCrcSupportEnum::GlobalTimeCrcSupportEnum_CrcSupported));

        flatbuffers::Offset<TSYNCFlatBuffer::TimeSyncCorrection> timeSyncCorrect;
        EXPECT_CALL(*timeSyncCorrect.data.get(), allowProviderRateCorrection()).WillOnce(Return(false));
        EXPECT_CALL(*timeSyncCorrect.data.get(), rateCorrectionsPerMeasurementDuration()).WillOnce(Return(1));
        EXPECT_CALL(*timeSyncCorrect.data.get(), offsetCorrectionAdaptionInterval()).WillOnce(Return(100.0));
        EXPECT_CALL(*timeSyncCorrect.data.get(), offsetCorrectionJumpThreshold()).WillOnce(Return(100.0));
        EXPECT_CALL(*timeSyncCorrect.data.get(), rateDeviationMeasurementDuration()).WillOnce(Return(100.0));
        flatbuffers::Vector<flatbuffers::Offset<TSYNCFlatBuffer::TimeSyncCorrection>> timeSyncCorrects;
        timeSyncCorrects.push_back(timeSyncCorrect);

        flatbuffers::Offset<TSYNCFlatBuffer::SynchronizedTimeBaseProvider> provider;
        EXPECT_CALL(*provider.data.get(), shortName()).WillOnce(Return(&provider_name));
        EXPECT_CALL(*provider.data.get(), networkTimeProvider()).WillOnce(Return(&nw_provider));
        EXPECT_CALL(*provider.data.get(), timeSyncCorrection()).WillOnce(Return(&timeSyncCorrects));

        flatbuffers::Vector<flatbuffers::Offset<TSYNCFlatBuffer::SynchronizedTimeBaseProvider>> providers;
        providers.push_back(provider);

        // consumers
        flatbuffers::Offset<TSYNCFlatBuffer::SubTlvConfig> subTlvConfig2;
        EXPECT_CALL(*subTlvConfig2.data.get(), statusSubTlv()).WillOnce(Return(true));
        EXPECT_CALL(*subTlvConfig2.data.get(), timeSubTlv()).WillOnce(Return(true));
        EXPECT_CALL(*subTlvConfig2.data.get(), userDataSubTlv()).WillOnce(Return(true));

        flatbuffers::Vector<flatbuffers::Offset<TSYNCFlatBuffer::SubTlvConfig>> subTlvConfigs_consumer;
        subTlvConfigs_consumer.push_back(subTlvConfig2);

        flatbuffers::String consumer_name{"consumer_name"};
        TSYNCFlatBuffer::GlobalTimeEthSlave nw_consumer;
        EXPECT_CALL(nw_consumer, crcValidated()).WillOnce(Return(TSYNCFlatBuffer::GlobalTimeCrcValidationEnum::GlobalTimeCrcValidationEnum_CrcOptional));
        EXPECT_CALL(nw_consumer, timeLeapHealingCounter()).WillOnce(Return(1));
        EXPECT_CALL(nw_consumer, followUpTimeoutValue()).WillOnce(Return(100.0));
        EXPECT_CALL(nw_consumer, timeLeapFutureThreshold()).WillOnce(Return(100.0));
        EXPECT_CALL(nw_consumer, timeLeapPastThreshold()).WillOnce(Return(100.0));
        EXPECT_CALL(nw_consumer, subTlvConfig()).WillOnce(Return(&subTlvConfigs_consumer));

        flatbuffers::Offset<TSYNCFlatBuffer::SynchronizedTimeBaseConsumer> consumer;
        EXPECT_CALL(*consumer.data.get(), shortName()).WillOnce(Return(&consumer_name));
        EXPECT_CALL(*consumer.data.get(), networkTimeConsumer()).WillOnce(Return(&nw_consumer));

        flatbuffers::Vector<flatbuffers::Offset<TSYNCFlatBuffer::SynchronizedTimeBaseConsumer>> consumers;
        consumers.push_back(consumer);

        EXPECT_CALL(*domain1.data.get(), shortName()).WillOnce(Return(&name));
        EXPECT_CALL(*domain1.data.get(), domainId()).WillOnce(Return(31));
        EXPECT_CALL(*domain1.data.get(), syncLossTimeout()).WillOnce(Return(5.0));
        EXPECT_CALL(*domain1.data.get(), debounceTime()).WillOnce(Return(5.0));
        EXPECT_CALL(*domain1.data.get(), ethGlobalTimeDomainProps()).WillOnce(Return(&domainProps));
        EXPECT_CALL(*domain1.data.get(), synchronizedTimeBaseProviders()).WillOnce(Return(&providers));
        EXPECT_CALL(*domain1.data.get(), synchronizedTimeBaseConsumers()).WillOnce(Return(&consumers));

        // domains
        flatbuffers::Vector<flatbuffers::Offset<TSYNCFlatBuffer::GlobalTimeDomain>> domains;
        domains.push_back(domain1);

        std::shared_ptr<TSYNCFlatBuffer::TSYNCEcuCfg> p_TsyncEcucfg = std::make_shared<TSYNCFlatBuffer::TSYNCEcuCfg>();
        std::shared_ptr<void> void_ptr(p_TsyncEcucfg);
        Vector<String> configs{"swcl1"};

        EXPECT_CALL(mockFlatCfg, getSwClusterList).WillOnce(Return(Result<Vector<String>>::FromValue(configs)));
        EXPECT_CALL(mockFlatCfg, load(_)).WillOnce(Return(Result<std::shared_ptr<void>>::FromValue(void_ptr)));
        EXPECT_CALL(*p_TsyncEcucfg.get(), globalTimeDomain()).WillOnce(Return(&domains));

        std::shared_ptr<ConfigLoader> pConfig = std::make_shared<ConfigLoader>();
        pConfig->DumpConfig();
    }
}

}  // namespace daemon_configparser_ut
}  // namespace testing
