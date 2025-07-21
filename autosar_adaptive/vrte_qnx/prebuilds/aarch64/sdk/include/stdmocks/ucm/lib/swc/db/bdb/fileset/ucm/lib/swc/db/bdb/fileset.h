//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//==============================================================================

/// @file         ucm/lib/swc/db/bdb/fileset.h
/// @brief
/// @copyright    Robert Bosch GmbH 2021
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY_LIB_UCM_LIB_SWC_DB_BDB__FILESET_H_
#define UCM_AAP_LIBRARY_LIB_UCM_LIB_SWC_DB_BDB__FILESET_H_

#include "ucm/mock/sequence.h"
#include "ucm/lib/utl/dir.h"
#include "ucm/lib/utl/file_io.h"
#include "ucm/lib/swc/db/bdb/header.h"
#include "ucm/lib/utl/posix_fio.h"
#include "ucm/lib/fun/result.h"
#include "ucm/lib/err/error.h"
#include "ucm/lib/swc/db/sec_proxy.h"
#include "ucm/lib/rte/sec/service.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace swc {
namespace db {
namespace bdb {

class FileSet : virtual protected ucm::mock::Sequence
{
public:
    template <typename T>
    using UCMSResult = lib::fun::Result<T, lib::err::Error>;

    explicit FileSet(bool, const fun::string&,
                     rte::sec::Service& sec_service) noexcept
        : sec_service_{sec_service}
    {}

    FileSet(FileSet&&)      = delete;
    FileSet(FileSet const&) = delete;

    FileSet& operator=(FileSet&&)      = delete;
    FileSet& operator=(FileSet const&) = delete;

    virtual ~FileSet() = default;

    Header& header() & noexcept;
    Header header() && noexcept;
    const Header& header() const& noexcept;

    void drop() noexcept {}
    lib::err::Error begin() { return pop<lib::err::Error>(); }
    lib::err::Error abort() { return pop<lib::err::Error>(); }
    lib::err::Error commit() { return pop<lib::err::Error>(); }
    lib::err::Error recover() { return pop<lib::err::Error>(); }
    lib::err::Error cleanup() { return pop<lib::err::Error>(); }

protected:
    bool wlock_{};
    bool begin_{};
    Header header_{};
    fun::string datfile_{};
    fun::string bakfile_{};
    fun::string tmpfile_{};
    fun::string pkpfile_{};
    lib::rte::sec::Service& sec_service_;

    lib::utl::PosixFIO rdfile_{};
    lib::utl::PosixFIO wrfile_{};

    lib::err::Error rd_open() { return pop<lib::err::Error>(); }
    lib::err::Error wr_open() { return pop<lib::err::Error>(); }
    lib::err::Error wr_flush() { return pop<lib::err::Error>(); }

private:
    lib::err::Error datfile_create() { return pop<lib::err::Error>(); }
    lib::err::Error bakfile_create() { return pop<lib::err::Error>(); }
    lib::err::Error tmpfile_create() { return pop<lib::err::Error>(); }
    lib::err::Error bakfile_rename() { return pop<lib::err::Error>(); }
    lib::err::Error tmpfile_rename() { return pop<lib::err::Error>(); }

    lib::err::Error close(lib::utl::PosixFIO&)
    {
        return pop<lib::err::Error>();
    }
    lib::err::Error remove(const fun::string&)
    {
        return pop<lib::err::Error>();
    }

    static UCMSResult<bool> file_exists(const fun::string&)
    {
        bool return_value{pop<bool>()};
        if (return_value) {
            return UCMSResult<bool>::FromValue(pop<bool>());
        }

        return UCMSResult<bool>::FromError(pop<lib::err::Error>());
    }

    lib::err::Error update_checksum(lib::utl::PosixFIO&) noexcept
    {
        return pop<lib::err::Error>();
    }

    lib::err::Error validate_file_checksum(const fun::string&) noexcept
    {
        return pop<lib::err::Error>();
    }
};

inline Header& FileSet::header() & noexcept
{
    return pop<Header&>();
}

inline Header FileSet::header() && noexcept
{
    return pop<Header>();
}

inline const Header& FileSet::header() const& noexcept
{
    return pop<Header const&>();
}

}  // namespace bdb
}  // namespace db
}  // namespace swc
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY_LIB_UCM_LIB_SWC_DB_BDB__FILESET_H_
