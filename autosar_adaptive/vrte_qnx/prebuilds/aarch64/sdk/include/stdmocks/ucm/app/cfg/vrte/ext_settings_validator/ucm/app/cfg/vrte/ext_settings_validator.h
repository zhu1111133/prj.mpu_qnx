//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2024 by ETAS GmbH. All rights reserved.
//
// This file is property of ETAS GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/app/cfg/vrte/ext_settings_validator.h
/// @brief
/// @copyright    ETAS GmbH 2024
/// @author       Maurizio Lanza
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY__UCM_APP_CFG_VRTE__EXT_SETTINGS_VALIDATOR_H_
#define UCM_AAP_LIBRARY__UCM_APP_CFG_VRTE__EXT_SETTINGS_VALIDATOR_H_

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
class ExtendedSettingsValidator final : public lib::cfg::Validator, virtual protected ucm::mock::Sequence
{

public:
    explicit ExtendedSettingsValidator() = default;

    ExtendedSettingsValidator(ExtendedSettingsValidator&&)      = delete;
    ExtendedSettingsValidator(const ExtendedSettingsValidator&) = delete;

    ExtendedSettingsValidator& operator=(ExtendedSettingsValidator&&)      = delete;
    ExtendedSettingsValidator& operator=(const ExtendedSettingsValidator&) = delete;

    ~ExtendedSettingsValidator() = default;
    
    lib::err::Error operator()(const lib::cfg::ExtendedSettingsValidator& ext_settings) noexcept override{
        return pop<err::Error>();
    }
};
#else

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Weffc++"

class ExtendedSettingsValidator_Mock{
public:
    MOCK_METHOD(lib::err::Error, operator_par, (), (noexcept));
    
    ExtendedSettingsValidator_Mock(){
        using ::testing::Return;
        using ::testing::ReturnRef;
        ON_CALL(*this, operator_par())
            .WillByDefault(Return(lib::err::Error{lib::err::no_ara_error()}));
    }
};
#pragma GCC diagnostic pop

using ExtendedSettingsValidator_NiceMock = ::testing::NiceMock<ExtendedSettingsValidator_Mock>;
using ExtendedSettingsValidator_MockPtr  = std::unique_ptr<ExtendedSettingsValidator_NiceMock>;
extern ExtendedSettingsValidator_MockPtr ExtendedSettingsValidator_mock;


class ExtendedSettingsValidator final : public lib::cfg::Validator
{
public:
    static ExtendedSettingsValidator_MockPtr make_mock()
    {
        return std::make_unique<ExtendedSettingsValidator_NiceMock>();
    }
    
    static ExtendedSettingsValidator_Mock& mock() { return *ExtendedSettingsValidator_mock; }
    
public:
    explicit ExtendedSettingsValidator() = default;

    ExtendedSettingsValidator(ExtendedSettingsValidator&&)      = delete;
    ExtendedSettingsValidator(const ExtendedSettingsValidator&) = delete;

    ExtendedSettingsValidator& operator=(ExtendedSettingsValidator&&)      = delete;
    ExtendedSettingsValidator& operator=(const ExtendedSettingsValidator&) = delete;

    ~ExtendedSettingsValidator() override = default;
    
    lib::err::Error operator()(const lib::cfg::Model&) noexcept override{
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

#endif  // UCM_AAP_LIBRARY__UCM_APP_CFG_VRTE__EXT_SETTINGS_VALIDATOR_H_
