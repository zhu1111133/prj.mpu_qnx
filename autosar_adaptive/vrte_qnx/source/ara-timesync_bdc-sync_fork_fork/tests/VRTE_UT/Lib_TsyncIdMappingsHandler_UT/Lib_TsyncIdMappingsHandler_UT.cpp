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
#include <ara/tsync/timestamp.h>
#include <gtest/gtest.h>

#include <cstring>
#include <string>
#include <type_traits>

#define private public
#include "tsync-utility-lib/TsyncIdMappingsHandler.h"
#undef private

#include "mocks/include/TimeBaseReaderFactoryMock.h"
#include "mocks/include/TimeBaseWriterFactoryMock.h"
#include "mocks/include/SharedMemTimeBaseReaderMock.h"
#include "mocks/include/SharedMemTimeBaseWriterMock.h"

namespace ara {
namespace tsync {
std::unique_ptr<TimeBaseReaderFactoryMock> reader_factory_mock;
std::unique_ptr<TimeBaseWriterFactoryMock> writer_factory_mock;
} // namespace tsync
} // namespace ara

using ara::tsync::reader_factory_mock;
using ara::tsync::writer_factory_mock;
using namespace ara::tsync;
using ::testing::Return;

constexpr int32_t kNumTimeDomains {4};
const ara::core::StringView kTimeDomainNames[kNumTimeDomains] = {
            "domain_1",
            "domain_2",
            "domain_3",
            "domain_4"
};

const ara::core::StringView kTimeConsumerNames[] = {
    "consumer_1",
    "consumer_2",
    "consumer_3",
    "consumer_4"
};

const ara::core::StringView kTimeProviderNames[] = {
    "provider_1",
    "provider_2",
};


class TsyncIdMappingsHandlerFixture : public ::testing::Test {
   public:
    void SetUp() override {
        reader_factory_mock = std::make_unique<TimeBaseReaderFactoryMock>();
        writer_factory_mock = std::make_unique<TimeBaseWriterFactoryMock>();
        uint32_t id = 1;
        for (auto sv : kTimeDomainNames) {
            mappings_handler_.AddDomainMapping(id++, sv);        
        }
        
         mappings_handler_.AddDomainMapping(TsyncIdMappingsHandler::TimeDomainMapping(9, "just_for_coverage"));
    }

    void TearDown() override {
        mappings_handler_.Clear();
        reader_factory_mock.reset();
        writer_factory_mock.reset();
    }



   public:
    TsyncIdMappingsHandler mappings_handler_;
    static constexpr uint32_t invalid_timebase_id_ = 99;
    std::string invalid_time_base_name_ = "does not exist";
    static constexpr ::size_t invalid_id_mapping_no_ = 5;
};

