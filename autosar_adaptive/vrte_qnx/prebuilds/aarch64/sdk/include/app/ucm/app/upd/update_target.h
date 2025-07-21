// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2023 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH and ETAS GmbH.
//  Any unauthorized copy, use or distribution is an offensive act
//  against international law and may be prosecuted under federal law.
//  Its content is company confidential.
// =============================================================================

/// @file         ucm/app/upd/update_target.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH.
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_app_upd

#ifndef UCMS_PLATFORM__UCM_APP_UPD__UPDATE_TARGET_H_
#define UCMS_PLATFORM__UCM_APP_UPD__UPDATE_TARGET_H_

#include <limits>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/fun/string.h"
#include "ucm/lib/dev/image.h"
#include "ucm/lib/dev/device.h"
#include "ucm/lib/fun/string_view.h"
#include "ucm/lib/mem/aligned_pointer.h"
#include "ucm/lib/upd/update_context.h"
#include "ucm/lib/pkg/mnf/model/manifest.h"

/// @addtogroup bosch_vrte_ucm_app_upd
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace app {
namespace upd {

/// @class UpdateTarget target.h ucm/app/upd/target.h
/// @ingroup bosch_vrte_ucm_app_upd
/// @brief Convenience class for setting up the update target.
///
class UpdateTarget final
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(TestUT__ucm_app_upd__UpdateTarget, ctor);
    FRIEND_TEST(TestUT__ucm_app_upd__UpdateTarget, lock_image);
    FRIEND_TEST(TestUT__ucm_app_upd__UpdateTarget, lock_device);
    FRIEND_TEST(TestUT__ucm_app_upd__UpdateTarget, target_devid);
    FRIEND_TEST(TestUT__ucm_app_upd__UpdateTarget, setup_cond1);
    FRIEND_TEST(TestUT__ucm_app_upd__UpdateTarget, setup_cond2);
    FRIEND_TEST(TestUT__ucm_app_upd__UpdateTarget, setup_cond3);
    FRIEND_TEST(TestUT__ucm_app_upd__UpdateTarget, setup_cond4);
    FRIEND_TEST(TestUT__ucm_app_upd__UpdateTarget, setup_cond5);
    FRIEND_TEST(TestUT__ucm_app_upd__UpdateTarget, setup_cond6);
    FRIEND_TEST(TestUT__ucm_app_upd__UpdateTarget, setup_cond7);
    FRIEND_TEST(TestUT__ucm_app_upd__UpdateTarget, ucms_artefact_type);
    FRIEND_TEST(TestUT__ucm_app_upd__UpdateTarget, image);
#endif

    using ArtefactObject = lib::mem::AlignedObject<lib::pkg::mnf::Artefact>;

    // coverity[autosar_cpp14_a0_1_1_violation:FALSE] #49860: The value assigned to this variable is used.
    constexpr static id_type artid_invalid{id_type_max};
    // coverity[autosar_cpp14_a0_1_1_violation:FALSE] #49860: The value assigned to this variable is used.
    constexpr static id_type devid_invalid{lib::dev::Device::devid_invalid};

public:
    using Image                = lib::dev::Image;
    using Device               = lib::dev::Device;
    using MemSlot              = lib::dev::MemSlot;
    using Artefact             = lib::pkg::mnf::Artefact;
    using UpdateContext        = lib::upd::UpdateContext;
    using memslot_ptr_t        = std::shared_ptr<MemSlot>;
    using UCMSArtefactTypeEnum = ::UCMSFlatBuffer::ArtefactTypeEnum;
    using UPDArtefactTypeEnum  = ::UPDFlatBuffer::ArtefactTypeEnum;

    explicit UpdateTarget(lib::upd::UpdateContext& ucontext);

    UpdateTarget(UpdateTarget&&)      = delete;
    UpdateTarget(UpdateTarget const&) = delete;

    UpdateTarget& operator=(UpdateTarget&&)      = delete;
    UpdateTarget& operator=(UpdateTarget const&) = delete;

    ~UpdateTarget() = default;

    /// @brief Setup the update target from the SwP.
    /// @note This method should be called first! Any other other methods of
    /// the class might be called after this one returns success.
    ara_error_type setup() noexcept;

    /// @brief Return pointer to the target \ref Device.
    Device* device() noexcept;

    Image* image() noexcept;

    /// @brief Return the locked device node
    const lib::fun::string& devnode() const noexcept;

    /// @brief return the calculated start offset.
    off_t s_offset() const noexcept;

    /// @brief return the calculated end offset.
    off_t e_offset() const noexcept;

    /// @brief Return a pointer to the current Artefact.
    const Artefact* artefact() const noexcept;

    /// @brief Return the memory specifications for the target writer.
    const MemSlot::Specs& memspecs() const noexcept;

    /// @brief Return the artefact target.
    lib::fun::string_view artefact_target() const noexcept;

    /// @brief Return the artefact filename.
    lib::fun::string_view artefact_filename() const noexcept;

private:
    UpdateContext& ucontext_;             ///< UpdateContext
    ArtefactObject artefact_{};           ///< Extacted artefact object
    id_type artid_{artid_invalid};        ///< artefact index
    id_type devid_{devid_invalid};        ///< Selected device id
    std::shared_ptr<MemSlot> memslot_{};  ///< Memory slot informations
    std::shared_ptr<Image> image_{};      ///< Image for update
    std::shared_ptr<Device> devspecs_{};  ///< Device holding the image
    lib::fun::string devnode_{};          ///< Device node
    off_t s_offset_{off_t(-1)};           ///< Start offset
    off_t e_offset_{off_t(-1)};           ///< End offset

    ara_error_type lock_image(const ucm::lib::fun::string& target) noexcept;

    std::tuple<id_type, memslot_ptr_t> target_devid() noexcept;

    ara_error_type
    lock_device(const ucm::lib::fun::string& target, id_type devid) noexcept;

    lib::fun::Result<UCMSArtefactTypeEnum, lib::err::Error> ucms_artefact_type(
        ::UPDFlatBuffer::ArtefactTypeEnum artefact_type) noexcept;
};

inline UpdateTarget::Device* UpdateTarget::device() noexcept
{
    return devspecs_.get();
}

inline UpdateTarget::Image* UpdateTarget::image() noexcept
{
    return image_.get();
}

inline const lib::fun::string& UpdateTarget::devnode() const noexcept
{
    return devnode_;
}

inline off_t UpdateTarget::s_offset() const noexcept
{
    return s_offset_;
}

inline off_t UpdateTarget::e_offset() const noexcept
{
    return e_offset_;
}

inline const UpdateTarget::MemSlot::Specs&
UpdateTarget::memspecs() const noexcept
{
    return memslot_->specs();
}

inline const lib::pkg::mnf::Artefact* UpdateTarget::artefact() const noexcept
{
    return artefact_.get();
}

}  // namespace upd
}  // namespace app
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCMS_PLATFORM__UCM_APP_UPD__UPDATE_TARGET_H_
