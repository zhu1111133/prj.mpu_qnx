//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2024 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         tests/VRTE_UT/stdmocks/ucm/lib/pkg/mnf/factory/ucm/lib/pkg/mnf/factory.h
/// @brief
/// @copyright    Robert Bosch GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY__UCM_LIB_PKG_MNF__FACTORY_H_
#define UCM_AAP_LIBRARY__UCM_LIB_PKG_MNF__FACTORY_H_

#include "ucm/mock/sequence.h"
#include "ucm/lib/pkg/mnf/types.h"
#include "ucm/lib/pkg/mnf/parser.h"
#include "ucm/lib/pkg/mnf/update_manifest_validator.h"
#include "ucm/lib/cfg/service.h"
#include "ucm/lib/swc/db/service.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace pkg {
namespace mnf {

class Factory : protected virtual mock::Sequence
{
public:
    virtual ~Factory() = default;

    virtual std::unique_ptr<Parser> parser(uint32_t maxv, uint32_t minv) = 0;

    virtual bool is_parser_supported(uint32_t maxv, uint32_t minv) noexcept = 0;

    virtual std::unique_ptr<UpdateManifestValidator>
    create_update_manifest_validator(bool, lib::cfg::Service&,
                                     lib::swc::db::Service&) noexcept = 0;

    virtual bool is_update_manifest_validator_supported() noexcept = 0;

protected:
    explicit Factory() = default;

    Factory(Factory&&)      = default;
    Factory(const Factory&) = default;

    Factory& operator=(Factory&&)      = default;
    Factory& operator=(const Factory&) = default;
};

}  // namespace mnf
}  // namespace pkg
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY__UCM_LIB_PKG_MNF__FACTORY_H_
