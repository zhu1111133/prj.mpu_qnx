//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH and ETAS GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//==============================================================================

/// @file         ucm/lib/swc/db/backend.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2023
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY_UCM_LIB_SWC_DB__BACKEND_H_
#define UCM_AAP_LIBRARY_UCM_LIB_SWC_DB__BACKEND_H_

#include <memory>
#include "ucm/lib/fun/vector.h"

#include "ucm/mock/sequence.h"
#include "ucm/lib/swc/db/query.h"
#include "ucm/lib/swc/db/handle.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace swc {
namespace db {

class Backend : virtual protected ucm::mock::Sequence
{
public:
    struct CTorFlags
    {
        bool irecord;
        bool hrecord;
        bool frecord;
        bool srecord;
    };

    struct CTorArgs
    {
        fun::string name;
        fun::string specs;
        rte::sec::Service& service;
    };

    Backend(Backend&&)      = delete;
    Backend(Backend const&) = delete;

    Backend& operator=(Backend&&)      = delete;
    Backend& operator=(Backend const&) = delete;

    virtual ~Backend() = default;

    const fun::string& name() const noexcept;
    const fun::string& specs() const noexcept;
    const bool& has_irecord() const noexcept;
    const bool& has_hrecord() const noexcept;
    const bool& has_frecord() const noexcept;
    const bool& has_srecord() const noexcept;

    virtual lib::err::Error startoff() noexcept = 0;
    virtual lib::err::Error shutdown() noexcept = 0;

    virtual std::unique_ptr<Handle> select_handle() noexcept = 0;
    virtual std::unique_ptr<Handle> update_handle() noexcept = 0;

protected:
    explicit Backend(CTorArgs&& args, CTorFlags&& flags) noexcept
        : tuple_(std::move(args.name), std::move(args.specs), args.service,
                 flags.irecord, flags.hrecord, flags.frecord, flags.srecord)
    {}

    rte::sec::Service& sec_service() noexcept;

protected:
    bool started_{false};
    Handle::Tuple tuple_;
    mutable Mutex mutex_{};
};

inline rte::sec::Service& Backend::sec_service() noexcept
{
    return pop<rte::sec::Service&>();
}

inline const fun::string& Backend::name() const noexcept
{
    return pop<fun::string const&>();
}

inline const fun::string& Backend::specs() const noexcept
{
    return pop<fun::string const&>();
}

inline const bool& Backend::has_irecord() const noexcept
{
    return pop<bool const&>();
}

inline const bool& Backend::has_hrecord() const noexcept
{
    return pop<bool const&>();
}

inline const bool& Backend::has_frecord() const noexcept
{
    return pop<bool const&>();
}

inline const bool& Backend::has_srecord() const noexcept
{
    return pop<bool const&>();
}

}  // namespace db
}  // namespace swc
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY_UCM_LIB_SWC_DB__BACKEND_H_
