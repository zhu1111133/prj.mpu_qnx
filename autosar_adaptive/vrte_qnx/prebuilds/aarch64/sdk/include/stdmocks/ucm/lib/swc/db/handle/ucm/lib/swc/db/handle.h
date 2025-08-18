//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH and ETAS GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//==============================================================================

/// @file         ucm/lib/swc/db/handle.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2023
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY_UCM_LIB_SWC_DB__HANDLE_H_
#define UCM_AAP_LIBRARY_UCM_LIB_SWC_DB__HANDLE_H_

#include "ucm/lib/fun/string.h"

#include "ucm/mock/sequence.h"
#include "ucm/lib/swc/db/mutex.h"
#include "ucm/lib/swc/db/query.h"
#include "ucm/lib/swc/db/result.h"
#include "ucm/lib/fun/result.h"
#include "ucm/lib/err/error.h"
#include "ucm/lib/rte/sec/service.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace swc {
namespace db {

class Handle : virtual protected ucm::mock::Sequence
{
public:
    template <typename T>
    using UCMSResult = lib::fun::Result<T, lib::err::Error>;

    struct Tuple final
    {
        explicit Tuple(
            fun::string&& name, fun::string&& specs,
            lib::rte::sec::Service& sec_service, bool irecord, bool hrecord,
            bool frecord,
            bool srecord) noexcept(std::is_nothrow_constructible<bool>::value &&
                                   std::is_nothrow_move_constructible<
                                       fun::string>::value)
            : name_{name}
            , specs_{specs}
            , sec_service_{sec_service}
            , irecord_enable_{irecord}
            , hrecord_enable_{hrecord}
            , frecord_enable_{frecord}
            , srecord_enable_{srecord}
        {}

        Tuple(Tuple&&)      = default;
        Tuple(Tuple const&) = default;

        Tuple& operator=(Tuple&&)      = default;
        Tuple& operator=(Tuple const&) = default;

        ~Tuple() = default;

        fun::string name_;
        fun::string specs_;
        rte::sec::Service& sec_service_;
        bool irecord_enable_;
        bool hrecord_enable_;
        bool frecord_enable_;
        bool srecord_enable_;
    };

    explicit Handle(bool wlock, Mutex& mutex, const Tuple& tuple) noexcept
        : wlock_{wlock}, mutex_{mutex}, tuple_{tuple}
    {}

    Handle(Handle&&)      = default;
    Handle(Handle const&) = delete;

    Handle& operator=(Handle&&)      = default;
    Handle& operator=(Handle const&) = delete;

    virtual ~Handle() = default;

    const fun::string& name() const noexcept;
    const fun::string& specs() const noexcept;

    bool has_irecord() const noexcept;
    bool has_hrecord() const noexcept;
    bool has_frecord() const noexcept;
    bool has_srecord() const noexcept;

    virtual lib::err::Error abort() noexcept = 0;

    virtual lib::err::Error commit() noexcept = 0;

    virtual UCMSResult<Result> do_query(Query&&) noexcept(
        std::is_nothrow_move_constructible<Query>::value) = 0;

    /// @brief Get the sec::Service reference.
    inline lib::rte::sec::Service& sec_service() noexcept;

protected:
    bool wlock_{false};
    Mutex& mutex_;
    const Tuple& tuple_;
};

inline lib::rte::sec::Service& Handle::sec_service() noexcept
{
    return tuple_.sec_service_;
}

inline const fun::string& Handle::name() const noexcept
{
    return pop<fun::string const&>();
}

inline const fun::string& Handle::specs() const noexcept
{
    return pop<fun::string const&>();
}

inline bool Handle::has_irecord() const noexcept
{
    return pop<bool>();
}

inline bool Handle::has_hrecord() const noexcept
{
    return pop<bool>();
}

inline bool Handle::has_frecord() const noexcept
{
    return pop<bool>();
}

inline bool Handle::has_srecord() const noexcept
{
    return pop<bool>();
}

}  // namespace db
}  // namespace swc
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY_UCM_LIB_SWC_DB__HANDLE_H_
