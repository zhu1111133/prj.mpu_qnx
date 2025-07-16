// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2025 by ETAS GmbH. All rights reserved.
//
//  This file is property of ETAS GmbH.
//  Any unauthorized copy, use or distribution is an offensive act
//  against international law and may be prosecuted under federal law.
//  Its content is company confidential.
// =============================================================================

/// @file         ucm/lib/cfg/model/supported_artefact.h
/// @brief
/// @copyright    ETAS GmbH 2025
/// @author       Srinivas Pasupula
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_lib_cfg

#ifndef UCM_AAP_LIBRARY__UCM_LIB_CFG__SUPPORTEDARTEFACTFBS_H_
#define UCM_AAP_LIBRARY__UCM_LIB_CFG__SUPPORTEDARTEFACTFBS_H_

#include "ucm/lib/cfg/fbs/flat_cfg.h"
#include "ucm/lib/err/error.h"

/// @addtogroup bosch_vrte_ucm_lib_cfg
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace cfg {

/// @class SupportedArtefact supported_artefact.h ucm/lib/cfg/model/supported_artefact.h
/// @ingroup bosch_vrte_ucm_lib_cfg
/// @brief
///

class SupportedArtefact final
{
public:
    using SupportedArtefactType = UCMSFlatBuffer::SupportedArtefacts;

    explicit SupportedArtefact(
        const SupportedArtefactType& supported_artefact) noexcept;
    // RULECHECKER_comment(1, 1, check_incomplete_data_member_construction, "AZB-57333 - The default constructor member initialization is not required.", false);
    SupportedArtefact(SupportedArtefact&&)      = default;
    SupportedArtefact(const SupportedArtefact&) = delete;

    SupportedArtefact& operator=(SupportedArtefact&&)      = delete;
    SupportedArtefact& operator=(const SupportedArtefact&) = delete;

    ~SupportedArtefact() = default;

    lib::err::Error parse() const noexcept;

    UCMSFlatBuffer::ArtefactTypeEnum type() const noexcept;

private:
    const UCMSFlatBuffer::SupportedArtefacts& supported_artefact_;
};

}  // namespace cfg
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  //UCM_AAP_LIBRARY__UCM_LIB_CFG__SUPPORTEDARTEFACTFBS_H_
