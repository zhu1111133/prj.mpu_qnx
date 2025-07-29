//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2025 by ETAS GmbH. All rights reserved.
//
// This file is property of ETAS GmbH.
// Any unauthorized copy, use or distribution is an offensive act
// against international law and may be prosecuted under federal law.
// Its content is company confidential.
//==============================================================================

/// @file         ucm/lib/pkg/mnf/update_manifest_validator.h
/// @brief        Mock for UpdateManifestValidator class in update_manifest_validator.h
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY__UCM_LIB_PKG_MNF__UPDATE_MANIFEST_VALIDATOR_H_
#define UCM_AAP_LIBRARY__UCM_LIB_PKG_MNF__UPDATE_MANIFEST_VALIDATOR_H_

#ifndef UCMS_GMOCK_TESTING
#include "ucm/mock/sequence.h"
#else
#include "gmock/gmock.h"
#endif

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace pkg {
namespace mnf {

#ifndef UCMS_GMOCK_TESTING

class UpdateManifestValidator : virtual protected ucm::mock::Sequence
{
public:
    explicit UpdateManifestValidator() = default;

    UpdateManifestValidator(UpdateManifestValidator&&)      = delete;
    UpdateManifestValidator(const UpdateManifestValidator&) = delete;

    UpdateManifestValidator& operator=(UpdateManifestValidator&&)      = delete;
    UpdateManifestValidator& operator=(const UpdateManifestValidator&) = delete;

    virtual ~UpdateManifestValidator() = default;

    virtual lib::err::Error
    validate(const lib::pkg::mnf::Manifest& manifest) noexcept = 0;

    virtual lib::err::Error
    validate_swc_category(const lib::pkg::mnf::Manifest& manifest) noexcept = 0;

    virtual lib::err::Error
    validate_swp_delta(const lib::pkg::mnf::Manifest& manifest) noexcept = 0;
};

#else

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Weffc++"

class UpdateManifestValidator_Mock
{
public:
    MOCK_METHOD(lib::err::Error, validate, (const lib::pkg::mnf::Manifest&),
                (noexcept));
    MOCK_METHOD(lib::err::Error, validate_swc_category,
                (const lib::pkg::mnf::Manifest&), (noexcept));
    MOCK_METHOD(lib::err::Error, validate_swp_delta,
                (const lib::pkg::mnf::Manifest&), (noexcept));

    UpdateManifestValidator_Mock()
    {
        using ::testing::Return;
        ON_CALL(*this, validate(::testing::A<const lib::pkg::mnf::Manifest&>()))
            .WillByDefault(Return(lib::err::Error{lib::err::no_ara_error()}));
        ON_CALL(*this, validate_swc_category(
                           ::testing::A<const lib::pkg::mnf::Manifest&>()))
            .WillByDefault(Return(lib::err::Error{lib::err::no_ara_error()}));
        ON_CALL(*this, validate_swp_delta(
                           ::testing::A<const lib::pkg::mnf::Manifest&>()))
            .WillByDefault(Return(lib::err::Error{lib::err::no_ara_error()}));
    }
};

#pragma GCC diagnostic pop

using UpdateManifestValidator_NiceMock =
    ::testing::NiceMock<UpdateManifestValidator_Mock>;
using UpdateManifestValidator_MockPtr =
    std::unique_ptr<UpdateManifestValidator_NiceMock>;
extern UpdateManifestValidator_MockPtr UpdateManifestValidator_mock;

class UpdateManifestValidator final
{
public:
    static UpdateManifestValidator_MockPtr make_mock()
    {
        return std::make_unique<UpdateManifestValidator_NiceMock>();
    }

    static UpdateManifestValidator_Mock& mock()
    {
        return *UpdateManifestValidator_mock;
    }

public:
    explicit UpdateManifestValidator() = default;

    UpdateManifestValidator(UpdateManifestValidator&&)      = delete;
    UpdateManifestValidator(const UpdateManifestValidator&) = delete;

    UpdateManifestValidator& operator=(UpdateManifestValidator&&)      = delete;
    UpdateManifestValidator& operator=(const UpdateManifestValidator&) = delete;

    ~UpdateManifestValidator() override = default;

    lib::err::Error
    validate(const lib::pkg::mnf::Manifest& manifest) noexcept override
    {
        return mock().validate(manifest);
    }

    lib::err::Error validate_swc_category(
        const lib::pkg::mnf::Manifest& manifest) noexcept override
    {
        return mock().validate_swc_category(manifest);
    }

    lib::err::Error validate_swp_delta(
        const lib::pkg::mnf::Manifest& manifest) noexcept override
    {
        return mock().validate_swp_delta(manifest);
    }
};

#endif

}  // namespace mnf
}  // namespace pkg
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY__UCM_LIB_PKG_MNF__UPDATE_MANIFEST_VALIDATOR_H_
