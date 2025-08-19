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

/// @file         ucm/lib/pkg/types.h
/// @brief
/// @copyright    ETAS GmbH 2025
/// @author       Vesselin Mladenov
/// @version
/// @remarks
///
/// @ingroup bosch_vrte_ucm_lib_pkg

#ifndef UCMS_PLATFORM__UCM_LIB_PKG__TYPES_H_
#define UCMS_PLATFORM__UCM_LIB_PKG__TYPES_H_

#include <limits>

#include "ucm/lib/fun/string.h"
#include "ucm/lib/fun/string_view.h"

#include "ucm/lib/pkg/bin/types.h"
#include "ucm/lib/pkg/mnf/model/artefact.h"
#include "ucm/lib/pkg/mnf/model/manifest.h"

/// @addtogroup bosch_vrte_ucm_lib_pkg
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace pkg {

/// @brief Number of an Artefact in the SWP
using swp_artseq_t = std::size_t;

/// @brief Invalid Artefact sequence number
// coverity[autosar_cpp14_a0_1_1_violation:FALSE] #49860: The value assigned to this variable is used.
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899 : The identifier name is not reused
constexpr swp_artseq_t swp_artseq_invalid{
    std::numeric_limits<swp_artseq_t>::max()};

/// @brief Type used for sizes and offsets in SwPackages
using swp_offset_t = pkg::bin::iofile_offset::type;

/// @brief Invalid Artefact ondisk offset
// RULECHECKER_comment(2, 1, check_single_use_pod_variable, "AZB-67010 - The constexpr variable and does not increase program computations", false);
// coverity[autosar_cpp14_a0_1_1_violation:FALSE] #49860: The value assigned to this variable is used.
constexpr swp_offset_t swp_offset_invalid{
    std::numeric_limits<swp_offset_t>::max()};

/// @enum ActionType types.h ucm/lib/pkg/types.h
/// @brief UCMS internal type for the update action
///
/// @note The enum is meant to be used as an internal type across the UCMS
/// implementation. The values coming from the manifest should be used only
/// within the functionality contained in ucm::lib::pkg::mnf.
enum class ActionType : unsigned
{
    kInvalid,   ///< Invalid value
    kAny,       ///< Any valid enum (kInstall, kRemove, kUpdate)
    kInstall,   ///< Requested update action: Install
    kRemove,    ///< Requested update action: Remove
    kUpdate,    ///< Requested update action: Updarte
    kLastValue  ///< Last value in the enum
};

ActionType to_ucm_type(mnf::SwPackage::Action action) noexcept;

/// @brief UCMS internal type for the type of the artefact
///
/// @note The enum is meant to be used as an internal type across the UCMS
/// implementation. The values coming from the manifest should be used only
/// within the functionality contained in ucm::lib::pkg::mnf.
enum class ArtefactType : unsigned
{
    kInvalid,  ///< Invalid value
    kArchive_TAR,
    kImage,
    kImage_Xdelta,
    kImage_Edelta,
    kImage_Zip,
    kLastValue  ///< Last value in the enum
};

ArtefactType to_ucm_type(const fun::string& type) noexcept;

ArtefactType to_ucm_type(mnf::Artefact::ArtefactTypeEnum type) noexcept;

/// @enum ActivationType types.h ucm/lib/pkg/types.h
/// @brief UCMS internal type for the type of the activation requested
///
/// @note The enum is meant to be used as an internal type across the UCMS
/// implementation. The values coming from the manifest should be used only
/// within the functionality contained in ucm::lib::pkg::mnf.
enum class ActivationType : unsigned
{
    kInvalid,      ///< Invalid value
    kAny,          ///< Any valid enum for Activation type
    kDefault,      ///< Default activation mechanism
    kFGRestart,    ///< Request restart of the functional group
    kSystemReset,  ///< Request reset of the system
    kLastValue     ///< Last value in the enum
};

ActivationType to_ucm_type(mnf::SwPackage::ActivationAction action) noexcept;

}  // namespace pkg
}  // namespace lib

/// @brief Return a string for the action provided.
/// @note Used for logging purposes
ucm::lib::fun::string_view cstr(ucm::lib::pkg::ActionType value) noexcept;

/// @brief Return a string for the artefact type provided.
/// @note Used for logging purposes
ucm::lib::fun::string_view cstr(ucm::lib::pkg::ArtefactType value) noexcept;

/// @brief Return a string for the activation type provided.
/// @note Used for logging purposes
ucm::lib::fun::string_view cstr(ucm::lib::pkg::ActivationType value) noexcept;

}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCMS_PLATFORM__UCM_LIB_PKG__TYPES_H_
