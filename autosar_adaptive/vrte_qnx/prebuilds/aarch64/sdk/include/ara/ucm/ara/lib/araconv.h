//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH and ETAS GmbH.
// Any unauthorized copy, use or distribution is an offensive act
// against international law and may be prosecuted under federal law.
// Its content is company confidential.
//=============================================================================

/// \file         ucm/ara/lib/araconv.h
/// \brief
/// \copyright    Robert Bosch GmbH and ETAS GmbH 2024
/// \author       dsh8cob
/// \version
/// \remarks

#ifndef UCM_AAP_PKGMANAGER_ARA_LIB_ARACONV_H_
#define UCM_AAP_PKGMANAGER_ARA_LIB_ARACONV_H_

#include "ucm/lib/types.h"
#include "ucm/lib/fsm/types.h"
#include "ucm/ara/api/aracom_includes.h"

/// @addtogroup bosch_vrte_ucm_ara_lib
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace ara {
namespace lib {

using ARATypes = bosch::vrte::ucm::lib::ara::ARATypes;
using Status   = ARATypes::PackageManagementStatusType;

/// @class Araconv
/// @ingroup bosch_vrte_ucm_ara_lib
/// @brief AraConv provides methods to convert internal types to ara defined types and vice-versa.
///

class Araconv
{

public:
    /// Default constructor
    Araconv() = default;

    /// Copy Semantics
    Araconv(Araconv&&) = delete;

    /// Copy Semantics
    Araconv(Araconv const&) = delete;

    /// Move Semantics
    Araconv& operator=(Araconv&&) = delete;

    /// Move Semantics
    Araconv& operator=(Araconv const&) = delete;

    /// Default virtual destructor
    virtual ~Araconv() = default;

    /// \brief Convert status from enum to string.
    /// \param [IN] status of type enum class PackageManagerStatusType : std::uint8_t
    /// \return Status in the form of string
    static const char* status_cstr(Status status);

    /// \brief Convert SWPackageStateName to ARA::SwPackageStateType.
    /// \param [IN] state of type enum class SWPStateName: std::uint8_t
    /// \return State of type enum class ARATypes::SwPackageStateType
    static ARATypes::SwPackageStateType
    swp_state_to_ara_state(const ucm::lib::fsm::SWPStateName state);
};

}  // namespace lib
}  // namespace ara
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCM_AAP_PKGMANAGER_ARA_LIB_ARACONV_H_
