/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef PIPC_SHMEM_MAPPED_PTR_HPP
#define PIPC_SHMEM_MAPPED_PTR_HPP

#include "Mapping.hpp"

namespace pipc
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
    MappedPtr() = default;

    /** @brief Constructor with a given path name. */
    MappedPtr(const utils::StringView& name)
    {
        init(name);
    }

    /** @brief Initialize the mapped file with a given path name. */
    void init(const utils::StringView& name)
    {
        mapping_.setName(name);
    }

    /**
     * @brief Create the mapped file and construct the object.
     *
     * @return kOk if create succeeded, posix error translated to the corresponding ReturnCode otherwise.
     */
    template<typename... Args>
    ReturnCode create(mode_t mode, Args&&... args)
    {
        auto ret = mapping_.create(psx::GetOflag<T>(), mode, sizeof(T));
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
    ReturnCode open()
    {
        return mapping_.open(psx::GetOflag<T>(), sizeof(T));
    }

    /** @brief Get operator. */
    inline T* get() const noexcept
    {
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

private:
    /** @brief The memory mapping. */
    Mapping mapping_;
};

} // namespace shmem
} // namespace pipc

#endif // PIPC_SHMEM_MAPPED_PTR_HPP
