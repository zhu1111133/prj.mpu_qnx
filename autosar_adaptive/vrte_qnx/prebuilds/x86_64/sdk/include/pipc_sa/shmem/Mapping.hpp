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

#ifndef PIPC_SA_SHMEM_MAPPING_HPP
#define PIPC_SA_SHMEM_MAPPING_HPP

#include "pipc_sa/ReturnCode.hpp"
#include "pipc_sa/psx/Psx.hpp"
#include "pipc_sa/utils/ErrnoToReturnCode.hpp"
#include "pipc_sa/utils/FixedString.hpp"
#include "pipc_sa/utils/StringView.hpp"

#include <climits> // NAME_MAX
#include <utility>

namespace pipc_sa
{
namespace shmem
{
/**
 * @brief Wrapper for a POSIX shared memory mapping.
 *
 * Creates or opens a mapping in the process' address space based on a file
 * name.
 *
 * @todo
 * Provide a clear definition for "name" and "path" and translations (which is portable).
 * For now we prepend everything with a slash coming into this class.
 */
class Mapping final
{
public:
    /** @brief Longest possible name (including added '/') */
    static constexpr std::size_t MAX_NAME_SIZE = 255U;
    static_assert(MAX_NAME_SIZE <= static_cast<size_t>(NAME_MAX), "Names cannot be longer than (POSIX) NAME_MAX");

    Mapping() noexcept : addr_(nullptr)
    {
    }

    /** @brief No copy operations. */
    Mapping(const Mapping&)            = delete;
    Mapping& operator=(const Mapping&) = delete;

    /** @brief Move constructor. */
    Mapping(Mapping&& other) noexcept : addr_(nullptr)
    {
        *this = std::move(other);
    }

    /** @brief Move assignment operator. */
    Mapping& operator=(Mapping&& other) noexcept
    {
        if (this != &other)
        {
            name_       = other.name_;
            size_       = other.size_;
            addr_       = other.addr_;
            created_    = other.created_;
            fd_         = other.fd_;
            other.addr_ = nullptr;
        }
        return *this;
    }

    ~Mapping()
    {
        static_cast<void>(close());
    }

    /** @brief Get the underlying file descriptor. */
    int getFd() const
    {
        return fd_;
    }

    /** @brief Get the name of the mapping. */
    utils::StringView getName() const
    {
        return static_cast<utils::StringView>(name_);
    }

    /** @brief Set the name of the mapping separately. */
    ReturnCode setName(utils::StringView name)
    {
        if ((!name.isValid()) || ((name.length() + 1UL) > MAX_NAME_SIZE) || (name.length() == 0UL))
        {
            return ReturnCode::kInvalidInput;
        }
        name_ = '/';
        name_ += name;
        return ReturnCode::kOk;
    }

    template<size_t N>
    ReturnCode setName(utils::FixedString<N> name)
    {
        return setName(static_cast<utils::StringView>(name));
    }

    /**
     * @brief Create a new mapping with resetting the name.
     *
     * @return kOk if create succeeded, posix error translated to the corresponding ReturnCode otherwise.
     */
    // clang-format off
    /* RULECHECKER_comment(2, 1, check_max_parameters, "The parameters two to four are passed to a subfunction.", true_no_defect) */
    // clang-format on
    ReturnCode create(const char* name, int oflag, mode_t mode, size_t size)
    {
        if (setName(static_cast<utils::StringView>(name)) != ReturnCode::kOk)
        {
            return ReturnCode::kInvalidInput;
        }

        return create(oflag, mode, size);
    }

    /**
     * @brief Create a new mapping without resetting the name.
     *
     * @return kOk if create succeeded, posix error translated to the corresponding ReturnCode otherwise.
     */
    ReturnCode create(int oflag, mode_t mode, size_t size)
    {
        static_cast<void>(close());
        size_    = size;
        created_ = true;

        auto originalMask = psx::umask(0117U);

        // clang-format off
        /* RULECHECKER_comment(2, 2, check_bitop_type, "operators use signed operands because we are not allowed to modify their values", true_no_defect) */
        // clang-format on
        fd_ = psx::shm_open(name_.data(), O_CREAT | O_RDWR | O_EXCL, mode);

        static_cast<void>(psx::umask(originalMask));

        if (fd_ < 0)
        {
            return utils::ErrnoToReturnCode(psx::get_errno());
        }

        auto ret = psx::ftruncate(fd_, static_cast<off_t>(size));
        if (ret != 0)
        {
            static_cast<void>(psx::close(fd_));
            return utils::ErrnoToReturnCode(psx::get_errno());
        }
        auto err = mapAndLock(oflag);
        if (err != 0)
        {
            return utils::ErrnoToReturnCode(err);
        }
        return ReturnCode::kOk;
    }

