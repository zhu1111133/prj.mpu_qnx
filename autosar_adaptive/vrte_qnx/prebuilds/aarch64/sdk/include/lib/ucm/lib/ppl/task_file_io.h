// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2025 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
//  The reproduction, distribution and utilization of this file as
//  well as the communication of its contents to others without express
//  authorization is prohibited. Offenders will be held liable for the
//  payment of damages. All rights reserved in the event of the grant
//  of a patent, utility model or design.
// =============================================================================

/// @file         ucm/lib/ppl/task_file_io.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2025
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_lib_ppl

#ifndef UCMS_PLATFORM__UCM_LIB_PPL__TASK_FILE_IO_H_
#define UCMS_PLATFORM__UCM_LIB_PPL__TASK_FILE_IO_H_

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/ppl/task.h"
#include "ucm/lib/err/error.h"
#include "ucm/lib/fun/string.h"
#include "ucm/lib/utl/posix_fio.h"
#include "ucm/lib/utl/safe_value.h"
#include "ucm/lib/mem/aligned_object.h"
#include "ucm/lib/dev/posix.h"

/// @addtogroup bosch_vrte_ucm_lib_ppl
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace ppl {

/// @class TaskFileIO task_file_load.h ucm/lib/ppl/task_file_load.h
/// @ingroup bosch_vrte_ucm_lib_ppl
/// @brief Base PPL Task for file I/O.
/// The class implements functionality for I/O operations from a file.
class TaskFileIO : public Task
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(TestUT__ucm_lib_ppl__TaskFileIO, ctor);
    FRIEND_TEST(TestUT__ucm_lib_ppl__TaskFileIO, file_open1);
    FRIEND_TEST(TestUT__ucm_lib_ppl__TaskFileIO, file_open2);
    FRIEND_TEST(TestUT__ucm_lib_ppl__TaskFileIO, file_open3);
    FRIEND_TEST(TestUT__ucm_lib_ppl__TaskFileIO, file_open4);
    FRIEND_TEST(TestUT__ucm_lib_ppl__TaskFileIO, set_fileio);
    FRIEND_TEST(TestUT__ucm_lib_ppl__TaskFileIO, set_limits1);
    FRIEND_TEST(TestUT__ucm_lib_ppl__TaskFileIO, set_limits2);
    FRIEND_TEST(TestUT__ucm_lib_ppl__TaskFileIO, set_limits3);
    FRIEND_TEST(TestUT__ucm_lib_ppl__TaskFileIO, set_limits4);
    FRIEND_TEST(TestUT__ucm_lib_ppl__TaskFileIO, set_limits5);
    FRIEND_TEST(TestUT__ucm_lib_ppl__TaskFileIO, set_limits6);
    FRIEND_TEST(TestUT__ucm_lib_ppl__TaskFileIO, set_limits7);
    FRIEND_TEST(TestUT__ucm_lib_ppl__TaskFileIO, set_limits8);
    FRIEND_TEST(TestUT__ucm_lib_ppl__TaskFileIO, set_limits9);
    FRIEND_TEST(TestUT__ucm_lib_ppl__TaskFileIO, load_buffer1);
    FRIEND_TEST(TestUT__ucm_lib_ppl__TaskFileIO, load_buffer2);
    FRIEND_TEST(TestUT__ucm_lib_ppl__TaskFileIO, load_buffer3);
    FRIEND_TEST(TestUT__ucm_lib_ppl__TaskFileIO, load_buffer4);
    FRIEND_TEST(TestUT__ucm_lib_ppl__TaskFileIO, load_buffer5);
    FRIEND_TEST(TestUT__ucm_lib_ppl__TaskFileIO, load_buffer5_b);
    FRIEND_TEST(TestUT__ucm_lib_ppl__TaskFileIO, load_buffer6);
    FRIEND_TEST(TestUT__ucm_lib_ppl__TaskFileIO, save_buffer1);
    FRIEND_TEST(TestUT__ucm_lib_ppl__TaskFileIO, save_buffer2);
    FRIEND_TEST(TestUT__ucm_lib_ppl__TaskFileIO, save_buffer3);
    FRIEND_TEST(TestUT__ucm_lib_ppl__TaskFileIO, save_buffer4);
    FRIEND_TEST(TestUT__ucm_lib_ppl__TaskFileIO, save_buffer5);
    FRIEND_TEST(TestUT__ucm_lib_ppl__TaskFileIO, save_buffer6);
    FRIEND_TEST(TestUT__ucm_lib_ppl__TaskFileIO, save_buffer7);
    FRIEND_TEST(TestUT__ucm_lib_ppl__TaskFileIO, save_buffer8);
    FRIEND_TEST(TestUT__ucm_lib_ppl__TaskFileIO, set_mode);
    FRIEND_TEST(TestUT__ucm_lib_ppl__TaskFileIO, load_buffer5_dev);
    FRIEND_TEST(TestUT__ucm_lib_ppl__TaskFileIO, load_buffer_fails);
    FRIEND_TEST(TestUT__ucm_lib_ppl__TaskFileIO, save_buffer2_dev);
    FRIEND_TEST(TestUT__ucm_lib_ppl__TaskFileIO, load_buffer_dev_fails);
#endif

    using Base = Task;

public:
    using limits_type = utl::SafeValue<off_t>;

public:
    /// @brief Construct the Task.
    explicit TaskFileIO(CTorArgs&& args) noexcept;

    explicit TaskFileIO(CTorArgs&& args,
                        std::unique_ptr<lib::dev::Posix>&& dev) noexcept;

public:
    TaskFileIO(TaskFileIO&&)      = delete;
    TaskFileIO(const TaskFileIO&) = delete;

    TaskFileIO& operator=(TaskFileIO&&)      = delete;
    TaskFileIO& operator=(const TaskFileIO&) = delete;

    ~TaskFileIO() noexcept;

    /// @brief Open the file for I/O.
    lib::err::Error file_open() noexcept;

    /// @brief Set I/O file and flags.
    void set_fileio(fun::string&& file, int oflags) noexcept;

    /// @brief Set I/O file and flags.
    void set_fileio(fun::string&& file, int oflags, mode_t mode) noexcept;

    void set_mode(int oflags) noexcept;
    void set_mode(int oflags, mode_t mode) noexcept;

    /// @brief Set default limits for file access.
    /// @note The I/O operations are done via pread/pwrite.
    /// The method sets the current file offset at 0.
    lib::err::Error set_limits() noexcept;

    /// @brief Set current offset for file access.
    /// @note The I/O operations are done via pread/pwrite.
    lib::err::Error set_limits(off_t cur) noexcept;

    /// @brief Set current and maximum offset for file access.
    /// @note The I/O operations are done via pread/pwrite.
    lib::err::Error set_limits(const limits_type& value) noexcept;

protected:
    /// @brief Load data from the task file into the vbuff.
    /// @note The I/O offsets are taken from the I/O limits.
    bool load_buffer(Token::VBuffInfo& vbuff) noexcept;

    /// @brief Save the data to the task file from the vbuff.
    /// @note The I/O offsets are taken from the I/O limits.
    bool save_buffer(const Token::VBuffInfo& vbuff) noexcept;

    /// @brief Save the data to the task file from the vbuff.
    /// @note The I/O offsets are taken from the I/O limits.
    bool save_buffer(const Token::CBuffInfo& vbuff) noexcept;

    off_t dataleft() const noexcept;

private:
    /// @brief Save the data to the task file from the vbuff.
    /// @note The I/O offsets are taken from the I/O limits.
    bool save_buffer(const void* buff, std::size_t bsize) noexcept;

    /// @brief Load data from the task file into the vbuff.
    /// @note The I/O offsets are taken from the I/O limits.
    bool
    load_buffer(void* buff, std::size_t bsize, std::size_t& dsize) noexcept;

private:
    int oflags_{0};
    mode_t mode_{0U};
    fun::string file_{};
    limits_type limits_{0, 0, 0};
    mem::AlignedObject<utl::PosixFIO> objfio_{};
    std::unique_ptr<lib::dev::Posix> dev_{};
};

inline off_t TaskFileIO::dataleft() const noexcept
{
    off_t vmax{limits_.vmax()};
    off_t cval{limits_.cval()};
    off_t result{0};
    static_cast<void>(lib::fun::sub_overflow(vmax, cval, &result));
    return result;
}

}  // namespace ppl
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCMS_PLATFORM__UCM_LIB_PPL__TASK_FILE_IO_H_
