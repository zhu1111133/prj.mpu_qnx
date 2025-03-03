//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
/// (c) [2024] by ETAS GmbH and DENSO CORPORATION.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include <algorithm>
#include <set>

#include "ara/core/pmr/safe_memory_resource.h"

// Define a set that uses a custom allocator
template <typename T>
using SafeSet = std::set<T, std::less<T>, ara::core::pmr::polymorphic_allocator<T>>;

int main() {
    ara::core::pmr::safe_memory_resource resource{16000};
    ara::core::pmr::polymorphic_allocator<int> alloc(&resource);

    std::cout << "Operator new WILL be called for the following std::set object" << std::endl;

    // Since std::set uses the default allocator, operator new and delete are called
    std::set<int> new_del_set;
    new_del_set.insert(42);
    new_del_set.insert(1337);
    new_del_set.insert(13);

    std::cout << "Operator new will NOT be called for the following SafeSet instances" << std::endl;

    // Since SafeSet uses a custom allocator, operator new and delete are not called
    SafeSet<int> s1(alloc);
    s1.insert(42);
    s1.insert(1337);
    s1.insert(42);

    SafeSet<int> s2(alloc);
    s2.insert(23);
    s2.insert(12);

    SafeSet<int> s3(alloc);

    std::cout << "STL algorithms operating on the SafeSet will also use the custom allocator\n";
    std::set_union(s1.begin(), s1.end(), s2.begin(), s2.end(), std::inserter(s3, s3.begin()));

    return 0;
}

// Overload global new operators to track memory allocation
void* operator new(std::size_t size) {
    std::cout << "Operator new called" << std::endl;
    return std::malloc(size);
}

void* operator new[](std::size_t size) {
    return ::operator new(size);
}

void* operator new(std::size_t size, const std::nothrow_t&) noexcept {
    return ::operator new(size);
}

void* operator new[](std::size_t size, const std::nothrow_t&) noexcept {
    return ::operator new(size);
}

// Define overloaded delete operators as well to fix AddressSanitizer: alloc-dealloc-mismatch (operator new vs free) issues
void operator delete (void *p) {
  free (p);
}

void operator delete (void *p, const std::nothrow_t&) noexcept {
  return ::operator delete (p);
}

void operator delete (void *p, std::size_t) noexcept {
  return ::operator delete (p, std::nothrow);
}

void operator delete[] (void *p) {
  return ::operator delete (p);
}

void operator delete[] (void *p, const std::nothrow_t&) noexcept {
  return ::operator delete (p, std::nothrow);
}

void operator delete[] (void *p, std::size_t) noexcept {
  return ::operator delete[] (p, std::nothrow);
}
