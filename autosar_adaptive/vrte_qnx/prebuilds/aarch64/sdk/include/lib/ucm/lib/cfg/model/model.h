//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/lib/cfg/model/model.h
/// @brief
/// @copyright    Robert Bosch GmbH  and ETAS GmbH 2023
/// @author       Ashwin Kumar K VR
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_lib_cfg

#ifndef UCM_AAP_LIBRARY__UCM_LIB_CFG__MODELFBS_H_
#define UCM_AAP_LIBRARY__UCM_LIB_CFG__MODELFBS_H_

#include "ucm/lib/cfg/fbs/flat_cfg.h"
#include "ucm/lib/err/error.h"
#include "ucm/lib/fun/string_view.h"
#include "ucm/lib/cfg/model/autosar_settings.h"
#include "ucm/lib/cfg/model/extended_settings.h"
#include "ucm/lib/cfg/model/security_settings.h"
#include "ucm/lib/dev/device.h"

/// @addtogroup bosch_vrte_ucm_lib_cfg
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace cfg {

/// @class Model model.h ucm/lib/cfg/model/model.h
/// @ingroup bosch_vrte_ucm_lib_cfg
/// @brief
///

class Model final
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test_ucm_lib_cfg_model_model,
                is_loaded_returns_true_when_valid);
    FRIEND_TEST(Test_ucm_lib_cfg_model_model,
                is_loaded_returns_false_when_invalid);
    FRIEND_TEST(Test_ucm_lib_cfg_model_model,
                function_cluster_returns_empty_string_when_null);
    FRIEND_TEST(Test_ucm_lib_cfg_model_model,
                function_cluster_returns_correct_value);
    FRIEND_TEST(Test_ucm_lib_cfg_model_model,
                version_major_returns_correct_value);
    FRIEND_TEST(Test_ucm_lib_cfg_model_model,
                version_minor_returns_correct_value);
    FRIEND_TEST(Test_ucm_lib_cfg_model_model,
                autosar_settings_returns_correct_value);
    FRIEND_TEST(Test_ucm_lib_cfg_model_model,
                extended_settings_returns_correct_value);
    FRIEND_TEST(Test_ucm_lib_cfg_model_model,
                security_settings_returns_correct_value);
    FRIEND_TEST(Test_ucm_lib_cfg_model_model, images_returns_correct_value);
    FRIEND_TEST(Test_ucm_lib_cfg_model_model,
                device_specs_returns_empty_vector_when_null);
    FRIEND_TEST(Test_ucm_lib_cfg_model_model, flatcfg_returns_correct_value);
    FRIEND_TEST(Test_ucm_lib_cfg_model_model,
                device_specs_returns_correct_values);
    FRIEND_TEST(Test_ucm_lib_cfg_model_model,
                device_specs_returns_empty_vector_when_extended_settings_null);
    FRIEND_TEST(Test_ucm_lib_cfg_model_model,
                device_specs_returns_empty_vector_when_devices_null);
#endif

public:
    using FBuffType  = ucm::lib::cfg::fbs::Flatcfg;
    using EcuCfgType = FBuffType::EcuCfgType;

    explicit Model() noexcept;

    explicit Model(FBuffType&& buff) noexcept;

    Model(Model&&)      = default;
    Model(const Model&) = delete;

    Model& operator=(Model&&)      = default;
    Model& operator=(const Model&) = delete;

    ~Model() = default;

    /// @brief validates function cluster name, AutosarSettings, and ExtendedSettings.
    ///
    /// This method performs checks to ensure the validity of the Model:
    /// - Checks if the underlying Flatbuffer object is valid
    /// - Checks if the function cluster name is set and if it's equal to "UCMS"
    /// - Validates the presence of AutosarSettings and ExtendedSettings
    ///
    /// @return Error object containing information about the success or failure of parsing:
    ///         - lib::err::ARACode::OperationNotPermitted if an invalid state is detected
    ///         - lib::err::ARACode::Ok if parsing is successful
    bool is_loaded() const noexcept;

    /// @brief Retrieves the function cluster string
    /// @return function cluster as a string view
    lib::fun::string_view function_cluster() const noexcept;

    /// @brief Retrieves the major version number
    /// @return major version number as a uint8_t
    uint8_t version_major() const noexcept;

    /// @brief Retrieves the minor version number
    /// @return minor version number as a uint8_t
    uint8_t version_minor() const noexcept;

    /// @brief Retrieves the AUTOSAR settings
    /// @return AutosarSettings object
    AutosarSettings autosar_settings() const noexcept;

    /// @brief Retrieves the extended settings
    /// @return ExtendedSettings object
    ExtendedSettings extended_settings() const noexcept;

    /// @brief Retrieves the security settings
    /// @return SecuritySettings object
    SecuritySettings security_settings() const noexcept;

    /// @brief Retrieves the image specifications
    /// @return vector of Image specifications
    ImagesList images() const noexcept;

    /// @brief Retrieves the device specifications
    /// @return vector of Device specifications
    fun::vector<lib::dev::Device::Specs> device_specs() const noexcept;

    const EcuCfgType& flatcfg() const noexcept;

private:
    FBuffType fb_ucm_{};
    bool valid_{false};
    bool flag{false};
};

/// @}

}  // namespace cfg
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY__UCM_LIB_CFG__MODELFBS_H_
