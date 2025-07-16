// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2025 by ETAS GmbH. All rights reserved.
//
//  The reproduction, distribution and utilization of this file as
//  well as the communication of its contents to others without express
//  authorization is prohibited. Offenders will be held liable for the
//  payment of damages. All rights reserved in the event of the grant
//  of a patent, utility model or design.
// =============================================================================

/// @file         ucm/app/cfg/vrte/ext_settings_validator.h
/// @brief
/// @copyright    ETAS GmbH 2025
/// @author       Maurizio Lanza
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY__UCM_APP_CFG_VRTE__EXT_SETTINGS_VALIDATOR_H_
#define UCM_AAP_LIBRARY__UCM_APP_CFG_VRTE__EXT_SETTINGS_VALIDATOR_H_

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/cfg/validator.h"
#include "ucm/lib/fun/result.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace app {
namespace cfg {
namespace vrte {

class ExtendedSettingsValidator final : public lib::cfg::Validator
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_app_cfg_vrte__ExtendedSettingsValidator,
                ValidateGeneral_NullPtr);
    FRIEND_TEST(Test__ucm_app_cfg_vrte__ExtendedSettingsValidator,
                ValidateGeneral_InvalidSize);
    FRIEND_TEST(Test__ucm_app_cfg_vrte__ExtendedSettingsValidator,
                ValidateGeneral_ValidPaths);
    FRIEND_TEST(Test__ucm_app_cfg_vrte__ExtendedSettingsValidator,
                ValidateGeneral_InvalidPaths);
    FRIEND_TEST(Test__ucm_app_cfg_vrte__ExtendedSettingsValidator,
                ValidateGeneral_DepUpdMgmtEmpty);
    FRIEND_TEST(Test__ucm_app_cfg_vrte__ExtendedSettingsValidator,
                ValidateGeneral_DepUpdMgmtNull);
    FRIEND_TEST(Test__ucm_app_cfg_vrte__ExtendedSettingsValidator,
                ValidateGeneral_DepUpdMgmtInvalid);
    FRIEND_TEST(Test__ucm_app_cfg_vrte__ExtendedSettingsValidator,
                ValidateGeneral_DepUpdReqEmpty);
    FRIEND_TEST(Test__ucm_app_cfg_vrte__ExtendedSettingsValidator,
                ValidateGeneral_DepUpdReqNull);
    FRIEND_TEST(Test__ucm_app_cfg_vrte__ExtendedSettingsValidator,
                ValidateGeneral_DepUpdReqInvalid);
    FRIEND_TEST(Test__ucm_app_cfg_vrte__ExtendedSettingsValidator,
                ValidatePaths_ScratchFolderNull);
    FRIEND_TEST(Test__ucm_app_cfg_vrte__ExtendedSettingsValidator,
                ValidatePaths_ScratchFolderEmpty);
    FRIEND_TEST(Test__ucm_app_cfg_vrte__ExtendedSettingsValidator,
                ValidatePaths_SwcDbFolderNull);
    FRIEND_TEST(Test__ucm_app_cfg_vrte__ExtendedSettingsValidator,
                ValidatePaths_SwcDbFolderEmpty);
    FRIEND_TEST(Test__ucm_app_cfg_vrte__ExtendedSettingsValidator,
                ValidatePaths_InitialUpdateManifestFolderNull);
    FRIEND_TEST(Test__ucm_app_cfg_vrte__ExtendedSettingsValidator,
                ValidatePaths_InitialUpdateManifestFolderEmpty);
    FRIEND_TEST(Test__ucm_app_cfg_vrte__ExtendedSettingsValidator,
                ValidatePaths_AllPathsValid);
    FRIEND_TEST(Test__ucm_app_cfg_vrte__ExtendedSettingsValidator,
                ValidateDeviceMemslots_AllValid);
    FRIEND_TEST(Test__ucm_app_cfg_vrte__ExtendedSettingsValidator,
                ValidateDeviceMemslots_NullPtr);
    FRIEND_TEST(Test__ucm_app_cfg_vrte__ExtendedSettingsValidator,
                ValidateDeviceMemslots_OffsetNegative);
    FRIEND_TEST(Test__ucm_app_cfg_vrte__ExtendedSettingsValidator,
                ValidateDeviceMemslots_SwcGroupNull);
    FRIEND_TEST(Test__ucm_app_cfg_vrte__ExtendedSettingsValidator,
                ValidateDeviceMemslots_SwcGroupEmpty);
    FRIEND_TEST(Test__ucm_app_cfg_vrte__ExtendedSettingsValidator,
                ValidateDeviceMemslots_DuplicateIds);
    FRIEND_TEST(Test__ucm_app_cfg_vrte__ExtendedSettingsValidator,
                ValidateDeviceMemslots_InvalidOffsetSize);
    FRIEND_TEST(Test__ucm_app_cfg_vrte__ExtendedSettingsValidator,
                ValidateDeviceMemslots_SizeExceedsDevice);
    FRIEND_TEST(Test__ucm_app_cfg_vrte__ExtendedSettingsValidator,
                ValidateImages_AllValid);
    FRIEND_TEST(Test__ucm_app_cfg_vrte__ExtendedSettingsValidator,
                ValidateImages_InvalidMemslots);
    FRIEND_TEST(Test__ucm_app_cfg_vrte__ExtendedSettingsValidator,
                ValidateImages_DuplicateIds);
    FRIEND_TEST(Test__ucm_app_cfg_vrte__ExtendedSettingsValidator,
                ValidateImages_SwcGroupNotFound);
    FRIEND_TEST(Test__ucm_app_cfg_vrte__ExtendedSettingsValidator,
                ValidateImages_AssociatedArtefactNull);
    FRIEND_TEST(Test__ucm_app_cfg_vrte__ExtendedSettingsValidator,
                ValidateImages_AssociatedArtefactEmpty);
    FRIEND_TEST(Test__ucm_app_cfg_vrte__ExtendedSettingsValidator,
                ValidateImages_DevicesNullPtr);
    FRIEND_TEST(Test__ucm_app_cfg_vrte__ExtendedSettingsValidator,
                ValidateImages_ImagesNullPtr);
    FRIEND_TEST(Test__ucm_app_cfg_vrte__ExtendedSettingsValidator,
                ValidateDevices_AllValid);
    FRIEND_TEST(Test__ucm_app_cfg_vrte__ExtendedSettingsValidator,
                ValidateDevices_DuplicateIds);
    FRIEND_TEST(Test__ucm_app_cfg_vrte__ExtendedSettingsValidator,
                ValidateDevices_EmptyDevices);
    FRIEND_TEST(Test__ucm_app_cfg_vrte__ExtendedSettingsValidator,
                ValidateDevices_TypeNull);
    FRIEND_TEST(Test__ucm_app_cfg_vrte__ExtendedSettingsValidator,
                ValidateDevices_TypeEmpty);
    FRIEND_TEST(Test__ucm_app_cfg_vrte__ExtendedSettingsValidator,
                ValidateDevices_NodeNull);
    FRIEND_TEST(Test__ucm_app_cfg_vrte__ExtendedSettingsValidator,
                ValidateDevices_NodeEmpty);
    FRIEND_TEST(Test__ucm_app_cfg_vrte__ExtendedSettingsValidator,
                ValidateDevices_InvalidDeviceMemslots);
    FRIEND_TEST(Test__ucm_app_cfg_vrte__ExtendedSettingsValidator,
                ValidateDevices_NullPtr);
    FRIEND_TEST(Test__ucm_app_cfg_vrte__ExtendedSettingsValidator,
                ValidateDevices_BlockSizeMax);
    FRIEND_TEST(Test__ucm_app_cfg_vrte__ExtendedSettingsValidator,
                ValidateDevices_EraseSizeMax);
    FRIEND_TEST(Test__ucm_app_cfg_vrte__ExtendedSettingsValidator,
                ValidateDevices_BlockSizeNegative);
    FRIEND_TEST(Test__ucm_app_cfg_vrte__ExtendedSettingsValidator,
                ValidateDevices_EraseSizeNegative);
    FRIEND_TEST(Test__ucm_app_cfg_vrte__ExtendedSettingsValidator,
                ValidateDevices_AddressNegative);
    FRIEND_TEST(Test__ucm_app_cfg_vrte__ExtendedSettingsValidator,
                ValidateSwCCategoryPolicies_nullptr);
    FRIEND_TEST(Test__ucm_app_cfg_vrte__ExtendedSettingsValidator,
                ValidateSwCCategoryPolicies_SameNames);
    FRIEND_TEST(Test__ucm_app_cfg_vrte__ExtendedSettingsValidator,
                ValidateSwCCategoryPolicies_DifferentNames);
    FRIEND_TEST(Test__ucm_app_cfg_vrte__ExtendedSettingsValidator,
                ValidateImagesFail);
    FRIEND_TEST(Test__ucm_app_cfg_vrte__ExtendedSettingsValidator,
                ValidateDevices_EmptyType);
    FRIEND_TEST(Test__ucm_app_cfg_vrte__ExtendedSettingsValidator,
                ValidateDevices_NullptrNode);
    FRIEND_TEST(Test__ucm_app_cfg_vrte__ExtendedSettingsValidator,
                ValidateDevices_EmptyNode);

