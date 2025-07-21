//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2024-2025 by ETAS GmbH. All rights reserved.
//
// This file is property of ETAS GmbH.
// Any unauthorized copy, use or distribution is an offensive act
// against international law and may be prosecuted under federal law.
// Its content is company confidential.
//==============================================================================

/// @file         ucm/app/pkg/mnf/swp_delta_validator_mock.h
/// @brief        Mock for SwPkgDeltaValidator class in swp_delta_validator.h
/// @version
/// @remarks

#ifndef UCMS_PLATFORM__UCM_APP_PKG_MNF__SWP_DELTA_VALIDATOR_H_
#define UCMS_PLATFORM__UCM_APP_PKG_MNF__SWP_DELTA_VALIDATOR_H_

#ifndef UCMS_GMOCK_TESTING
#include "ucm/mock/sequence.h"
#else
#include "gmock/gmock.h"
#endif

#include "ucm/lib/pkg/mnf/swp_delta_validator.h"
#include "ucm/lib/cfg/service.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace app {
namespace pkg {
namespace mnf {

#ifndef UCMS_GMOCK_TESTING

class SwPkgDeltaValidator final
    : public lib::pkg::mnf::SwPkgDeltaValidator
    , virtual protected ucm::mock::Sequence
{
public:
    explicit SwPkgDeltaValidator(lib::swc::db::Service&)
    {}

    SwPkgDeltaValidator(SwPkgDeltaValidator&&)      = delete;
    SwPkgDeltaValidator(const SwPkgDeltaValidator&) = delete;

    SwPkgDeltaValidator& operator=(SwPkgDeltaValidator&&)      = delete;
    SwPkgDeltaValidator& operator=(const SwPkgDeltaValidator&) = delete;

    virtual ~SwPkgDeltaValidator() = default;

    lib::err::Error
    validate(const lib::pkg::mnf::Manifest&) noexcept override
    {
        return pop<lib::err::Error>();
    }
};

#else

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Weffc++"

class SwPkgDeltaValidator_Mock
{
public:
    MOCK_METHOD(lib::err::Error, validate,
                (const lib::pkg::mnf::Manifest&), (noexcept));

    SwPkgDeltaValidator_Mock()
    {
        using ::testing::Return;
        ON_CALL(*this, validate(
                           ::testing::A<const lib::pkg::mnf::Manifest&>()))
            .WillByDefault(Return(lib::err::Error{lib::err::no_ara_error()}));
    }
};

#pragma GCC diagnostic pop

using SwPkgDeltaValidator_NiceMock =
    ::testing::NiceMock<SwPkgDeltaValidator_Mock>;
using SwPkgDeltaValidator_MockPtr =
    std::unique_ptr<SwPkgDeltaValidator_NiceMock>;
extern SwPkgDeltaValidator_MockPtr SwPkgDeltaValidator_mock;

class SwPkgDeltaValidator final : public lib::pkg::mnf::SwPkgDeltaValidator
{
public:
    static SwPkgDeltaValidator_MockPtr make_mock()
    {
        return std::make_unique<SwPkgDeltaValidator_NiceMock>();
    }

    static SwPkgDeltaValidator_Mock& mock()
    {
        return *SwPkgDeltaValidator_mock;
    }

public:
    explicit SwPkgDeltaValidator(lib::swc::db::Service&)
    {}

    SwPkgDeltaValidator(SwPkgDeltaValidator&&)      = delete;
    SwPkgDeltaValidator(const SwPkgDeltaValidator&) = delete;

    SwPkgDeltaValidator& operator=(SwPkgDeltaValidator&&)      = delete;
    SwPkgDeltaValidator& operator=(const SwPkgDeltaValidator&) = delete;

    ~SwPkgDeltaValidator() override = default;

    lib::err::Error validate(
        const lib::pkg::mnf::Manifest& manifest) noexcept override
    {
        return mock().validate(manifest);
    }
};

#endif

}  // namespace mnf
}  // namespace pkg
}  // namespace app
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCMS_PLATFORM__UCM_APP_PKG_MNF__SWP_DELTA_VALIDATOR_H_
