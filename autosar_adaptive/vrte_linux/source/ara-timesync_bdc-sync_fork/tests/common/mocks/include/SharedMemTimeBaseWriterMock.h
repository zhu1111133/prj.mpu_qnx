
// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2021-2022 by Robert Bosch GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
// =============================================================================

#ifndef ARA_TSYNC_SHAREDMEMTIMEBASEWRITERMOCK_H_
#define ARA_TSYNC_SHAREDMEMTIMEBASEWRITERMOCK_H_

#include <gmock/gmock.h>

#include <functional>

#include "internal/ITimeBaseAccessor.h"
#include "internal/ITimeBaseWriter.h"
#include "internal/TsyncReadWriteLock.h"

namespace ara {
namespace tsync {

class TsyncConsumerConfig;
class TsyncProviderConfig;
class SharedMemTimeBaseWriterMock final : public ITimeBaseAccessor, public ITimeBaseWriter {
   public:
    explicit SharedMemTimeBaseWriterMock(ara::core::StringView /*name*/, bool is_owner = false) {
        (void)is_owner;
    };
    ~SharedMemTimeBaseWriterMock(){};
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
    MOCK_METHOD1(Write, bool(const TSync_TimeStampType&));
    MOCK_METHOD1(Write, bool(const TSync_VirtualLocalTimeType&));
    MOCK_METHOD1(Write, bool(const TSync_UserDataType&));
    MOCK_METHOD1(Write, bool(const TsyncConsumerConfig&));
    MOCK_METHOD1(Write, bool(const TsyncProviderConfig&));
    MOCK_METHOD0(WriteDefaults, bool());
    MOCK_METHOD1(Skip, bool(std::size_t));
    MOCK_METHOD1(SetPosition, bool(std::size_t));
    MOCK_METHOD0(lock, void());
    MOCK_METHOD0(unlock, void());
};

}  // namespace tsync
}  // namespace ara

#endif  // ARA_TSYNC_SHAREDMEMTIMEBASEWRITERMOCK_H_
