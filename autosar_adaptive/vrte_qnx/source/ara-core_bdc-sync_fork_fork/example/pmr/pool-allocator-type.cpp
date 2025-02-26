//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
/// @copyright (c) [2023] by Robert Bosch GmbH and ETAS GmbH
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include <iostream>
#include <vector>
#include <deque>
#include <map>
#include <sstream>

#include <ara/core/pmr/memory_resource.h>
#include <ara/core/pmr/safe_memory_resource.h>
#include <ara/core/string.h>

/// @brief Accessor to a named memory pool
/// @note Usable for types accepting an allocator as template argument following the C++ named requirements: Allocator
/// @tparam T  type 
/// @tparam Tag  Tag of GlobalSafeMemoryPool 
template<class T, class Tag>
class PoolAllocator
{
    public:
        typedef T value_type; // see C++ named requirements: Allocator 
        typedef typename ara::core::pmr::GlobalSafeMemoryPool<Tag> TaggedMemoryPool ; // <--- this is the memory pool going to be used by PoolAllocator
        PoolAllocator() = default; // see C++ named requirements: Allocator 
        template<class U>
        constexpr PoolAllocator(const PoolAllocator<U, Tag>&) noexcept {} // see C++ named requirements: Allocator 
        T* allocate(std::size_t n) { // see C++ named requirements: Allocator 
            auto p = TaggedMemoryPool::get().allocate(n*sizeof(T));
            report(p,n);
            return static_cast<T*>(p);
        }
        void deallocate(T* p, std::size_t n) noexcept { // see C++ named requirements: Allocator 
            report(p,n,0);
            TaggedMemoryPool::get().deallocate(p);
        }
    private:
    // for demonstration purposes only
    void report(void* p, std::size_t n, bool alloc = true) const {
        std::cout << (alloc ? "Alloc: " : "Dealloc: ") << sizeof(T) * n
                << " bytes at " << std::hex << std::showbase
                << reinterpret_cast<void*>(p) << std::dec << '\n';
    }   
};

template<class T, class U, class Tag>
bool operator==(const PoolAllocator <T, Tag>& , const PoolAllocator <U, Tag>& ) { return true; }

template<class T, class U, class Tag>
bool operator!=(const PoolAllocator <T, Tag>& , const PoolAllocator <U, Tag>& ) { return false; }

namespace your {
namespace fc_name_or_something_else {
namespace internal {
    // Creating name for the memory pool 
    // Each global memory pool is accessed with its respective type representing the name of the pool 
    class YourMemoryPoolName {
    };
}
}
}

using ExampleMemoryPoolName = your::fc_name_or_something_else::internal::YourMemoryPoolName;
// Defining the types using the PoolAllocator to access the memory pool with the name ExampleMemoryPoolName

template< class T >
using Deque = std::deque<T, PoolAllocator<T, ExampleMemoryPoolName>>;

using String = ara::core::internal::basic_string<char, std::char_traits<char>, PoolAllocator<char, ExampleMemoryPoolName>>;

template<
    class Key,
    class T,
    class Compare = std::less<Key>
> 
using Map = std::map<Key, T, Compare, PoolAllocator<std::pair<const Key, T>, ExampleMemoryPoolName>>;

template< class T >
using Vector = std::vector<T, PoolAllocator<T,ExampleMemoryPoolName>>;

// Many stl types accept an allocator as a template argument. The PoolAllocator can also be used here.
// basic_stringstream does not offer a constructor that accepts an allocator as an argument before cpp20. 
// The following line is the only way to inject an allocator.
using StringStream = std::basic_stringstream<char, std::char_traits<char>, PoolAllocator<char,ExampleMemoryPoolName>>;

// Function cluster init function
void fc_init() {
    // Init stuff
    // ...
    // Initialize global memory pools
    auto MP_CAP = 16777216; // calculate this number based on configuration, or similar
    ara::core::pmr::GlobalSafeMemoryPool<ExampleMemoryPoolName>::get().initialize(MP_CAP);
}

// Function cluster deinit function
void fc_deinit() {
    // Deinit stuff
    // ...
    // Deinitialize global memory pools
    ara::core::pmr::GlobalSafeMemoryPool<ExampleMemoryPoolName>::get().deinitialize();
}

int main() {
  
  // Initialize function cluster, set up memory pool
  fc_init();

  // Do stuff, create objects
  // !!!!! report kRunning to EXM !!!
  // Scoping here to make sure that all objects are deallocated before the cluster is deinitialized
  {
    // Deque example 
    Deque<String> d{"I'm ", "greeting ", "you ", "from space!"};
    d.push_front("core-types says: ");
    d.push_back(" Bye!");
    for (auto n : d)
        std::cout << n << ' ';
    std::cout << '\n';  
    
    // Map example
    Map<String, Vector<double>> calibrationData{{String{"An enum would be the better choice as key here, "}, Vector<double>{1., 3., 4., 5., 5.}}};
    calibrationData[String(" anyway, this is a demo ")] = Vector<double>{2.,3.,4.,5.,6.};
    calibrationData[String(" and not a design guideline!")] = Vector<double>{3,5,7.,5.,123.};
    assert(calibrationData.get_allocator() == d.get_allocator());
    assert(not (calibrationData.get_allocator() != d.get_allocator()));
    
    // StringStream example
    StringStream ss;
    ss << 100 << ' ' << 200;
    int foo,bar;
    ss >> foo >> bar;
    std::cout << "foo: " << foo << '\n';
    std::cout << "bar: " << bar << '\n';

    // ways to access the global memory pool
    std::cout << Deque<String>::allocator_type::TaggedMemoryPool::get().memory_in_use() << std::endl;
    std::cout << String::allocator_type::TaggedMemoryPool::get().unused_memory()  << std::endl;
    std::cout << ara::core::pmr::GlobalSafeMemoryPool<your::fc_name_or_something_else::internal::YourMemoryPoolName>::get().check_integrity() << std::endl;
  }

  // Deinitialize function cluster and memory pool
  fc_deinit();
}