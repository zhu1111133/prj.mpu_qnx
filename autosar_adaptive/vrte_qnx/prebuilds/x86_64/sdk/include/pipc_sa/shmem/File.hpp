//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// © 2021-2024, Robert Bosch GmbH and ETAS GmbH and DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef PIPC_SA_SHMEM_FILE_HPP
#define PIPC_SA_SHMEM_FILE_HPP

#include "pipc_sa/psx/Psx.hpp"
#include "pipc_sa/utils/ErrorHandler.hpp"
#include "pipc_sa/utils/FixedString.hpp"
#include "pipc_sa/utils/StringView.hpp"

namespace pipc_sa
{
namespace shmem
{
/**
 * @brief A generic file object in shmem.
 *
 * The file object acts as a posix wrapper for calls to open(), close() etc.
 *
 * @todo
 * Check out whether we can let the class Mapping own a File instead of doing
 * file-related operations manually.
 */
class File final
{
    using ErrorType    = utils::ErrorType;
    using ErrorHandler = utils::ErrorHandler;

public:
    /** @brief The default constructor. */
    File() : fd_(-1)
    {
    }

    /** @brief Copy constructor not allowed. */
    File(const File&) = delete;

    /** @brief Move constructor not allowed. */
    File(File&&) = delete;

    /** @brief The destructor. */
    ~File()
    {
        if (fd_ != -1)
        {
            static_cast<void>(close());
            static_cast<void>(unlink());
        }
    }

    /** @brief Copy assignment operator not allowed. */
    File& operator=(const File&) = delete;

    /** @brief Move assignment operator not allowed. */
    File& operator=(File&&) = delete;

    /** @brief Get the underlying file descriptor. */
    int getFd() const
    {
        return fd_;
    }

    /** @brief Get the file size. */
    size_t getSize() const
    {
        return size_;
    }

    /**
     * @brief Create a new file.
     *
     * @return true if the creation was successful, false otherwise
     */
    // clang-format off
    /* RULECHECKER_comment(2, 1, check_max_parameters, "The parameters two to four are passed to a subfunction.", true) */
    // clang-format on
    bool create(utils::StringView path, mode_t mode, size_t size, bool exclusive = false)
    {
        path_        = path;
        size_        = size;
        bool success = false;
        // clang-format off
        /* RULECHECKER_comment(2, 2, check_bitop_type, "operators use signed operands because we are not allowed to modify their values", true_no_defect) */
        // clang-format on
        int flags = O_CREAT | O_RDWR;
        if (exclusive)
        {
            // clang-format off
            /* RULECHECKER_comment(2, 2, check_bitop_type, "operators use signed operands because we are not allowed to modify their values", true_no_defect) */
            // clang-format on
            flags |= O_EXCL;
        }

        auto originalMask = psx::umask(0117U);

        fd_ = psx::open(path_.data(), flags, mode);

        static_cast<void>(psx::umask(originalMask));

        if (fd_ >= 0)
        {
            auto ret = psx::ftruncate(fd_, static_cast<off_t>(size_));
            if (ret == 0)
            {
                success = true;
            }
            else
            {
                static_cast<void>(close());
                static_cast<void>(unlink());
                fd_ = -1;
                ErrorHandler::Error(ErrorType::kPosix, "ftruncate in File::create");
            }
        }
        else
        {
            ErrorHandler::Error(ErrorType::kPosix, "open in File::create");
        }
        return success;
    }

    /**
     * @brief Close the File.
     *
     * @return true if successful, false if failed - errno will store the error.
     */
    // clang-format off
    /* RULECHECKER_comment(2, 2, check_member_function_missing_const, "posix call alters the state of the object", true_no_defect) */
    // clang-format on
    bool close()
    {
        return (psx::close(fd_) == 0);
    }

    /**
     * @brief Unlink the File.
     *
     * @return true if successful, false if failed - errno will store the error.
     */
    // clang-format off
    /* RULECHECKER_comment(2, 2, check_member_function_missing_const, "posix call alters the state of the object", true_no_defect) */
    // clang-format on
    bool unlink()
    {
        return (psx::unlink(path_.data()) == 0);
    }

    /** @brief Get the file path. */
    utils::StringView getPath() const
    {
        return static_cast<utils::StringView>(path_.data());
    }

private:
    /** @brief The path of the file. */
    utils::FixedString<255U> path_{};
    /** @brief The size of the file. */
    size_t size_{};
    /** @brief The file descriptor associated with the file. */
    int fd_;
};

} // namespace shmem
} // namespace pipc_sa

#endif // PIPC_SA_SHMEM_FILE_HPP
