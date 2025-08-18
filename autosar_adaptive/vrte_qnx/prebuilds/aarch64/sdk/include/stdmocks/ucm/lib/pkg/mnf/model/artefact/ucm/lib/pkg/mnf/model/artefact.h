//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH ETAS GmbH.
// Any unauthorized copy, use or distribution is an offensive act against
// international law and may be prosecuted under federal law.
// Its content is company confidential.
//=============================================================================

/// @file         tests/VRTE_UT/stdmocks/ucm/lib/pkg/mnf/model/artefact/ucm/lib/pkg/mnf/model/artefact.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2024
/// @author       Maurizio Lanza
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY__UCM_LIB_PKG_MNF_FBS__ARTEFACT_H_
#define UCM_AAP_LIBRARY__UCM_LIB_PKG_MNF_FBS__ARTEFACT_H_

#include "ucm/mock/sequence.h"

#include "ucm/lib/pkg/mnf/model/types.h"

/// @defgroup bosch_vrte_ucm_lib_pkg_mnf__Artefact
/// @ingroup bosch_vrte_ucm_lib_pkg_mnf
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace pkg {
namespace mnf {

/// @brief Models Artefact manifest table
class Artefact : protected virtual mock::Sequence
{

public:
    using UpdateType       = UPDFlatBuffer::UpdateTypeEnum;
    using ArtefactTypeEnum = UPDFlatBuffer::ArtefactTypeEnum;

    explicit Artefact(const UPDFlatBuffer::Artefact&) noexcept {}

    Artefact(Artefact&&)      = default;
    Artefact(const Artefact&) = delete;

    Artefact& operator=(Artefact&&)      = delete;
    Artefact& operator=(const Artefact&) = delete;

    ~Artefact() = default;

    fun::string_view name() const noexcept { return pop<fun::string_view>(); }

    fun::string_view root_path() const noexcept
    {
        return pop<fun::string_view>();
    }

    std::size_t release_notes() const noexcept { return pop<std::size_t>(); }

    std::size_t compressed_size() const noexcept { return pop<std::size_t>(); }

    std::size_t uncompressed_size() const noexcept
    {
        return pop<std::size_t>();
    }

    uint32_t rootPathUID() const noexcept { return pop<uint32_t>(); }
    uint32_t rootPathGID() const noexcept { return pop<uint32_t>(); }

    lib::err::Error parse() const noexcept { return pop<lib::err::Error>(); }

    ArtefactTypeEnum artefact_type() const noexcept
    {
        return pop<ArtefactTypeEnum>();
    };
    bool is_checksum_artefact() const noexcept { return pop<bool>(); }

    lib::fun::string get_params(bool) const noexcept
    {
    	return pop<fun::string>();
    }
};

}  // namespace mnf
}  // namespace pkg
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY__UCM_LIB_PKG_MNF_FBS__ARTEFACT_H_
