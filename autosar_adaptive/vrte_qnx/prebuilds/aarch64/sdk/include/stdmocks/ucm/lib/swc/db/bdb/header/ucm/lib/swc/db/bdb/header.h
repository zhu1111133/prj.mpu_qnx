//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2025 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH and ETAS GmbH.
// Any unauthorized copy, use or distribution is an offensive act against
// international law and may be prosecuted under federal law.
// Its content is company confidential.
//==============================================================================

/// @file         tests/VRTE_UT/mocks/ucm/lib/swc/db/bdb/header/ucm/lib/swc/db/bdb/header.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2025
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY_LIB_UCM_LIB_SWC_DB_BDB__HEADER_H_
#define UCM_AAP_LIBRARY_LIB_UCM_LIB_SWC_DB_BDB__HEADER_H_

#include <cstring>

#include "ucm/lib/utl/file_io.h"
#include "ucm/lib/fun/cpputils.h"
#include "ucm/lib/swc/db/types.h"
#include "ucm/lib/utl/fio_cache.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace swc {
namespace db {
namespace bdb {

struct Header : virtual protected ucm::mock::Sequence
{
    static lib::err::Error
    io_load(utl::PosixFIO&, fun::string& str)
    {
        const fun::string& t_str = pop<const fun::string&>();
        str += t_str;
        return pop<lib::err::Error>();
    }

    static lib::err::Error
    io_load(utl::FIO_Cache&, fun::string& str) noexcept
    {
        const fun::string& t_str = pop<const fun::string&>();
        str += t_str;
        return pop<lib::err::Error>();
    }


    static lib::err::Error
    io_save(utl::PosixFIO&, const fun::string&) noexcept
    {
        return pop<lib::err::Error>();
    }

    static lib::err::Error
    io_load(utl::FIO_Cache&, void* buff, size_t size)
    {
        const void* t_buff = pop<const void*>();
        size_t t_size      = pop<size_t>();
        memcpy(buff, t_buff, std::min(t_size, size));
        return pop<lib::err::Error>();
    }

    static lib::err::Error
    io_load(utl::PosixFIO&, void* buff, size_t size)
    {
        const void* t_buff = pop<const void*>();
        size_t t_size      = pop<size_t>();
        memcpy(buff, t_buff, std::min(t_size, size));
        return pop<lib::err::Error>();
    }

    static lib::err::Error
    io_save(utl::PosixFIO&, const void*, size_t)
    {
        return pop<lib::err::Error>();
    }

    static lib::err::Error
    io_pload(utl::PosixFIO&, off_t, void* const, size_t) noexcept
    {
        return pop<lib::err::Error>();
    }

    static lib::err::Error
    io_psave(utl::PosixFIO&, off_t, const void*, size_t) noexcept
    {
        return pop<lib::err::Error>();
    }

    struct Fields final
    {
        uint32_t magic_;       // Magic number
        unique_type count_;    // Number of records
        unique_type unique_;   // First available unique
        tstamp_type created_;  // When the history file was created
        tstamp_type updated_;  // When the history file was updated
        uint32_t checksum_;
    } __attribute__((packed));

    constexpr static std::size_t fields_size() noexcept;

    constexpr static std::size_t fields_write_size() noexcept;

    constexpr static std::size_t fields_zeropad_size() noexcept;

    explicit Header() {}

    explicit Header(const Fields&) {}

    Header(Header&&)      = default;
    Header(Header const&) = default;

    Header& operator=(Header&&)      = default;
    Header& operator=(Header const&) = default;

    ~Header() = default;

    lib::err::Error load(lib::utl::PosixFIO&) noexcept
    {
        return pop<lib::err::Error>();
    }
    lib::err::Error save(lib::utl::PosixFIO&) noexcept
    {
        return pop<lib::err::Error>();
    }

    lib::err::Error pload(lib::utl::PosixFIO&) noexcept
    {
        return pop<lib::err::Error>();
    }
    lib::err::Error psave(lib::utl::PosixFIO&) noexcept
    {
        return pop<lib::err::Error>();
    }

    Fields& fields() & noexcept;
    Fields fields() && noexcept;
    const Fields& fields() const& noexcept;

    void set_checksum(uint32_t) noexcept {}

    uint32_t get_checksum() noexcept { return pop<uint32_t>(); }

    lib::err::Error update_checksum(lib::utl::PosixFIO&, uint32_t) noexcept
    {
        return pop<lib::err::Error>();
    }

    /// @brief Convert the fields in the Fields object from network to host byte order.
    static void fields_ntoh(const Fields&, Fields&) noexcept {}

    /// @brief Convert the fields in the Fields object from host to network byte order.
    static void fields_hton(const Fields&, Fields&) noexcept {}

private:
    Fields fields_{};
};

inline Header::Fields& Header::fields() & noexcept
{
    return fields_;
}

inline Header::Fields Header::fields() && noexcept
{
    return fields_;
}

inline const Header::Fields& Header::fields() const& noexcept
{
    return fields_;
}

constexpr inline std::size_t Header::fields_size() noexcept
{
    return sizeof(Fields);
}

constexpr inline std::size_t Header::fields_write_size() noexcept
{
    return fun::align_up(static_cast<uint32_t>(sizeof(Fields)),
                         static_cast<uint32_t>(64));
}

constexpr inline std::size_t Header::fields_zeropad_size() noexcept
{
    return fields_write_size() - fields_size();
}

}  // namespace bdb
}  // namespace db
}  // namespace swc
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY_LIB_UCM_LIB_SWC_DB_BDB__HEADER_H_
