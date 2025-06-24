//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2024 by ETAS GmbH. All rights reserved.
//
// This file is property of ETAS GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/app/cfg/vrte/model_validator.h
/// @brief
/// @copyright    ETAS GmbH 2024
/// @author       Maurizio Lanza
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY__UCM_APP_CFG_VRTE__MODEL_VALIDATOR_H_
#define UCM_AAP_LIBRARY__UCM_APP_CFG_VRTE__MODEL_VALIDATOR_H_

#ifndef UCMS_GMOCK_TESTING
#include "ucm/mock/sequence.h"
#else
#include "gmock/gmock.h"
#endif

#include "ucm/lib/cfg/validator.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace app {
namespace cfg {
namespace vrte {

#ifndef UCMS_GMOCK_TESTING
class ModelValidator final
    : public lib::cfg::Validator
    , virtual protected ucm::mock::Sequence
{

public:
    explicit ModelValidator() = default;

    ModelValidator(ModelValidator&&)      = delete;
    ModelValidator(const ModelValidator&) = delete;

    ModelValidator& operator=(ModelValidator&&)      = delete;
    ModelValidator& operator=(const ModelValidator&) = delete;

    ~ModelValidator() = default;

    lib::err::Error operator()(const lib::cfg::Model&) noexcept override
    {
        return pop<lib::err::Error>();
    }
};
#else

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Weffc++"

class ModelValidator_Mock
{
public:
    MOCK_METHOD(lib::err::Error, operator_par, (), (noexcept));

    ModelValidator_Mock()
    {
        ON_CALL(*this, operator_par())
            .WillByDefault(Return(lib::err::Error{lib::err::no_ara_error()}));
    }
};
#pragma GCC diagnostic pop

using ModelValidator_NiceMock = ::testing::NiceMock<ModelValidator_Mock>;
using ModelValidator_MockPtr  = std::unique_ptr<ModelValidator_NiceMock>;
extern ModelValidator_MockPtr ModelValidator_mock;

class ModelValidator final : public lib::cfg::Validator
{
public:
    static ModelValidator_MockPtr make_mock()
    {
        return std::make_unique<ModelValidator_NiceMock>();
    }

    static ModelValidator_Mock& mock() { return *ModelValidator_mock; }

public:
    explicit ModelValidator() = default;

    ModelValidator(ModelValidator&&)      = delete;
    ModelValidator(const ModelValidator&) = delete;

    ModelValidator& operator=(ModelValidator&&)      = delete;
    ModelValidator& operator=(const ModelValidator&) = delete;

    ~ModelValidator() = default;

    lib::err::Error operator()(const lib::cfg::Model&) noexcept override
    {
        return mock().operator_par();
    }
};
#endif

}  // namespace vrte
}  // namespace cfg
}  // namespace app
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY__UCM_APP_CFG_VRTE__MODEL_VALIDATOR_H_
