// Copyright (c) 2024 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         tests/VRTE_UT/stdmocks/ucm/lib/pkg/mnf/model/artefact_list/ucm/lib/pkg/mnf/model/artefact_list.h
/// @brief
/// @copyright    Robert Bosch GmbH 2024
/// @author       Maurizio Lanza
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY__UCM_LIB_PKG_MNF_FBS__ARTEFACT_LIST_H_
#define UCM_AAP_LIBRARY__UCM_LIB_PKG_MNF_FBS__ARTEFACT_LIST_H_

#include "ucm/lib/err/error.h"
#include "ucm/lib/fbs/iterable.h"
#include "ucm/lib/pkg/mnf/model/types.h"
#include "ucm/lib/pkg/mnf/model/artefact.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace pkg {
namespace mnf {

using ArtefactIterable = lib::fbs::Iterable<UPDFlatBuffer::Artefact, Artefact>;

/// @brief Iterable wrapper for model Artefact items
class ArtefactList final : public ArtefactIterable
{
public:
    explicit ArtefactList(ArtefactIterable::VectorPtr v) noexcept
        : ArtefactIterable(v)
    {}

    ArtefactList(ArtefactList&&)      = default;
    ArtefactList(const ArtefactList&) = delete;

    ArtefactList& operator=(ArtefactList&&)      = delete;
    ArtefactList& operator=(const ArtefactList&) = delete;

    ~ArtefactList() override = default;
};

}  // namespace mnf
}  // namespace pkg
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY__UCM_LIB_PKG_MNF_FBS__ARTEFACT_LIST_H_
