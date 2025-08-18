//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         tests/VRTE_UT/ucm/lib/dbs/fio_buffer/ucm/lib/dbs/fio_buffer.h
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_lib_dbs

#ifndef UCMS_PLATFORM__UCM_LIB_DBS__FIO_BUFFER_H_
#define UCMS_PLATFORM__UCM_LIB_DBS__FIO_BUFFER_H_

#include "ucm/mock/sequence.h"

#include "ucm/lib/dbs/types.h"
#include "ucm/lib/utl/posix_fd.h"
#include "ucm/lib/utl/posix_fio.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace dbs {

class FIOBuffer final : virtual protected ucm::mock::Sequence
{
public:
    static err::Error clone(FIOBuffer&, FIOBuffer&) noexcept
    { return pop<err::Error>(); }

    explicit FIOBuffer(fun::string&&, std::size_t, std::size_t) noexcept {}

    FIOBuffer(FIOBuffer&&)      = delete;
    FIOBuffer(const FIOBuffer&) = delete;

    FIOBuffer& operator=(FIOBuffer&&)      = delete;
    FIOBuffer& operator=(const FIOBuffer&) = delete;

    ~FIOBuffer() = default;

    void auto_unlink(bool) noexcept {}

    lib::err::Error fsync() noexcept
    { return pop<lib::err::Error>(); }

    err::Error fopen(int, mode_t mode = 0) noexcept
    { (void)mode; return pop<lib::err::Error>(); }

    err::Error fclose() noexcept
    { return pop<lib::err::Error>(); }

    err::Error fread() noexcept
    { return pop<lib::err::Error>(); }

    err::Error fread(vcmember_type, vcmember_type) noexcept
    { return pop<lib::err::Error>(); }

    err::Error fwrite() noexcept
    { return pop<lib::err::Error>(); }

    err::Error fwrite(vcmember_type, vcmember_type) noexcept
    { return pop<lib::err::Error>(); }

    err::Error fallocate() noexcept
    { return pop<lib::err::Error>(); }

    err::Error fallocate(vcmember_type, vcmember_type) noexcept
    { return pop<lib::err::Error>(); }

    lib::err::Error fdatasync() noexcept
    { return pop<lib::err::Error>(); }

    template<typename T,
        std::enable_if_t<std::is_integral<T>::value, bool> = true>
    fun::Result<T, err::Error> fsize() noexcept
    {
        using Error = err::Error;
        using Result = fun::Result<T, Error>;

        bool value = pop<bool>();
        if (value) {
            return Result(pop<T>());
        }
        else {
            return Result(pop<Error>());
        }
    }

    template<typename T,
        std::enable_if_t<std::is_pointer<T>::value, bool> = true>
    T mapquick(std::size_t) noexcept
    { return pop<T>(); }

    fun::Result<void*, err::Error>
    mapblock(std::size_t, std::size_t) noexcept
    {
        using Error = lib::err::Error;
        using Result = lib::fun::Result<void*, Error>;

        bool value = pop<bool>();
        if (value) {
            return Result(pop<void*>());
        }
        else {
            return Result(pop<Error>());
        }
    }

    void fadvise(off_t, off_t, int) noexcept {}
};

}  // namespace dbs
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCMS_PLATFORM__UCM_LIB_DBS__FIO_BUFFER_H_
