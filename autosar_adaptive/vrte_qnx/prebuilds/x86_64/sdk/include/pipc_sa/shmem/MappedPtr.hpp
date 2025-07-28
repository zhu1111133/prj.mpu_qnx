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

#ifndef PIPC_SA_SHMEM_MAPPED_PTR_HPP
#define PIPC_SA_SHMEM_MAPPED_PTR_HPP

#include "Mapping.hpp"
#include "pipc_sa/ReturnCode.hpp"

namespace pipc_sa
{
namespace shmem
{
/**
 * @brief A pointer with a memory mapping.
 *
 * The object of type T can be accessed through a memory mapping
 * with a given file name. This class acts as a smart pointer for it.
 */
template<typename T>
class MappedPtr
{
public:
    /** @brief Default constructor. */
    MappedPtr() noexcept : status_(ReturnCode::kNotInitialized), mapping_()
    {
    }

    /**
     * @brief Constructor with a given path name.
     *
     * @note as the constructor must be noexcept, the success or failure is
     *       stored in the status_ member. Before using the instance, the user
     *       code must check with `getStatus()` if the instance is valid or not.
     */
    explicit MappedPtr(utils::StringView name) noexcept : status_(ReturnCode::kNotInitialized), mapping_()
    {
        static_cast<void>(init(name));
    }

    /**
     * @brief Initialize the mapped file with a given path name.
     *
     * @return kOk if the object is successfully initialized, kNotInitialized otherwise.
     */
    ReturnCode init(utils::StringView name) noexcept
    {
        if (mapping_.setName(name) != ReturnCode::kOk)
        {
            status_ = ReturnCode::kInvalidInput;
        }
        else
        {
            status_ = ReturnCode::kOk;
        }
        return status_;
    }

    /** @brief Get the status of the MappedPtr object. */
    ReturnCode getStatus() const noexcept
    {
        return status_;
    }

    /**
     * @brief Create the mapped file and construct the object.
     *        The used mapped file is always created with r/w permissions.
     *        If a const type is used in T, the type itself prevents further overwriting.
     *
     * @return kOk if create succeeded, posix error translated to the corresponding ReturnCode otherwise.
     */
    template<typename... Args>
    ReturnCode create(mode_t mode, Args&&... args) noexcept(noexcept(T(std::forward<Args>(args)...)))
    {
        if (status_ == ReturnCode::kNotInitialized)
        {
            return status_;
        }

        auto ret = mapping_.create(O_RDWR, mode, sizeof(T));
        if (ret != ReturnCode::kOk)
        {
            return ret;
        }
        new (mapping_.get()) T(std::forward<Args>(args)...);
        return ReturnCode::kOk;
    }

    /**
     * @brief Open the mapped file, size can manually be overriden if required.
     *
     * @return kOk if open succeeded, posix error translated to the corresponding ReturnCode otherwise.
     */
    ReturnCode open() noexcept
    {
        if (status_ == ReturnCode::kNotInitialized)
        {
            return status_;
        }

        return mapping_.open(psx::GetOflag<T>(), sizeof(T));
    }

    /** @brief Get operator. */
    inline T* get() const noexcept
    {
        // clang-format off
        // A reinterpretation cast is used with the address obtained from the function (mapping_.get()) as the argument.
        /* RULECHECKER_comment(2, 1, check_reinterpret_cast, "The reinterpret_cast on 'T*' is possible without problems as the address range is the same. See callers of get() for the rationale.", true) */
        // clang-format on
        return reinterpret_cast<T*>(mapping_.get());
    }

    /** @brief Dereference operations. */
    inline T& operator*() const noexcept
    {
        return *get();
    }
    inline T* operator->() const noexcept
    {
        return get();
    }
    /** @brief Get the file descriptor of the mapped file. */
    int getFd() const noexcept
    {
        return mapping_.getFd();
    }

private:
    /** @brief Construction status of the object */
    ReturnCode status_;

    /** @brief The memory mapping. */
    Mapping mapping_;
};

} // namespace shmem
} // namespace pipc_sa

#endif // PIPC_SA_SHMEM_MAPPED_PTR_HPP
