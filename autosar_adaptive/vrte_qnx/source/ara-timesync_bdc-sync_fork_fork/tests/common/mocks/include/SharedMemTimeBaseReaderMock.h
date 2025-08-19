// =============================================================================================
//  C O P Y R I G H T
// ---------------------------------------------------------------------------------------------
//  Copyright (c) 2021-2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as well as the communication of
// its contents to others without express authorization is prohibited. Offenders will be held
// liable for the payment of damages. All rights reserved in the event of the grant of a patent,
// utility model or design.
// =============================================================================================
#ifndef ARA_TSYNC_SHAREDMEMTIMEBASEREADERMOCK_H_
#define ARA_TSYNC_SHAREDMEMTIMEBASEREADERMOCK_H_

#include <gmock/gmock.h>

#include "SharedMemTimeBaseReaderMock.h"
#include "tsync-utility-lib/ITimeBaseAccessor.h"
#include "tsync-utility-lib/ITimeBaseReader.h"
#include "internal/TsyncConfigTypes.h"

namespace ara {
namespace tsync {

class TsyncConsumerConfig;
class TsyncProviderConfig;

class SharedMemTimeBaseReaderMock : public ITimeBaseAccessor, public ITimeBaseReader {
   public:
    explicit SharedMemTimeBaseReaderMock(ara::core::StringView /*name*/, uint32_t /* max_size */) noexcept {

        // Little hack to help with the TSyncWorker UTs.
        // The only purpose of this is to set the global sync status bit.
        // This can always be overwritten by individual tests.
        static uint8_t u8_dat = 0x08;
        ON_CALL(*this, Read(testing::An<uint8_t&>())).
            WillByDefault(testing::DoAll(testing::SetArgReferee<0>(u8_dat), testing::Return(true)));
        
        // config injection
        reader_mock_cfg_.consumer_config.time_slave_config.is_valid = true;
        ON_CALL(*this, Read(testing::An<TsyncTimeDomainConfig&>())).
             WillByDefault(testing::DoAll(testing::SetArgReferee<0>(reader_mock_cfg_), testing::Return(true)));

        ON_CALL(*this, GetAccessor()).WillByDefault(testing::ReturnRef(*this));

        // Have most boolean methods return success by default
        ON_CALL(*this, Read(testing::An<std::uint16_t&>())).
             WillByDefault(testing::Return(true));
        ON_CALL(*this, Read(testing::An<std::uint32_t&>())).
             WillByDefault(testing::Return(true));
        ON_CALL(*this, Read(testing::An<std::uint64_t&>())).
             WillByDefault(testing::Return(true));
        ON_CALL(*this, Read(testing::An<float&>())).
             WillByDefault(testing::Return(true));
        ON_CALL(*this, Read(testing::An<double&>())).
             WillByDefault(testing::Return(true));
        ON_CALL(*this, Read(testing::An<ara::core::Span<const ara::core::Byte>&>())).
             WillByDefault(testing::Return(true));
        ON_CALL(*this, Read(testing::An<ara::core::String&>())).
             WillByDefault(testing::Return(true));
        ON_CALL(*this, Read(testing::An<ara::core::StringView&>())).
             WillByDefault(testing::Return(true));
        ON_CALL(*this, Read(testing::An<TSync_TimeStampType&>())).
             WillByDefault(testing::Return(true));
        ON_CALL(*this, Read(testing::An<TSync_VirtualLocalTimeType&>())).
             WillByDefault(testing::Return(true));
        ON_CALL(*this, Read(testing::An<TSync_UserDataType&>())).
             WillByDefault(testing::Return(true));
        ON_CALL(*this, Read(testing::An<TsyncConsumerConfig&>())).
             WillByDefault(testing::Return(true));
        ON_CALL(*this, Read(testing::An<TsyncProviderConfig&>())).
             WillByDefault(testing::Return(true));
        ON_CALL(*this, Skip(testing::_)).
             WillByDefault(testing::Return(true));
        ON_CALL(*this, SetPosition(testing::_)).
             WillByDefault(testing::Return(true));
        ON_CALL(*this, GetPosition()).
             WillByDefault(testing::Return(48));
        ON_CALL(*this, GetMaxSize()).
             WillByDefault(testing::Return(4096));

    }
    ~SharedMemTimeBaseReaderMock() noexcept {
       Close();
    }
    SharedMemTimeBaseReaderMock() = delete;
    SharedMemTimeBaseReaderMock(const SharedMemTimeBaseReaderMock&) = delete;
    SharedMemTimeBaseReaderMock& operator=(const SharedMemTimeBaseReaderMock&) = delete;

    // ITimeBaseAccessor
    MOCK_METHOD0(Open, void());
    MOCK_METHOD0(Close, void());
    MOCK_CONST_METHOD0(GetName, ara::core::StringView());
    MOCK_CONST_METHOD0(GetState, State());

    // ITimeBaseReader
    MOCK_METHOD0(GetAccessor, ITimeBaseAccessor&());

    MOCK_METHOD1(Read, bool(std::uint8_t&));
    MOCK_METHOD1(Read, bool(std::uint16_t&));
    MOCK_METHOD1(Read, bool(std::uint32_t&));
    MOCK_METHOD1(Read, bool(std::uint64_t&));
    MOCK_METHOD1(Read, bool(std::int8_t&));
    MOCK_METHOD1(Read, bool(std::int16_t&));
    MOCK_METHOD1(Read, bool(std::int32_t&));
    MOCK_METHOD1(Read, bool(std::int64_t&));
    MOCK_METHOD1(Read, bool(float&));
    MOCK_METHOD1(Read, bool(double&));
    MOCK_METHOD1(Read, bool(ara::core::Span<const ara::core::Byte>&));
    MOCK_METHOD1(Read, bool(ara::core::String&));
    MOCK_METHOD1(Read, bool(ara::core::StringView&));
    MOCK_METHOD2(Read, bool(void**, std::size_t));
    MOCK_METHOD1(Read, bool(TSync_TimeStampType&));
    MOCK_METHOD1(Read, bool(TSync_VirtualLocalTimeType&));
    MOCK_METHOD1(Read, bool(TSync_UserDataType&));
    MOCK_METHOD1(Read, bool(TsyncTimeDomainConfig&));
    MOCK_METHOD1(Read, bool(TsyncConsumerConfig&));
    MOCK_METHOD1(Read, bool(TsyncProviderConfig&));
    MOCK_METHOD1(Skip, bool(std::size_t));
    MOCK_METHOD1(SetPosition, bool(std::size_t));
    MOCK_CONST_METHOD0(GetPosition, std::size_t());
    MOCK_CONST_METHOD0(GetMaxSize, std::size_t());
    MOCK_METHOD0(lock, void());
    MOCK_METHOD0(unlock, void());

private:
     TsyncTimeDomainConfig reader_mock_cfg_;    
};

}  // namespace tsync
}  // namespace ara

#endif  // ARA_TSYNC_SHAREDMEMTIMEBASEREADERMOCK_H_
