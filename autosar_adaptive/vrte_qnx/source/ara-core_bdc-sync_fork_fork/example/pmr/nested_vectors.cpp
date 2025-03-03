//==============================================================================================
// C O P Y R I G H T
//----------------------------------------------------------------------------------------------
// (c) 2024 Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as well as the communication of
// its contents to others without express authorization is prohibited. Offenders will be held
// liable for the payment of damages. All rights reserved in the event of the grant of a patent,
// utility model or design.
//==============================================================================================

#include "ara/core/vector.h"
#include "ara/core/pmr/safe_memory_resource.h"

/// @brief Allocator, which provides access to a GlobalSafeMemoryPool via Tag  
/// @tparam T   Allocator value type 
/// @tparam Tag GlobalSafeMemoryPool access type 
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
            return static_cast<T*>(p);
        }
        void deallocate(T* p, std::size_t) noexcept { // see C++ named requirements: Allocator 
            TaggedMemoryPool::get().deallocate(p);
        }
};
/// @brief Equality comparison operator
/// @return true
template<class T, class U, class Tag>
bool operator==(const PoolAllocator <T, Tag>& , const PoolAllocator <U, Tag>& ) { return true; }

/// @brief Inequality comparison operator
/// @return false
template<class T, class U, class Tag>
bool operator!=(const PoolAllocator <T, Tag>& , const PoolAllocator <U, Tag>& ) { return false; }

/// @brief GlobalSafeMemoryPool Tag type
class TagOuter{};

/// @brief GlobalSafeMemoryPool Tag type
class TagFC{};

/// @brief GlobalSafeMemoryPool Tag type
class TagAction{};

/// @brief Type alias to ara::core::Vector using PoolAllocator as allocator
template <class T, class Tag>
using EXMVec = ara::core::Vector<T, PoolAllocator<T,Tag>>;

/// @brief Some struct containing two Vectors
struct FcToAction
{
    EXMVec<int, TagFC> fc;
    EXMVec<double, TagAction> action;
};

int main() {

    // Initialization Code

    // Calculating the memory requirements for a ara::core::Vector<FcToAction>, where FcToAction itself contains 2 
    // Vectors of type int and double. Each Vector has it's own memory pool in this example.

    const std::size_t elm_outer = 10; // number of elements of the outer vector
    const std::size_t elm = 15; // number of elements of the inner vectors fc and action
    
    std::size_t cap_outer_vec = ara::core::pmr::calculate_vector_capacity_in_bytes<FcToAction>(elm_outer);
    // calculate_vector_capacity_in_bytes assumes that a new memory pool will be created
    // some bookkeeping overhead will be added by calculate_vector_capacity_in_bytes,
    // this needs to be subtracted as this will be considered for the outer vector.
    std::size_t surplus = (elm_outer - 1) * ara::core::tlsf::internal::USED_BLOCK_HEADER_SIZE;
    std::size_t cap_fc_vec = (elm_outer * ara::core::pmr::calculate_vector_capacity_in_bytes<int>(elm)) - surplus;
    std::size_t cap_action_vec = (elm_outer * ara::core::pmr::calculate_vector_capacity_in_bytes<double>(elm)) - surplus;

    ara::core::pmr::GlobalSafeMemoryPool<TagOuter>::get().initialize(cap_outer_vec);
    ara::core::pmr::GlobalSafeMemoryPool<TagFC>::get().initialize(cap_fc_vec);
    ara::core::pmr::GlobalSafeMemoryPool<TagAction>::get().initialize(cap_action_vec);

    {  // Business logic

        EXMVec<FcToAction, TagOuter> vec(elm_outer);  // constructs the vector with elm_outer default-inserted instances of FcToAction.

        for(auto & e : vec) {
            e.fc.reserve(elm); // reserve capacity for elm elements
            e.action.reserve(elm); // reserve capacity for elm elements
        }

        // push elements into the vector
        for(auto & e : vec) { 
            for(std::size_t i{0}; i < elm; ++i) {
                e.fc.push_back(static_cast<int>(i));
                e.action.push_back(static_cast<double>(i)+static_cast<double>(i)/10);
            }
        }

        std::cout << "FC: \n";
        for(const auto & e : vec) {
            for(const auto & e_fc : e.fc) {
                std::cout << e_fc << " "; 
            }
            std::cout << std::endl;
        }
        std::cout << std::endl;

        std::cout << "Action: \n";
        for(const auto & e : vec) {
            for(const auto & e_a : e.action) {
                std::cout << e_a << " "; 
            }
            std::cout << std::endl;
        }
        std::cout << std::endl;

        std::cout << "unused memory in memory pool associated wih tag TagOuter: " << ara::core::pmr::GlobalSafeMemoryPool<TagOuter>::get().unused_memory() << std::endl;
        std::cout << "unused memory in memory pool associated wih tag TagFC: " <<  ara::core::pmr::GlobalSafeMemoryPool<TagFC>::get().unused_memory() << std::endl;
        std::cout << "unused memory in memory pool associated wih tag TagAction: " << ara::core::pmr::GlobalSafeMemoryPool<TagAction>::get().unused_memory() << std::endl;
    }

    // Deinitialization Code
    ara::core::pmr::GlobalSafeMemoryPool<TagOuter>::get().deinitialize();
    ara::core::pmr::GlobalSafeMemoryPool<TagFC>::get().deinitialize();
    ara::core::pmr::GlobalSafeMemoryPool<TagAction>::get().deinitialize();
}
