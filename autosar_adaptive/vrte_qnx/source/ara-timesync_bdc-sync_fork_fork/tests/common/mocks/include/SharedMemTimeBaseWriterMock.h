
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
#ifndef ARA_TSYNC_SHAREDMEMTIMEBASEWRITERMOCK_H_
#define ARA_TSYNC_SHAREDMEMTIMEBASEWRITERMOCK_H_

#include <gmock/gmock.h>

#include <functional>

#include "tsync-utility-lib/ITimeBaseAccessor.h"
#include "tsync-utility-lib/ITimeBaseWriter.h"
#include "tsync-utility-lib/TsyncReadWriteLock.h"

namespace ara {
namespace tsync {


class TsyncConsumerConfig;
class TsyncProviderConfig;
class SharedMemTimeBaseWriterMock : public ITimeBaseAccessor, public ITimeBaseWriter {
   public:
    SharedMemTimeBaseWriterMock(ara::core::StringView, std::size_t, bool) {
        ON_CALL(*this, GetAccessor()).WillByDefault(testing::ReturnRef(*this));
        ON_CALL(*this, Write(testing::An<uint32_t>())).WillByDefault(testing::Return(true));
        ON_CALL(*this, Write(testing::An<ara::core::StringView>())).WillByDefault(testing::Return(true));

        // Have most boolean methods return success by default
        ON_CALL(*this, Write(testing::An<std::uint8_t>())).
             WillByDefault(testing::Return(true));
        ON_CALL(*this, Write(testing::An<std::uint16_t>())).
             WillByDefault(testing::Return(true));
        ON_CALL(*this, Write(testing::An<std::uint64_t>())).
             WillByDefault(testing::Return(true));
        ON_CALL(*this, Write(testing::An<float>())).
             WillByDefault(testing::Return(true));
        ON_CALL(*this, Write(testing::An<double>())).
             WillByDefault(testing::Return(true));
        ON_CALL(*this, Write(testing::An<const ara::core::Span<const ara::core::Byte>&>())).
             WillByDefault(testing::Return(true));
        ON_CALL(*this, Write(testing::An<const ara::core::String&>())).
             WillByDefault(testing::Return(true));
        ON_CALL(*this, Write(testing::An<const TSync_TimeStampType&>())).
             WillByDefault(testing::Return(true));
        ON_CALL(*this, Write(testing::An<const TSync_VirtualLocalTimeType&>())).
             WillByDefault(testing::Return(true));
        ON_CALL(*this, Write(testing::An<const TSync_UserDataType&>())).
             WillByDefault(testing::Return(true));
        ON_CALL(*this, Write(testing::An<const TsyncTimeDomainConfig&>())).
             WillByDefault(testing::Return(true));
        ON_CALL(*this, Write(testing::An<const TsyncConsumerConfig&>())).
             WillByDefault(testing::Return(true));
        ON_CALL(*this, Write(testing::An<const TsyncProviderConfig&>())).
             WillByDefault(testing::Return(true));
        ON_CALL(*this, WriteDefaults()).
             WillByDefault(testing::Return(true));
        ON_CALL(*this, Skip(testing::_)).
             WillByDefault(testing::Return(true));
        ON_CALL(*this, SetPosition(testing::_)).
             WillByDefault(testing::Return(true));
        ON_CALL(*this, GetPosition()).
             WillByDefault(testing::Return(48));
        ON_CALL(*this, GetMaxSize()).
             WillByDefault(testing::Return(4096));


    };

     ~SharedMemTimeBaseWriterMock() {
        Close();
     };

    SharedMemTimeBaseWriterMock() = delete;
    SharedMemTimeBaseWriterMock(const SharedMemTimeBaseWriterMock&) = delete;
    SharedMemTimeBaseWriterMock& operator=(const SharedMemTimeBaseWriterMock&) = delete;

    // ITimeBaseAccessor
    MOCK_METHOD0(Open, void());
    MOCK_METHOD0(Close, void());
    MOCK_CONST_METHOD0(GetName, ara::core::StringView());
    MOCK_CONST_METHOD0(GetState, State());

    // ITimeBaseWriter
    MOCK_METHOD0(GetAccessor, ITimeBaseAccessor&());
    MOCK_METHOD1(Write, bool(std::uint8_t));
    MOCK_METHOD1(Write, bool(std::uint16_t));
    MOCK_METHOD1(Write, bool(std::uint32_t));
    MOCK_METHOD1(Write, bool(std::uint64_t));
    MOCK_METHOD1(Write, bool(std::int8_t));
    MOCK_METHOD1(Write, bool(std::int16_t));
    MOCK_METHOD1(Write, bool(std::int32_t));
    MOCK_METHOD1(Write, bool(std::int64_t));
    MOCK_METHOD1(Write, bool(float));
    MOCK_METHOD1(Write, bool(double));
    MOCK_METHOD1(Write, bool(const ara::core::Span<const ara::core::Byte>&));
    MOCK_METHOD1(Write, bool(const ara::core::String&));
    MOCK_METHOD1(Write, bool(ara::core::StringView));
    MOCK_METHOD1(Write, bool(const TSync_TimeStampType&));
    MOCK_METHOD1(Write, bool(const TSync_VirtualLocalTimeType&));
    MOCK_METHOD1(Write, bool(const TSync_UserDataType&));
    MOCK_METHOD1(Write,bool(const TsyncTimeDomainConfig&));
    MOCK_METHOD1(Write, bool(const TsyncConsumerConfig&));
    MOCK_METHOD1(Write, bool(const TsyncProviderConfig&));
    MOCK_METHOD0(WriteDefaults, bool());
    MOCK_METHOD1(Skip, bool(std::size_t));
    MOCK_METHOD1(SetPosition, bool(std::size_t));
    MOCK_CONST_METHOD0(GetPosition, std::size_t());
    MOCK_CONST_METHOD0(GetMaxSize, std::size_t());
    MOCK_METHOD0(lock, void());
    MOCK_METHOD0(unlock, void());
};

}  // namespace tsync
}  // namespace ara

#endif  // ARA_TSYNC_SHAREDMEMTIMEBASEWRITERMOCK_H_
