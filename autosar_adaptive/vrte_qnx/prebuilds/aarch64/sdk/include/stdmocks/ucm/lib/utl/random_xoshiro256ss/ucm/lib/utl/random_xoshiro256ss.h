// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2024 by ETAS GmbH. All rights reserved.
//
//  This file is property of ETAS GmbH.
//  Any unauthorized copy, use or distribution is an offensive act
//  against international law and may be prosecuted under federal law.
//  Its content is company confidential.
// =============================================================================

/// @file         ucm/lib/utl/random_xoshiro256ss.h
/// @brief
/// @copyright    ETAS GmbH 2024
/// @author       Arthur Pichlkostner
/// @version
/// @remarks

#ifndef UCMS_PLATFORM__UCM_LIB_UTL__RANDOM_XOSHIRO256SS_H_
#define UCMS_PLATFORM__UCM_LIB_UTL__RANDOM_XOSHIRO256SS_H_

#include "gmock/gmock.h"

#include "ucm/lib/fun/result.h"
#include "ucm/lib/err/error.h"
#include "ucm/lib/types.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace utl {

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Weffc++"
class RandomXoshiro256ss_Mock
{
    using Error = lib::err::Error;

public:
    using RandomStateType = std::array<uint64_t, 4>;

public:
    MOCK_METHOD(lib::err::Error, init, (), (noexcept));
    MOCK_METHOD(lib::err::Error, init, (RandomStateType&), (noexcept));
    MOCK_METHOD((lib::fun::Result<uint32_t, lib::err::Error>), generate_u32, (),
                (noexcept));
    MOCK_METHOD((lib::fun::Result<uint64_t, lib::err::Error>), generate_u64, (),
                (noexcept));
    MOCK_METHOD((lib::fun::Result<uint32_t, lib::err::Error>), generate,
                (uint32_t, uint32_t), (noexcept));
    MOCK_METHOD((lib::fun::Result<uint64_t, lib::err::Error>), generate,
                (uint64_t, uint64_t), (noexcept));

    RandomXoshiro256ss_Mock()
    {
        using ::testing::_;
        using ::testing::Return;
        using ::testing::ReturnRef;
        ON_CALL(*this, init())
            .WillByDefault(
                Return(lib::err::Error(lib::err::UCMCode::kSuccess)));
        ON_CALL(*this, init(_))
            .WillByDefault(
                Return(lib::err::Error(lib::err::UCMCode::kSuccess)));
        ON_CALL(*this, generate_u32())
            .WillByDefault(Return(lib::fun::Result<uint32_t, Error>(1)));
        ON_CALL(*this, generate_u64())
            .WillByDefault(Return(lib::fun::Result<uint64_t, Error>(1)));
        ON_CALL(*this, generate(testing::Matcher<uint32_t>(),
                                testing::Matcher<uint32_t>()))
            .WillByDefault(Return(lib::fun::Result<uint32_t, Error>(1)));
        ON_CALL(*this, generate(testing::Matcher<uint64_t>(),
                                testing::Matcher<uint64_t>()))
            .WillByDefault(Return(lib::fun::Result<uint64_t, Error>(1)));
    }
};
#pragma GCC diagnostic pop

using RandomXoshiro256ss_NiceMock =
    ::testing::NiceMock<RandomXoshiro256ss_Mock>;
using RandomXoshiro256ss_MockPtr = std::unique_ptr<RandomXoshiro256ss_NiceMock>;
extern RandomXoshiro256ss_MockPtr RandomXoshiro256ss_mock;

class RandomXoshiro256ss final
{
    using Error = lib::err::Error;

public:
    static RandomXoshiro256ss_MockPtr make_mock()
    {
        return std::make_unique<RandomXoshiro256ss_NiceMock>();
    }

    static RandomXoshiro256ss_Mock& mock() { return *RandomXoshiro256ss_mock; }

public:
    // enum class with state
    enum class State
    {
        kInit,
        kReady
    };

    using RandomStateType = std::array<uint64_t, 4>;

public:
    RandomXoshiro256ss() noexcept          = default;
    virtual ~RandomXoshiro256ss() noexcept = default;

    lib::err::Error init() noexcept { return mock().init(); };
    lib::err::Error init(RandomStateType& seed) noexcept
    {
        return mock().init(seed);
    }
    lib::fun::Result<uint32_t, lib::err::Error> generate_u32() noexcept
    {
        return mock().generate_u32();
    };
    lib::fun::Result<uint64_t, lib::err::Error> generate_u64() noexcept
    {
        return mock().generate_u64();
    };
    template <typename T,
              std::enable_if_t<std::is_integral<T>::value, bool> = true>
    lib::fun::Result<T, lib::err::Error> generate(T min, T max) noexcept
    {
        return mock().generate(min, max);
    }
};

}  // namespace utl
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCMS_PLATFORM__UCM_LIB_UTL__RANDOM_XOSHIRO256SS_H_
