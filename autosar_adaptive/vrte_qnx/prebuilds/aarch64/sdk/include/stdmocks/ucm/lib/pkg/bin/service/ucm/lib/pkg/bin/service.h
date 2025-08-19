//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH and ETAS GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         tests/VRTE_UT/stdmocks/ucm/lib/pkg/bin/serviceucm/lib/pkg/bin/service.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY__UCM_LIB_PKG_BIN__SERVICE_H_
#define UCM_AAP_LIBRARY__UCM_LIB_PKG_BIN__SERVICE_H_

#include <memory>

#include "ucm/mock/sequence.h"

#include "ucm/lib/app/service.h"
#include "ucm/lib/pkg/bin/error.h"
#include "ucm/lib/pkg/bin/handle.h"
#include "ucm/lib/pkg/bin/factory.h"
#include "ucm/lib/upd/swpackage.h"
#include "ucm/lib/fun/result.h"
#include "ucm/lib/err/error.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace pkg {
namespace bin {

class Service final : public app::Service, virtual protected ucm::mock::Sequence
{
public:
    explicit Service() : app::Service("SWP") {}

    Service(Service&&)      = delete;
    Service(Service const&) = delete;

    Service& operator=(Service&&)      = delete;
    Service& operator=(Service const&) = delete;

    ~Service() = default;

    /// @brief Reset the authentication tag instance.
    lib::err::Error process_tag_init() noexcept
    {
        return lib::err::Error{lib::err::ARACode::Ok};
    }

    /// @brief Feed data to the authentication tag instance.
    lib::err::Error process_feed(const void*, size_t, size_t&) noexcept
    {
        return lib::err::Error{lib::err::ARACode::Ok};
    }

    /// @brief Feed data to the authentication tag instance.
    lib::err::Error process_tag_load(const fun::string&) noexcept
    {
        return lib::err::Error{lib::err::ARACode::Ok};
    }

    /// @brief Check if the authentication tag need more data.
    ///
    /// @return true, if the authentication tag buffer is ready.
    /// @return false, if the authentication tag buffer is NOT ready.
    static bool process_tag_ready(const lib::err::Error&) noexcept
    {
        return true;
    }

    /// @brief Check if the authentication tag has an error condition.
    ///
    /// @return true, if the authentication tag has no error condition.
    /// @return false, if the authentication tag has error condition.
    static bool process_tag_check(const lib::err::Error&) noexcept
    {
        return true;
    }

    lib::fun::Result<std::unique_ptr<SWP_Process>, lib::err::Error>
    swp_process(id_type, const fun::string&,
                lib::pkg::bin::SWP_Process::PackageBlockFiles&&,
                size_t) noexcept
    {
        auto is_err{pop<bool>()};
        if (is_err) {
            return lib::fun::Result<std::unique_ptr<SWP_Process>,
                                    lib::err::Error>{pop<lib::err::Error>()};
        }
        return pop<std::unique_ptr<SWP_Process>>();
    }

    lib::err::Error register_factory(std::unique_ptr<Factory>&&) noexcept
    { return pop<lib::err::Error>(); }

protected:
    bool setup_nolock() noexcept override { return true; }
    bool startoff_nolock() noexcept override { return true; }
    bool shutdown_nolock() noexcept override { return true; }
};

}  // namespace bin
}  // namespace pkg
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCM_AAP_LIBRARY__UCM_LIB_PKG_BIN__SERVICE_H_