    FRIEND_TEST(Test__ucm_app_cfg_vrte__ExtendedSettingsValidator,
                ValidateImageMemslots_MemslotsNull);
    FRIEND_TEST(Test__ucm_app_cfg_vrte__ExtendedSettingsValidator,
                ValidateImageMemslots_MemslotsEmpty);
    FRIEND_TEST(Test__ucm_app_cfg_vrte__ExtendedSettingsValidator,
                ValidateImageMemslots_MemslotsTooBig);
    FRIEND_TEST(Test__ucm_app_cfg_vrte__ExtendedSettingsValidator,
                ValidateImageMemslots_Memslots_AssociatedDeviceNull);
    FRIEND_TEST(Test__ucm_app_cfg_vrte__ExtendedSettingsValidator,
                ValidateImageMemslots_Memslots_AssociatedDeviceEmpty);
    FRIEND_TEST(Test__ucm_app_cfg_vrte__ExtendedSettingsValidator,
                ValidateImageMemslots_Memslots_AssociatedDeviceNotFound);
    FRIEND_TEST(Test__ucm_app_cfg_vrte__ExtendedSettingsValidator,
                ValidateImageMemslots_Memslots_AssociatedDeviceOverflow);
    FRIEND_TEST(Test__ucm_app_cfg_vrte__ExtendedSettingsValidator,
                ValidateImageMemslots_Memslots_AssociatedDeviceOverflow2);
    FRIEND_TEST(Test__ucm_app_cfg_vrte__ExtendedSettingsValidator,
                ValidateImageMemslots_MemslotsOverlapping);
    FRIEND_TEST(Test__ucm_app_cfg_vrte__ExtendedSettingsValidator,
                ValidateImageMemslots_MemslotsOverlapping2);
    FRIEND_TEST(Test__ucm_app_cfg_vrte__ExtendedSettingsValidator,
                ValidateImageMemslots_AllValid);
    FRIEND_TEST(Test__ucm_app_cfg_vrte__ExtendedSettingsValidator,
                ValidateImageMemslots_AllValidMulti);

