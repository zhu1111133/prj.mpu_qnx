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

/// @file         ucm/lib/pkg/mnf/swc_category_validator_mock.h
/// @brief        Mock for SwCCategoryValidator class in swc_category_validator.h
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY__UCM_APP_PKG_MNF__SWC_CATEGORY_VALIDATOR_MOCK_H_
#define UCM_AAP_LIBRARY__UCM_APP_PKG_MNF__SWC_CATEGORY_VALIDATOR_MOCK_H_

#ifndef UCMS_GMOCK_TESTING
#include "ucm/mock/sequence.h"
#else
#include "gmock/gmock.h"
#endif

#include "ucm/lib/pkg/mnf/swc_category_validator.h"
#include "ucm/lib/cfg/service.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace app {
namespace pkg {
namespace mnf {

#ifndef UCMS_GMOCK_TESTING

class SwCCategoryValidator final
    : public lib::pkg::mnf::SwCCategoryValidator
    , virtual protected ucm::mock::Sequence
{
public:
    explicit SwCCategoryValidator(bool, lib::cfg::Service&,
                                  lib::swc::db::Service&)
    {}

    SwCCategoryValidator(SwCCategoryValidator&&)      = delete;
    SwCCategoryValidator(const SwCCategoryValidator&) = delete;

    SwCCategoryValidator& operator=(SwCCategoryValidator&&)      = delete;
    SwCCategoryValidator& operator=(const SwCCategoryValidator&) = delete;

    virtual ~SwCCategoryValidator() = default;

    lib::err::Error
    validate(const lib::pkg::mnf::Manifest&) noexcept override
    {
        return pop<lib::err::Error>();
    }
};

#else

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Weffc++"

class SwCCategoryValidator_Mock
{
public:
    MOCK_METHOD(lib::err::Error, validate,
                (const lib::pkg::mnf::Manifest&), (noexcept));

    SwCCategoryValidator_Mock()
    {
        using ::testing::Return;
        ON_CALL(*this, validate(
                           ::testing::A<const lib::pkg::mnf::Manifest&>()))
            .WillByDefault(Return(lib::err::Error{lib::err::no_ara_error()}));
    }
};

#pragma GCC diagnostic pop

using SwCCategoryValidator_NiceMock =
    ::testing::NiceMock<SwCCategoryValidator_Mock>;
using SwCCategoryValidator_MockPtr =
    std::unique_ptr<SwCCategoryValidator_NiceMock>;
extern SwCCategoryValidator_MockPtr SwCCategoryValidator_mock;

class SwCCategoryValidator final : public lib::pkg::mnf::SwCCategoryValidator
{
public:
    static SwCCategoryValidator_MockPtr make_mock()
    {
        return std::make_unique<SwCCategoryValidator_NiceMock>();
    }

    static SwCCategoryValidator_Mock& mock()
    {
        return *SwCCategoryValidator_mock;
    }

public:
    explicit SwCCategoryValidator(bool is_db_init,
                                  lib::cfg::Service& cfg_service,
                                  lib::swc::db::Service&)
    {}

    SwCCategoryValidator(SwCCategoryValidator&&)      = delete;
    SwCCategoryValidator(const SwCCategoryValidator&) = delete;

    SwCCategoryValidator& operator=(SwCCategoryValidator&&)      = delete;
    SwCCategoryValidator& operator=(const SwCCategoryValidator&) = delete;

    ~SwCCategoryValidator() override = default;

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

#endif  // UCM_AAP_LIBRARY__UCM_APP_PKG_MNF__SWC_CATEGORY_VALIDATOR_MOCK_H_
