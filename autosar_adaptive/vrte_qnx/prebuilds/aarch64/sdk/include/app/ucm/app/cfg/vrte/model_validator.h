//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2024 by ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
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

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/cfg/validator.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace app {
namespace cfg {
namespace vrte {

class ModelValidator final : public lib::cfg::Validator
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_app_cfg_vrte__ModelValidator,
                ValidateFunctionCluster_NameNotSet);
    FRIEND_TEST(Test__ucm_app_cfg_vrte__ModelValidator,
                ValidateFunctionCluster_InvalidName);
    FRIEND_TEST(Test__ucm_app_cfg_vrte__ModelValidator,
                ValidateFunctionCluster_ValidName);
    FRIEND_TEST(Test__ucm_app_cfg_vrte__ModelValidator,
                ValidateAutosarSettings_NullPointer);
    FRIEND_TEST(Test__ucm_app_cfg_vrte__ModelValidator,
                ValidateAutosarSettings_InvalidSize);
    FRIEND_TEST(Test__ucm_app_cfg_vrte__ModelValidator,
                ValidateAutosarSettings_Valid);
    FRIEND_TEST(Test__ucm_app_cfg_vrte__ModelValidator,
                ValidateCryptoCertificate_NullPointer);
    FRIEND_TEST(Test__ucm_app_cfg_vrte__ModelValidator,
                ValidateCryptoCertificate_Valid);
    FRIEND_TEST(Test__ucm_app_cfg_vrte__ModelValidator,
                ValidateCryptoProvider_NullPointer);
    FRIEND_TEST(Test__ucm_app_cfg_vrte__ModelValidator,
                ValidateCryptoProvider_Valid);
    FRIEND_TEST(Test__ucm_app_cfg_vrte__ModelValidator,
                ValidateExtendedSettings_NullPointer);
    FRIEND_TEST(Test__ucm_app_cfg_vrte__ModelValidator,
                ValidateExtendedSettings_InvalidSize);
    FRIEND_TEST(Test__ucm_app_cfg_vrte__ModelValidator,
                ValidateExtendedSettings_Valid);
    FRIEND_TEST(Test__ucm_app_cfg_vrte__ModelValidator,
                ValidateExtendedSettings_ValidatorError);
#endif

public:
    ~ModelValidator() override = default;

    lib::err::Error operator()(const lib::cfg::Model& model) noexcept override;

    ModelValidator() = default;

    ModelValidator(ModelValidator&&) noexcept   = delete;
    ModelValidator& operator=(ModelValidator&&) = delete;

    ModelValidator(const ModelValidator&)            = delete;
    ModelValidator& operator=(const ModelValidator&) = delete;

private:
    lib::err::Error
    validate_function_cluster(const lib::cfg::Model& model) const noexcept;
    lib::err::Error
    validate_autosar_settings(const lib::cfg::Model& model) const noexcept;
    lib::err::Error
    validate_extended_settings(const lib::cfg::Model& model) const noexcept;
    lib::err::Error
    validate_crypto_certificate(const lib::cfg::Model& model) const noexcept;
    lib::err::Error
    validate_crypto_provider(const lib::cfg::Model& model) const noexcept;
};

}  // namespace vrte
}  // namespace cfg
}  // namespace app
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY__UCM_APP_CFG_VRTE__MODEL_VALIDATOR_H_