namespace testing {
namespace lib_tsyncidmappingshandler_ut {

TEST_F(TsyncIdMappingsHandlerFixture, Ctor_Succeeds) {
    // arrange
    TsyncIdMappingsHandler mh;

    // assert
    ASSERT_FALSE(mh.reader_);
    ASSERT_FALSE(mh.writer_);
    ASSERT_TRUE(mh.time_domains_.empty());
    ASSERT_TRUE(mh.provider_to_time_domain_mappings_.empty());
    ASSERT_TRUE(mh.consumer_to_time_domain_mappings_.empty());
}

TEST_F(TsyncIdMappingsHandlerFixture, MoveCtor_Succeeds) {
    // arrange
    TsyncIdMappingsHandler mh1;
    TsyncIdMappingsHandler mh2 { std::move(mh1) };

    // assert
    ASSERT_FALSE(mh2.reader_);
    ASSERT_FALSE(mh2.writer_);
    ASSERT_TRUE(mh2.time_domains_.empty());
    ASSERT_TRUE(mh2.provider_to_time_domain_mappings_.empty());
    ASSERT_TRUE(mh2.consumer_to_time_domain_mappings_.empty());
}


TEST_F(TsyncIdMappingsHandlerFixture, MoveAssignment_Succeeds) {
    // arrange
    TsyncIdMappingsHandler mh1;

    // act
    mh1 = TsyncIdMappingsHandler();

    // assert
    TsyncIdMappingsHandler mh2;

    ASSERT_EQ(mh1.time_domains_.size(), mh2.time_domains_.size());
    ASSERT_EQ(mh1.consumer_to_time_domain_mappings_.size(), mh2.consumer_to_time_domain_mappings_.size());
    ASSERT_EQ(mh1.provider_to_time_domain_mappings_.size(), mh2.provider_to_time_domain_mappings_.size());
}

TEST_F(TsyncIdMappingsHandlerFixture, CommitMappingsToSharedMemory_OnWriteError_Fails) {
    // arrange
    // Call CommitMappingsToSharedMemory to get the writer initialized
    mappings_handler_.CommitMappingsToSharedMemory();
    SharedMemTimeBaseWriterMock* writer_mock = static_cast<SharedMemTimeBaseWriterMock*>(mappings_handler_.writer_.get());

    EXPECT_CALL(*writer_mock, Write(testing::An<uint32_t>())).WillOnce(Return(false));

    // act + assert
    ASSERT_FALSE(mappings_handler_.CommitMappingsToSharedMemory());
}


TEST_F(TsyncIdMappingsHandlerFixture, CommitMappingsToSharedMemory_Succeeds) {
    // arrange
    mappings_handler_.AddConsumerToDomain(kTimeDomainNames[0], kTimeConsumerNames[0]);
    mappings_handler_.AddProviderToDomain(kTimeDomainNames[0], kTimeProviderNames[0]);

    // Call CommitMappingsToSharedMemory to get the writer initialized
    mappings_handler_.CommitMappingsToSharedMemory();
    SharedMemTimeBaseWriterMock* writer_mock = static_cast<SharedMemTimeBaseWriterMock*>(mappings_handler_.writer_.get());

    EXPECT_CALL(*writer_mock, Write(testing::An<uint32_t>())).WillRepeatedly(Return(true));
    EXPECT_CALL(*writer_mock, Write(testing::An<ara::core::StringView>())).WillRepeatedly(Return(true));

    // act
    auto ret = mappings_handler_.CommitMappingsToSharedMemory();

    // assert
    ASSERT_TRUE(ret);
}

TEST_F(TsyncIdMappingsHandlerFixture, GetDomainId_WithValidDomainName_Succeeds) {
    // arranged trough fixture

    // act
    auto ret =
        mappings_handler_.GetDomainId(kTimeDomainNames[0]);

    // assert
    ASSERT_EQ(ret, 1U);
}

TEST_F(TsyncIdMappingsHandlerFixture, GetDomainId_WithNonexistentDomainName_Fails) {
    // arranged through test-fixture

    // act
    auto ret = mappings_handler_.GetDomainId(invalid_time_base_name_.c_str());

    // assert
    ASSERT_FALSE(ret);
}

TEST_F(TsyncIdMappingsHandlerFixture, GetDomainId_OnNumMappingsIsZero_Fails) {
    // arrange
    TsyncIdMappingsHandler mappings_handler;

    // act
    auto ret = mappings_handler.GetDomainId(invalid_time_base_name_.c_str());

    // assert
    ASSERT_FALSE(ret);
}

TEST_F(TsyncIdMappingsHandlerFixture, GetDomainId_OnShMemReadError_Fails) {
    // arrange
    TsyncIdMappingsHandler mappings_handler;

    auto reader_mock = reader_factory_mock->Create(TSYNC_ID_MAPPING_SHMEM_FILENAME, TSYNC_ID_MAPPING_SHMEM_SIZE);
    auto raw_reader_mock = static_cast<SharedMemTimeBaseReaderMock*>(reader_mock.get());
    EXPECT_CALL(*reader_factory_mock, Create(::testing::_, ::testing::_)).WillOnce(::testing::Return(::testing::ByMove(std::move(reader_mock))));
    EXPECT_CALL(*raw_reader_mock, Read(::testing::An<uint32_t&>())).WillOnce(::testing::Return(false));

    // act
    auto ret = mappings_handler.GetDomainId(invalid_time_base_name_.c_str());

    // assert
    ASSERT_FALSE(ret);
}


TEST_F(TsyncIdMappingsHandlerFixture, GetDomainName_WithValidDomainId_Succeeds) {
    // arranged trough fixture

    // act
    auto ret = mappings_handler_.GetDomainName(1);

    // assert
    ASSERT_EQ(ret, kTimeDomainNames[0]);
}

TEST_F(TsyncIdMappingsHandlerFixture, GetDomainName_WithNonexistentTimeBaseId_Fails) {
    // arranged trough fixture

    // act
    auto ret = mappings_handler_.GetDomainName(invalid_timebase_id_);

    // assert
    ASSERT_FALSE(ret);
}

TEST_F(TsyncIdMappingsHandlerFixture, GetDomainName_OnNumMappingsIsZero_Fails) {
    // arrange
    TsyncIdMappingsHandler mappings_handler;

    // act
    auto ret = mappings_handler.GetDomainName(1);

    // assert
    ASSERT_FALSE(ret);
}

TEST_F(TsyncIdMappingsHandlerFixture, AddDomainMapping_WithValidParams_Succeeds) {
    // arrange
    TsyncIdMappingsHandler mappings_handler;

    // act AddDomainMapping increments num_mappings_ by one
    auto ret = mappings_handler.AddDomainMapping(1, kTimeDomainNames[0]);

    // assert
    ASSERT_TRUE(ret);
}

TEST_F(TsyncIdMappingsHandlerFixture, GetDomainName_WithReadFromSharedMemory_Succeeds) {
    // arrange
    TsyncIdMappingsHandler mh;
    // call once to get the reader initialized
    mh.GetDomainName(1);

    SharedMemTimeBaseReaderMock* reader_mock = static_cast<SharedMemTimeBaseReaderMock*>(mh.reader_.get());

    uint32_t count_and_id = 1;
    EXPECT_CALL(*reader_mock, Open()).Times(1);
    EXPECT_CALL(*reader_mock, lock()).Times(1);
    EXPECT_CALL(*reader_mock, Read(testing::An<uint32_t&>())).WillRepeatedly(::testing::DoAll(testing::SetArgReferee<0>(count_and_id), Return(true)));
    EXPECT_CALL(*reader_mock, Read(testing::An<ara::core::StringView&>())).WillOnce(::testing::DoAll(testing::SetArgReferee<0>(kTimeDomainNames[0]), Return(true)));
    EXPECT_CALL(*reader_mock, unlock()).Times(1);

    auto res = mh.GetDomainName(1);

    ASSERT_TRUE(res);
    ASSERT_EQ(kTimeDomainNames[0], *res);
}

TEST_F(TsyncIdMappingsHandlerFixture, GetDomainName_OnDomainNameReadFailure_Fails) {
    // arrange
    TsyncIdMappingsHandler mh;
    // call once to get the reader initialized
    mh.GetDomainName(1);

    SharedMemTimeBaseReaderMock* reader_mock = static_cast<SharedMemTimeBaseReaderMock*>(mh.reader_.get());

    uint32_t count_and_id = 1;
    EXPECT_CALL(*reader_mock, Open()).Times(1);
    EXPECT_CALL(*reader_mock, lock()).Times(1);
    EXPECT_CALL(*reader_mock, Read(testing::An<uint32_t&>())).WillRepeatedly(::testing::DoAll(testing::SetArgReferee<0>(count_and_id), Return(true)));
    EXPECT_CALL(*reader_mock, Read(testing::An<ara::core::StringView&>())).WillOnce(::testing::DoAll(testing::SetArgReferee<0>(kTimeDomainNames[0]), Return(false)));
    EXPECT_CALL(*reader_mock, unlock()).Times(1);

    auto res = mh.GetDomainName(1);

    ASSERT_FALSE(res);
}

TEST_F(TsyncIdMappingsHandlerFixture, GetDomainName_AddConsumerToDomainFailure_Fails) {
    // arrange
    TsyncIdMappingsHandler mh;
    // call once to get the reader initialized
    mh.GetDomainName(1);

    SharedMemTimeBaseReaderMock* reader_mock = static_cast<SharedMemTimeBaseReaderMock*>(mh.reader_.get());

    uint32_t count_and_id = 1;
    uint64_t ConsumerMappingStartMagic = 0xabcddcbaabcddcba;
    EXPECT_CALL(*reader_mock, Open()).Times(1);
    EXPECT_CALL(*reader_mock, lock()).Times(1);
    EXPECT_CALL(*reader_mock, Read(testing::An<uint32_t&>())).WillOnce(::testing::DoAll(testing::SetArgReferee<0>(count_and_id), Return(true)))
                                                            .WillOnce(::testing::DoAll(testing::SetArgReferee<0>(count_and_id), Return(true)))
                                                            .WillOnce(::testing::DoAll(testing::SetArgReferee<0>(count_and_id), Return(true)))
                                                            .WillOnce(::testing::DoAll(testing::SetArgReferee<0>(count_and_id), Return(false)));
    EXPECT_CALL(*reader_mock, Read(testing::An<ara::core::StringView&>())).WillOnce(::testing::DoAll(testing::SetArgReferee<0>(kTimeDomainNames[0]), Return(true)))
                                                                        .WillOnce(::testing::DoAll(testing::SetArgReferee<0>(kTimeConsumerNames[0]), Return(true)));
    EXPECT_CALL(*reader_mock, Read(testing::An<uint64_t&>())).WillOnce(::testing::DoAll(testing::SetArgReferee<0>(ConsumerMappingStartMagic), Return(true)));
    EXPECT_CALL(*reader_mock, unlock()).Times(1);

    auto res = mh.GetDomainName(1);

    ASSERT_FALSE(res);
}

TEST_F(TsyncIdMappingsHandlerFixture, GetDomainName_AddProviderToDomainFailure_Fails) {
    // arrange
    TsyncIdMappingsHandler mh;
    // call once to get the reader initialized
    mh.GetDomainName(1);

    SharedMemTimeBaseReaderMock* reader_mock = static_cast<SharedMemTimeBaseReaderMock*>(mh.reader_.get());

    uint32_t count_and_id = 1;
    uint64_t ConsumerMappingStartMagic = 0xabcddcbaabcddcba;
    uint64_t ProviderMappingStartMagic = 0x1122334444332211;
    EXPECT_CALL(*reader_mock, Open()).Times(1);
    EXPECT_CALL(*reader_mock, lock()).Times(1);
    EXPECT_CALL(*reader_mock, Read(testing::An<uint32_t&>())).WillOnce(::testing::DoAll(testing::SetArgReferee<0>(count_and_id), Return(true)))
                                                            .WillOnce(::testing::DoAll(testing::SetArgReferee<0>(count_and_id), Return(true)))
                                                            .WillOnce(::testing::DoAll(testing::SetArgReferee<0>(count_and_id), Return(true)))
                                                            .WillOnce(::testing::DoAll(testing::SetArgReferee<0>(count_and_id), Return(true)))
                                                            .WillOnce(::testing::DoAll(testing::SetArgReferee<0>(count_and_id), Return(true)))
                                                            .WillOnce(::testing::DoAll(testing::SetArgReferee<0>(count_and_id), Return(false)));
    EXPECT_CALL(*reader_mock, Read(testing::An<ara::core::StringView&>())).WillOnce(::testing::DoAll(testing::SetArgReferee<0>(kTimeDomainNames[0]), Return(true)))
                                                                        .WillOnce(::testing::DoAll(testing::SetArgReferee<0>(kTimeConsumerNames[0]), Return(true)))
                                                                        .WillOnce(::testing::DoAll(testing::SetArgReferee<0>(kTimeProviderNames[0]), Return(true)));
    EXPECT_CALL(*reader_mock, Read(testing::An<uint64_t&>())).WillOnce(::testing::DoAll(testing::SetArgReferee<0>(ConsumerMappingStartMagic), Return(true)))
                                                            .WillOnce(::testing::DoAll(testing::SetArgReferee<0>(ProviderMappingStartMagic), Return(true)));
    EXPECT_CALL(*reader_mock, unlock()).Times(1);

    auto res = mh.GetDomainName(1);

    ASSERT_FALSE(res);
}

TEST_F(TsyncIdMappingsHandlerFixture, IterateTimeDomains_Succeeds) {
    int32_t cnt = 0;
    for(const auto& it : mappings_handler_) {
        (void)it;
        ++cnt;
    }

    // subtract 1 for the "invalid" time domain
    ASSERT_EQ(cnt - 1, kNumTimeDomains);
}


TEST_F(TsyncIdMappingsHandlerFixture, IterateConstTimeDomains_Succeeds) {
    const auto& cmh = mappings_handler_;
    
    int32_t cnt = 0;
    for(auto it = cmh.cbegin(); it != cmh.cend(); ++it) {
        ++cnt;
    }

    // subtract 1 for the "invalid" time domain
    ASSERT_EQ(cnt - 1, kNumTimeDomains);
}

TEST_F(TsyncIdMappingsHandlerFixture, AddConsumerToDomain_Succeeds) {
    ASSERT_TRUE(mappings_handler_.AddConsumerToDomain(kTimeDomainNames[0], kTimeConsumerNames[0]));
    ASSERT_TRUE(mappings_handler_.AddConsumerToDomain(2U, kTimeConsumerNames[1]));

    // for coverage
    mappings_handler_.DumpMappings();
}

TEST_F(TsyncIdMappingsHandlerFixture, AddConsumerToDomain_SameConsumerTwice_Fails) {
    ASSERT_TRUE(mappings_handler_.AddConsumerToDomain(kTimeDomainNames[0], kTimeConsumerNames[0]));
    ASSERT_FALSE(mappings_handler_.AddConsumerToDomain(kTimeDomainNames[0], kTimeConsumerNames[0]));
}

TEST_F(TsyncIdMappingsHandlerFixture, AddConsumerToDomain_WithInvalidDomain_Fails) {
    ASSERT_FALSE(mappings_handler_.AddConsumerToDomain("bla", kTimeConsumerNames[0]));
    ASSERT_FALSE(mappings_handler_.AddConsumerToDomain(17U, kTimeConsumerNames[1]));
}


TEST_F(TsyncIdMappingsHandlerFixture, GetDomainNameForConsumer_Succeeds) {
    ASSERT_TRUE(mappings_handler_.AddConsumerToDomain(kTimeDomainNames[0], kTimeConsumerNames[0]));
    ASSERT_EQ(*(mappings_handler_.GetDomainNameForConsumer(kTimeConsumerNames[0])), kTimeDomainNames[0]);
}

TEST_F(TsyncIdMappingsHandlerFixture, GetDomainNameForConsumer_WithInvalidDomain_Fails) {
    ASSERT_FALSE(mappings_handler_.GetDomainNameForConsumer("bla"));
}

TEST_F(TsyncIdMappingsHandlerFixture, GetDomainNameForConsumer_WithInvalidConsumer_Fails) {
    ASSERT_TRUE(mappings_handler_.AddConsumerToDomain(kTimeDomainNames[0], kTimeConsumerNames[0]));
    ASSERT_FALSE(mappings_handler_.GetDomainNameForConsumer("bla"));
}

TEST_F(TsyncIdMappingsHandlerFixture, GetDomainIdForConsumer_Succeeds) {
    ASSERT_TRUE(mappings_handler_.AddConsumerToDomain(kTimeDomainNames[0], kTimeConsumerNames[0]));
    ASSERT_EQ(*(mappings_handler_.GetDomainIdForConsumer(kTimeConsumerNames[0])), 1U);
}

TEST_F(TsyncIdMappingsHandlerFixture, GetDomainIdForConsumer_WithInvalidDomain_Fails) {
    ASSERT_FALSE(mappings_handler_.GetDomainIdForConsumer("bla"));
}

TEST_F(TsyncIdMappingsHandlerFixture, GetDomainIdForConsumer_WithInvalidConsumer_Fails) {
    ASSERT_TRUE(mappings_handler_.AddConsumerToDomain(kTimeDomainNames[0], kTimeConsumerNames[0]));
    ASSERT_FALSE(mappings_handler_.GetDomainIdForConsumer("bla"));
}

TEST_F(TsyncIdMappingsHandlerFixture, AddProviderToDomain_Succeeds) {
    ASSERT_TRUE(mappings_handler_.AddProviderToDomain(kTimeDomainNames[0], kTimeProviderNames[0]));
    ASSERT_TRUE(mappings_handler_.AddProviderToDomain(2U, kTimeProviderNames[1]));

    // for coverage
    mappings_handler_.DumpMappings();
}

TEST_F(TsyncIdMappingsHandlerFixture, AddProviderToDomain_MoreThanOneProvider_Fails) {
    ASSERT_TRUE(mappings_handler_.AddProviderToDomain(kTimeDomainNames[0], kTimeProviderNames[0]));
    ASSERT_FALSE(mappings_handler_.AddProviderToDomain(kTimeDomainNames[0], kTimeProviderNames[1]));
    ASSERT_FALSE(mappings_handler_.AddProviderToDomain(1, kTimeProviderNames[1]));
}

TEST_F(TsyncIdMappingsHandlerFixture, AddProviderToDomain_WithInvalidDomain_Fails) {
    ASSERT_FALSE(mappings_handler_.AddProviderToDomain("bla", kTimeProviderNames[0]));
    ASSERT_FALSE(mappings_handler_.AddProviderToDomain(17U, kTimeProviderNames[1]));
}

TEST_F(TsyncIdMappingsHandlerFixture, GetDomainNameForProvider_Succeeds) {
    ASSERT_TRUE(mappings_handler_.AddProviderToDomain(kTimeDomainNames[0], kTimeProviderNames[0]));
    ASSERT_EQ(*(mappings_handler_.GetDomainNameForProvider(kTimeProviderNames[0])), kTimeDomainNames[0]);
}

TEST_F(TsyncIdMappingsHandlerFixture, GetDomainNameForProvider_WithInvalidProvider_Fails) {
    ASSERT_TRUE(mappings_handler_.AddProviderToDomain(kTimeDomainNames[0], kTimeProviderNames[0]));
    ASSERT_FALSE(mappings_handler_.GetDomainNameForProvider("bla"));
}

TEST_F(TsyncIdMappingsHandlerFixture, GetDomainIdForProvider_Succeeds) {
    ASSERT_TRUE(mappings_handler_.AddProviderToDomain(kTimeDomainNames[0], kTimeProviderNames[0]));
    ASSERT_EQ(*(mappings_handler_.GetDomainIdForProvider(kTimeProviderNames[0])), 1U);
}

TEST_F(TsyncIdMappingsHandlerFixture, GetDomainIdForProvider_WithInvalidProvider_Fails) {
    ASSERT_TRUE(mappings_handler_.AddProviderToDomain(kTimeDomainNames[0], kTimeProviderNames[0]));
    ASSERT_FALSE(mappings_handler_.GetDomainIdForProvider("bla"));
}

TEST_F(TsyncIdMappingsHandlerFixture, GetDomainIdForConsumer_OnZeroTimeDomains_Fails) {
    // arrange
    TsyncIdMappingsHandler mh;
    uint32_t num_domains = 0;

    auto reader_mock = reader_factory_mock->Create(TSYNC_ID_MAPPING_SHMEM_FILENAME, TSYNC_ID_MAPPING_SHMEM_SIZE);
    auto raw_reader_mock = static_cast<SharedMemTimeBaseReaderMock*>(reader_mock.get());
    EXPECT_CALL(*reader_factory_mock, Create(::testing::_, ::testing::_)).WillOnce(::testing::Return(::testing::ByMove(std::move(reader_mock))));
    EXPECT_CALL(*raw_reader_mock, Read(::testing::An<uint32_t&>())).WillOnce(::testing::DoAll(::testing::SetArgReferee<0>(num_domains), ::testing::Return(true)));

    // act
    auto r = mh.GetDomainIdForConsumer(kTimeConsumerNames[0]);
    
    // assert
    ASSERT_FALSE(r);
}

TEST_F(TsyncIdMappingsHandlerFixture, GetProviderForDomain_OnDoSharedMemoryFailure_Fails) {
    // arrange
    TsyncIdMappingsHandler mh;

    auto reader_mock = reader_factory_mock->Create(TSYNC_ID_MAPPING_SHMEM_FILENAME, TSYNC_ID_MAPPING_SHMEM_SIZE);
    auto raw_reader_mock = static_cast<SharedMemTimeBaseReaderMock*>(reader_mock.get());
    EXPECT_CALL(*reader_factory_mock, Create(::testing::_, ::testing::_)).WillOnce(::testing::Return(::testing::ByMove(std::move(reader_mock))));
    EXPECT_CALL(*raw_reader_mock, Read(::testing::An<uint32_t&>())).WillOnce(::testing::Return(false));

    // act
    auto r = mh.GetProviderForDomain(kTimeDomainNames[0]);
    
    // assert
    ASSERT_FALSE(r);
}

TEST_F(TsyncIdMappingsHandlerFixture, GetProviderForDomainId_OnDoSharedMemoryFailure_Fails) {
    // arrange
    TsyncIdMappingsHandler mh;

    auto reader_mock = reader_factory_mock->Create(TSYNC_ID_MAPPING_SHMEM_FILENAME, TSYNC_ID_MAPPING_SHMEM_SIZE);
    auto raw_reader_mock = static_cast<SharedMemTimeBaseReaderMock*>(reader_mock.get());
    EXPECT_CALL(*reader_factory_mock, Create(::testing::_, ::testing::_)).WillOnce(::testing::Return(::testing::ByMove(std::move(reader_mock))));
    EXPECT_CALL(*raw_reader_mock, Read(::testing::An<uint32_t&>())).WillOnce(::testing::Return(false));

    // act
    auto r = mh.GetProviderForDomain(1);

    // assert
    ASSERT_FALSE(r);
}

TEST_F(TsyncIdMappingsHandlerFixture, GetDomainNameForConsumer_OnDoSharedMemoryFailure_Fails) {
    // arrange
    TsyncIdMappingsHandler mh;

    auto reader_mock = reader_factory_mock->Create(TSYNC_ID_MAPPING_SHMEM_FILENAME, TSYNC_ID_MAPPING_SHMEM_SIZE);
    auto raw_reader_mock = static_cast<SharedMemTimeBaseReaderMock*>(reader_mock.get());
    EXPECT_CALL(*reader_factory_mock, Create(::testing::_, ::testing::_)).WillOnce(::testing::Return(::testing::ByMove(std::move(reader_mock))));
    EXPECT_CALL(*raw_reader_mock, Read(::testing::An<uint32_t&>())).WillOnce(::testing::Return(false));

    // act
    auto r = mh.GetDomainNameForConsumer(kTimeConsumerNames[0]);

    // assert
    ASSERT_FALSE(r);
}

TEST_F(TsyncIdMappingsHandlerFixture, GetDomainNameForProvider_OnDoSharedMemoryFailure_Fails) {
    // arrange
    TsyncIdMappingsHandler mh;

    auto reader_mock = reader_factory_mock->Create(TSYNC_ID_MAPPING_SHMEM_FILENAME, TSYNC_ID_MAPPING_SHMEM_SIZE);
    auto raw_reader_mock = static_cast<SharedMemTimeBaseReaderMock*>(reader_mock.get());
    EXPECT_CALL(*reader_factory_mock, Create(::testing::_, ::testing::_)).WillOnce(::testing::Return(::testing::ByMove(std::move(reader_mock))));
    EXPECT_CALL(*raw_reader_mock, Read(::testing::An<uint32_t&>())).WillOnce(::testing::Return(false));

    // act
    auto r = mh.GetDomainNameForProvider(kTimeProviderNames[0]);

    // assert
    ASSERT_FALSE(r);
}

TEST_F(TsyncIdMappingsHandlerFixture, GetDomainIdForProvider_OnDoSharedMemoryFailure_Fails) {
    // arrange
    TsyncIdMappingsHandler mh;

    auto reader_mock = reader_factory_mock->Create(TSYNC_ID_MAPPING_SHMEM_FILENAME, TSYNC_ID_MAPPING_SHMEM_SIZE);
    auto raw_reader_mock = static_cast<SharedMemTimeBaseReaderMock*>(reader_mock.get());
    EXPECT_CALL(*reader_factory_mock, Create(::testing::_, ::testing::_)).WillOnce(::testing::Return(::testing::ByMove(std::move(reader_mock))));
    EXPECT_CALL(*raw_reader_mock, Read(::testing::An<uint32_t&>())).WillOnce(::testing::Return(false));

    // act
    auto r = mh.GetDomainIdForProvider(kTimeProviderNames[0]);

    // assert
    ASSERT_FALSE(r);
}


}  // namespace lib_tsyncidmappingshandler_ut
}  // namespace testing