    /**
     * @brief Open a new mapping with resetting the name.
     *
     * @return kOk if open succeeded, posix error translated to the corresponding ReturnCode otherwise.
     */
    ReturnCode open(const char* name, int oflag, size_t size)
    {
        if (setName(static_cast<utils::StringView>(name)) != ReturnCode::kOk)
        {
            return ReturnCode::kInvalidInput;
        }

        return open(oflag, size);
    }

    /**
     * @brief Open the mapping without resetting the name.
     *
     * @return kOk if open succeeded, posix error translated to the corresponding ReturnCode otherwise.
     */
    ReturnCode open(int oflag, size_t size)
    {
        static_cast<void>(close());
        size_    = size;
        created_ = false;
        // TODO: Weird race condition!? Due to OS or another fault?
        // Observed when opening the sample storage in multiple places.
        // Mitigation placed here in order to not duplicate it in multiple areas of the code.
        // PWI 31720
        bool opened = false;
        size_t i    = 0U;
        while (i < 3U)
        {
            i++;
            fd_ = psx::shm_open(name_.data(), oflag, 0U);
            if (fd_ >= 0)
            {
                opened = true;
                break;
            }
            // perform the retries only in case of EBUSY error
            if (psx::get_errno() != EBUSY)
            {
                break;
            }
        }
        if (!opened)
        {
            return utils::ErrnoToReturnCode(psx::get_errno());
        }

        auto err = mapAndLock(oflag);
        if (err != 0)
        {
            return utils::ErrnoToReturnCode(err);
        }
        return ReturnCode::kOk;
    }

    /**
     * @brief Close the mapping.
     *
     * @return kOk if close succeeded, posix error translated to the corresponding ReturnCode otherwise.
     */
    ReturnCode close()
    {
        ReturnCode result = ReturnCode::kOk;
        if (addr_ != nullptr)
        {
            static_cast<void>(psx::close(fd_));
            static_cast<void>(psx::munmap(addr_, size_));
            if (created_)
            {
                if (psx::shm_unlink(name_.data()) == -1)
                {
                    result = utils::ErrnoToReturnCode(psx::get_errno());
                }
            }
            addr_ = nullptr;
        }
        return result;
    }

    /** @brief Get the mapped address. */
    inline void* get() const noexcept
    {
        return addr_;
    }

private:
    /**
     * @brief Convert an oflag value to a prot value.
     *
     * @param oflag The oflag value.
     * @return int The prot value.
     */
    static int OflagToProt(int oflag)
    {
        int prot;
        switch (oflag)
        {
        case O_RDONLY:
            prot = PROT_READ;
            break;
        case O_WRONLY:
            prot = PROT_WRITE;
            break;
        case O_RDWR:
        default:
            // clang-format off
            /* RULECHECKER_comment(2, 2, check_bitop_type, "operators use signed operands because we are not allowed to modify their values", true_no_defect) */
            // clang-format on
            prot = (PROT_READ | PROT_WRITE);
            break;
        }
        return prot;
    }

    /**
     * @brief Helper function to map and lock the memory.
     *
     * @return int Posix errno.
     */
    int mapAndLock(int oflag)
    {
        addr_ = psx::mmap(nullptr, size_, OflagToProt(oflag), MAP_SHARED, fd_, 0);
        // clang-format off
        /* RULECHECKER_comment(2, 1, check_c_style_cast, "This is the definition provided by the OS and does a C-style cast.", true) */
        // clang-format on
        if (addr_ == MAP_FAILED)
        {
            int errnoValue = psx::get_errno();
            addr_          = nullptr;
            static_cast<void>(psx::close(fd_));
            return errnoValue;
        }
        // clang-format off
        // coverity[cert_mem52_cpp_violation:FALSE] The error value of the mmap function is MAP_FAILED, therefore there is no need to check nullptr.
        if (psx::mlock(addr_, size_) == -1)
        // clang-format on
        {
            int errnoValue = psx::get_errno();
            // clang-format off
            // coverity[cert_mem52_cpp_violation:FALSE] The error value of the mmap function is MAP_FAILED, therefore there is no need to check nullptr.
            static_cast<void>(psx::munmap(addr_, size_));
            // clang-format on
            addr_ = nullptr;
            static_cast<void>(psx::close(fd_));
            return errnoValue;
        }
        return 0;
    }

    /** @brief Name of the associated file. */
    utils::FixedString<MAX_NAME_SIZE> name_{};
    /** @brief Size in Bytes of the mapping. */
    size_t size_{};
    /** @brief Start address of the mapping. */
    void* addr_;
    /** @brief The underlying file descriptor. */
    int fd_{};
    /** @brief Flag to check whether the file was created (false=open, true=create). */
    bool created_{};
};

} // namespace shmem
} // namespace pipc_sa

#endif // PIPC_SA_SHMEM_MAPPING_HPP
