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

/// @file         VRTE_UT/stdmocks/ucm/app/upd/update_target/ucm/app/upd/phase_target.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH.
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_app_upd

#ifndef UCMS_PLATFORM__UCM_APP_UPD__UPDATE_TARGET_H_
#define UCMS_PLATFORM__UCM_APP_UPD__UPDATE_TARGET_H_

#include <limits>

#include "ucm/mock/sequence.h"
#include "ucm/lib/dev/image.h"
#include "ucm/lib/dev/device.h"
#include "ucm/lib/fun/string_view.h"
#include "ucm/lib/mem/aligned_pointer.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace app {
namespace upd {

class UpdateTarget final : virtual protected ucm::mock::Sequence
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(TestUT__ucm_app_upd__UpdateTarget, ctor);
#endif

    using ArtefactObject = lib::mem::AlignedObject<lib::pkg::mnf::Artefact>;

    constexpr static id_type devid_invalid = lib::dev::Device::devid_invalid;
    constexpr static id_type artid_invalid = id_type_max;

public:
    using Image                = lib::dev::Image;
    using Device               = lib::dev::Device;
    using MemSlot              = lib::dev::MemSlot;
    using Artefact             = lib::pkg::mnf::Artefact;
    using UpdateContext        = lib::upd::UpdateContext;
    using memslot_ptr_t        = std::shared_ptr<MemSlot>;
    using UCMSArtefactTypeEnum = ::UCMSFlatBuffer::ArtefactTypeEnum;
    using UPDArtefactTypeEnum  = ::UPDFlatBuffer::ArtefactTypeEnum;
    explicit UpdateTarget(lib::upd::UpdateContext&) {}

    UpdateTarget(UpdateTarget&&)      = delete;
    UpdateTarget(UpdateTarget const&) = delete;

    UpdateTarget& operator=(UpdateTarget&&)      = delete;
    UpdateTarget& operator=(UpdateTarget const&) = delete;

    ~UpdateTarget() = default;

    ara_error_type setup() noexcept { return pop<ara_error_type>(); }

    Device* device() noexcept { return pop<Device*>(); }

    const lib::fun::string& devnode() const noexcept
    {
        return pop<const lib::fun::string&>();
    }

    Image* image() noexcept
    {
    	return pop<Image*>();
    }

    const Artefact* artefact() const noexcept { return pop<const Artefact*>(); }

    const MemSlot::Specs& memspecs() const noexcept
    {
        return pop<const MemSlot::Specs&>();
    }

    lib::fun::string_view artefact_target() const noexcept
    {
        return pop<lib::fun::string_view>();
    }

    lib::fun::string_view artefact_filename() const noexcept
    {
        return pop<lib::fun::string_view>();
    }

    off_t s_offset() const noexcept { return pop<off_t>(); }

    off_t e_offset() const noexcept { return pop<off_t>(); }
};

}  // namespace upd
}  // namespace app
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCMS_PLATFORM__UCM_APP_UPD__UPDATE_TARGET_H_
