// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2025 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
//  The reproduction, distribution and utilization of this file as
//  well as the communication of its contents to others without express
//  authorization is prohibited. Offenders will be held liable for the
//  payment of damages. All rights reserved in the event of the grant
//  of a patent, utility model or design.
// =============================================================================

/// @file         ucm/lip/dev/associated_associated_device.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2025
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY_LIB_DEV_ASSOCIATED_DEVICE_H_
#define UCM_AAP_LIBRARY_LIB_DEV_ASSOCIATED_DEVICE_H_

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/types.h"
#include "ucm/lib/fun/result.h"
#include "ucm/lib/err/error.h"
#include "ucm/lib/cfg/model/associated_device.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace dev {

/// @brief An abstract description of a memory associated_device.
/// The needed parameters of the associated_device are described here, but no assumptions
/// about the associated_device type are made. This is left to the back-end driver (more
/// over a associated_device could be accessed by various means).
///
/// At the moment there are two unique keys - devid_ and node_. Since the
/// lookup table in TargetDB uses RB-trees this should lead to lower memory
/// footprint and faster searches
class AssociatedDevice final
{
#if defined(UCMS_GTEST_SOURCES)

#endif

public:
    using SupportedArtefactType = ::UCMSFlatBuffer::ArtefactTypeEnum;
    // coverity[autosar_cpp14_a0_1_1_violation:FALSE] #49860: The value assigned to this variable is used.
    constexpr static const id_type devid_invalid{id_type_max};

    constexpr static const id_type& invalid_devid() noexcept
    {
        return devid_invalid;
    }

    using AccessMode = ::UCMSFlatBuffer::AccessModeEnum;

    struct Specs
    {
        id_type devid_{devid_invalid};  // associated_device id
        AccessMode access_mode_;
    };

    // copy semantics
    AssociatedDevice(const AssociatedDevice&)            = delete;
    AssociatedDevice& operator=(const AssociatedDevice&) = delete;

    // move semantic
    // RULECHECKER_comment(1, 2, check_incomplete_data_member_construction, "AZB-57333 - The default constructor member initialization is not required.", false);
    AssociatedDevice(AssociatedDevice&&) noexcept   = default;
    AssociatedDevice& operator=(AssociatedDevice&&) = default;

    virtual ~AssociatedDevice() = default;

    const id_type& devid() const noexcept;
    const AccessMode& access_mode() const noexcept;

    static lib::fun::Result<AssociatedDevice, lib::err::Error>
    create(Specs&& specs) noexcept;

    void
    add_supported_artefact_type(SupportedArtefactType sup_art_type) noexcept;

    const fun::vector<SupportedArtefactType>&
    supported_artefact_types() const noexcept;

private:
    Specs specs_;
    fun::vector<SupportedArtefactType> supported_artefact_types_{};

    explicit AssociatedDevice(Specs&& specs) noexcept
        : specs_(std::move(specs))
    {}
    static lib::err::Error check_specs(Specs& specs) noexcept;
};

inline const id_type& AssociatedDevice::devid() const noexcept
{
    return specs_.devid_;
}

inline const AssociatedDevice::AccessMode&
AssociatedDevice::access_mode() const noexcept
{
    return specs_.access_mode_;
}

inline void AssociatedDevice::add_supported_artefact_type(
    AssociatedDevice::SupportedArtefactType sup_art_type) noexcept
{
    // coverity[UNCAUGHT_EXCEPT] this exception happen only when qnx7 binaries are linked to qnx8 c++ lib, in which case we abort
    supported_artefact_types_.push_back(sup_art_type);
}

inline const fun::vector<AssociatedDevice::SupportedArtefactType>&
AssociatedDevice::supported_artefact_types() const noexcept
{
    return supported_artefact_types_;
}

}  // namespace dev
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY_LIB_DEV_ASSOCIATED_DEVICE_H_
