#ifndef INC_UTILS_NOISY_MEMORY_RESOURCE_H
#define INC_UTILS_NOISY_MEMORY_RESOURCE_H

#include <ara/core/pmr/memory_resource.h>
#include <iostream>
#include <cstdint>
#include <ara/core/vector.h>

namespace exm
{
namespace utils
{
class NoisyResource : public ara::core::pmr::memory_resource
{
private:
    void* do_allocate(std::size_t bytes, std::size_t alignment) noexcept override;

    void do_deallocate(void* p, std::size_t bytes, std::size_t alignment) noexcept override;

    bool do_is_equal(const ara::core::pmr::memory_resource& other) const noexcept override;
};
} // namespace utils
} // namespace exm
#endif