    FRIEND_TEST(Test__ucm_app_cfg_vrte__ExtendedSettingsValidator,
                GetDeviceById_DevicesNull);
    FRIEND_TEST(Test__ucm_app_cfg_vrte__ExtendedSettingsValidator,
                GetDeviceById_DevicesEmpty);
    FRIEND_TEST(Test__ucm_app_cfg_vrte__ExtendedSettingsValidator,
                GetDeviceById_DeviceNotFound);
    FRIEND_TEST(Test__ucm_app_cfg_vrte__ExtendedSettingsValidator,
                GetDeviceById_DeviceFound);

#endif

public:
    ~ExtendedSettingsValidator() override = default;

    lib::err::Error operator()(const lib::cfg::Model& model) noexcept override;

    ExtendedSettingsValidator() = default;

    ExtendedSettingsValidator(ExtendedSettingsValidator&&) noexcept   = delete;
    ExtendedSettingsValidator& operator=(ExtendedSettingsValidator&&) = delete;

    ExtendedSettingsValidator(const ExtendedSettingsValidator&) = delete;
    ExtendedSettingsValidator&
    operator=(const ExtendedSettingsValidator&) = delete;

private:
    static lib::err::Error validate_general(
        const UCMSFlatBuffer::ExtendedSettings& ext_settings) noexcept;

    static lib::err::Error
    validate_paths(const UCMSFlatBuffer::General& general) noexcept;

    static lib::err::Error validate_devices(
        const UCMSFlatBuffer::ExtendedSettings& ext_settings) noexcept;

    static lib::err::Error validate_images(
        const UCMSFlatBuffer::ExtendedSettings& ext_settings) noexcept;

    static lib::fun::Result<const UCMSFlatBuffer::Device* const,
                            lib::err::Error>
    get_device_by_id(const UCMSFlatBuffer::ExtendedSettings& ext_settings,
                     int32_t id);

    static lib::err::Error validate_image_memslots(
        const UCMSFlatBuffer::ExtendedSettings& ext_settings,
        const UCMSFlatBuffer::Image& image) noexcept;

    static lib::err::Error validate_swc_category_policies(
        const UCMSFlatBuffer::ExtendedSettings& ext_settings) noexcept;

    static lib::err::Error
    check_general_dep_update_management(const UCMSFlatBuffer::General& general);

    static lib::err::Error
    check_general_dep_update_request(const UCMSFlatBuffer::General& general);

    static lib::err::Error
    check_img_size(std::vector<off_t>& offsets, const int32_t& id,
                   const size_t& img_sz);
};

}  // namespace vrte
}  // namespace cfg
}  // namespace app
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY__UCM_APP_CFG_VRTE__EXT_SETTINGS_VALIDATOR_H_
