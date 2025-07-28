//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         tests/VRTE_UT/stdmocks/ucm/lib/upd/bin/swpackage_impl/ucm/lib/upd/bin/swpackage_impl.h
/// @brief
/// @copyright    Robert Bosch GmbH 2021
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY__UCM_LIB_UPD_BIN__SWPACKAGE_IMPL_H_
#define UCM_AAP_LIBRARY__UCM_LIB_UPD_BIN__SWPACKAGE_IMPL_H_

#include "ucm/mock/sequence.h"

#include "ucm/lib/upd/swpackage.h"
#include "ucm/lib/pkg/bin/service.h"
#include "ucm/lib/fun/string.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace upd {
namespace bin {

class SWPackageImpl : public lib::upd::SWPackage
{
public:
    explicit SWPackageImpl(id_type, const fun::string& outpath,
                           PackageBlockFiles&& swpfiles, size_t pkg_sz,
                           pkg::bin::Service&, pkg::mnf::Service&) noexcept
        : lib::upd::SWPackage(outpath, std::move(swpfiles), pkg_sz)
    {}

    SWPackageImpl(SWPackageImpl&&)      = delete;
    SWPackageImpl(SWPackageImpl const&) = delete;

    SWPackageImpl& operator=(SWPackageImpl&&)      = delete;
    SWPackageImpl& operator=(SWPackageImpl const&) = delete;

    ~SWPackageImpl() override = default;

    lib::err::Error swp_verify() noexcept override
    {
        return pop<lib::err::Error>();
    }

    lib::err::Error swp_extract() noexcept override
    {
        return pop<lib::err::Error>();
    }

    lib::err::Error swp_verify_block(BlockId) noexcept override
    {
        return pop<lib::err::Error>();
    }
    lib::err::Error swp_extract_block(BlockId) noexcept override
    {
        return pop<lib::err::Error>();
    }
    lib::err::Error swp_get_artefacts() noexcept override
    {
        return pop<lib::err::Error>();
    }

    ManifestResult load_manifest() noexcept override
    {
        if (pop<bool>()) {
            return ManifestResult::FromValue(pop<lib::pkg::mnf::Manifest>());
        }
        return ManifestResult::FromError(pop<lib::err::Error>());
    }

    lib::err::Error swp_reload() noexcept override
    {
        return pop<lib::err::Error>();
    };
};

}  // namespace bin
}  // namespace upd
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY__UCM_LIB_UPD_BIN__SWPACKAGE_IMPL_H_
