//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH and ETAS GmbH.
// Any unauthorized copy, use or distribution is an offensive act
// against international law and may be prosecuted under federal law.
// Its content is company confidential.
//==============================================================================

/// @file         VRTE_UT/stdmocks/ucm/lib/ppl/task_file_io/ucm/lib/ppl/task_file_io.h
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCMS_PLATFORM__UCM_LIB_PPL__TASK_FILE_IO_H_
#define UCMS_PLATFORM__UCM_LIB_PPL__TASK_FILE_IO_H_

#include "ucm/mock/sequence.h"
#include "ucm/lib/ppl/task.h"
#include "ucm/lib/err/error.h"
#include "ucm/lib/fun/string.h"
#include "ucm/lib/utl/posix_fio.h"
#include "ucm/lib/dev/posix.h"
#include "ucm/lib/utl/safe_value.h"
#include "ucm/lib/mem/aligned_object.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace ppl {

class TaskFileIO
    : public Task
    , virtual protected ucm::mock::Sequence
{
    using Base = Task;

public:
    using limits_type = utl::SafeValue<off_t>;

protected:
    explicit TaskFileIO(CTorArgs&& args) noexcept
        : Base{std::move(args)}
    {}
    explicit TaskFileIO(CTorArgs&& args,
                        std::unique_ptr<lib::dev::Posix>&&) noexcept
        : Base{std::move(args)}
    {}

public:
    TaskFileIO(TaskFileIO&&)      = delete;
    TaskFileIO(const TaskFileIO&) = delete;

    TaskFileIO& operator=(TaskFileIO&&)      = delete;
    TaskFileIO& operator=(const TaskFileIO&) = delete;

    ~TaskFileIO() = default;

    lib::err::Error file_open() noexcept { return pop<lib::err::Error>(); }

    void set_fileio(fun::string&&, int) noexcept {}

    void set_fileio(fun::string&&, int, mode_t) noexcept {}

    void set_mode(int) noexcept {}

    void set_mode(int, mode_t) noexcept {}

    lib::err::Error set_limits() noexcept { return pop<lib::err::Error>(); }

    lib::err::Error set_limits(off_t) noexcept
    {
        return pop<lib::err::Error>();
    }

    lib::err::Error set_limits(const limits_type&) noexcept
    {
        return pop<lib::err::Error>();
    }

protected:
    bool load_buffer(Token::VBuffInfo&) noexcept { return pop<bool>(); }

    bool save_buffer(const Token::VBuffInfo&) noexcept { return pop<bool>(); }

    bool save_buffer(const Token::CBuffInfo&) noexcept { return pop<bool>(); }

    off_t dataleft() const noexcept { return pop<off_t>(); }
};

}  // namespace ppl
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCMS_PLATFORM__UCM_LIB_PPL__TASK_FILE_IO_H_
