//==============================================================================================
// C O P Y R I G H T
//----------------------------------------------------------------------------------------------
// (c) 2024 ETAS GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as well as the communication of
// its contents to others without express authorization is prohibited. Offenders will be held
// liable for the payment of damages. All rights reserved in the event of the grant of a patent,
// utility model or design.
//==============================================================================================

#include <ara/core/pmr/safe_memory_resource.h>
#include <ara/core/promise.h>
#include <ara/core/future.h>
#include <ara/core/core_error_domain.h>

#include <gmock/gmock.h>
#include <gtest/gtest.h>

/// @brief Empty test structure type
struct SMALL
{
};

/// @brief Test Structure containing 1 integer and 1 double
struct ID
{
    int i{};
    double d{};
};

/// @brief Test Structure containing 2 double instances
struct DD
{
    double a{};
    double b{};
};

/// @brief Test Structure containing 1 integer, 1 character and 3 double instances
struct DDDCI
{
    double d{};
    double a{};
    double z{};
    char c{};
    int i{};
};

/// @brief Test Structure containing 1 ID, 1 DD and 1 DDDCI test structure types
struct BIG
{
    ID id{};
    DD dd{};
    DDDCI dddci{};
};

/// @addtogroup Future_Promise_CT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///     **Test Case:**
///
///         Verify that the memory storage of ``ara::core::Future`` and ``ara::core::Promise`` instances, when used
///         together with a dedicated ``safe_memory_resource``, can be calculated.
///
///     *Test Design:*
///
///         - The memory needs can be calculated precisely by the user of the Future/Promise type.
///         - The storage provided by the memory_resource is sufficient to be consumed by the created type instances.
///         - The allocated memory is released after the last object that acquired memory via the memory_resource has been destroyed.
///
///     *Test Strategy:*
///
///         This is an Interface-based, Equivalence Class and Resource-Usage evaluation test.
///
///     *Equivalence Class Partitioning:*
///
///          The APIs -
///
///          - :cpp:func:`ara::core::pmr::get_storage_requirement_of_promise`
///          - :cpp:func:`ara::core::pmr::get_storage_requirement_of_callable`
///          - :cpp:func:`ara::core::pmr::get_size_of_promise_instance`
///          - :cpp:func:`ara::core::pmr::get_size_of_callable_instance`
///
///          are templated and hence tested for various different ``T`` types of increasing sizes using the equivalence class
///          partitioning technique. The following classes are created for this purpose:
///
///          - An empty type:
///
///            .. doxygenstruct:: SMALL
///               :project: ara-core
///
///          - An integral/double combination type:
///
///            .. doxygenstruct:: ID
///               :project: ara-core
///
///          - A type comprised of only doubles:
///
///            .. doxygenstruct:: DD
///               :project: ara-core
///
///          - A composition of multiple POD types:
///
///            .. doxygenstruct:: DDDCI
///               :project: ara-core
///
///          - A user-defined type composed of the above types:
///
///            .. doxygenstruct:: BIG
///               :project: ara-core
///
///            *Test Functions:*
///
///            .. doxygenfunction:: Future_Promise_CT::TYPED_TEST(MemReqFixture, OnePromise)
///               :project: ara-core
///
///           .. doxygenfunction:: Future_Promise_CT::TYPED_TEST(MemReqFixture, TwoPromises)
///               :project: ara-core
///
///           .. doxygenfunction:: Future_Promise_CT::TYPED_TEST(MemReqFixture, TwentytwoPromises)
///               :project: ara-core
///
///           .. doxygenfunction:: Future_Promise_CT::TEST(MemReq, lambdaNoCaptureListReturnsInt)
///               :project: ara-core
///
///           .. doxygenfunction:: Future_Promise_CT::TEST(MemReq, lambdaWithCaptureListReturnsInt)
///               :project: ara-core
///
///           .. doxygenfunction:: Future_Promise_CT::TEST(MemReq, lambdaWithCaptureListReturnsResult)
///               :project: ara-core
///
///           .. doxygenfunction:: Future_Promise_CT::TEST(MemReq, lambdaWithCaptureListReturnVoid)
///               :project: ara-core
///
///           .. doxygenfunction:: Future_Promise_CT::TYPED_TEST(MemReqFixtureNoVoid, MultipleCallablesAllocated_WithCaptures)
///               :project: ara-core
///
///           .. doxygenfunction:: Future_Promise_CT::TEST(MemReq, MultipleCallablesAllocated_NoCaptures)
///               :project: ara-core
///
/// @endverbatim

namespace Future_Promise_CT {

using TestTypes =
    ::testing::Types<void, SMALL, ID, DD, DDDCI, BIG>;

    template <typename T>
class MemReqFixture : public ::testing::Test {};

TYPED_TEST_SUITE(MemReqFixture, TestTypes);

TYPED_TEST(MemReqFixture, OnePromise) {
    using T = TypeParam;
    using MemRes = ara::core::pmr::safe_memory_resource;
    using Alloc = ara::core::pmr::polymorphic_allocator<T>;
    std::size_t cap = ara::core::pmr::get_storage_requirement_of_promise<T>();
    void* buffer = ::operator new(cap, std::nothrow);
    MemRes res{buffer, cap};
    Alloc alloc(&res);

    {
        ara::core::Promise<T> p(std::allocator_arg, alloc);
        auto f = p.get_future();
        EXPECT_EQ(res.unused_memory(), 0UL);
    }

    EXPECT_EQ(res.memory_in_use(), 0UL);

    ::operator delete(buffer);
}


TYPED_TEST(MemReqFixture, TwoPromises) {
    using T = TypeParam;
    constexpr std::size_t N = 2;
    using MemRes = ara::core::pmr::safe_memory_resource;
    using Alloc = ara::core::pmr::polymorphic_allocator<T>;

    std::size_t cap = ara::core::pmr::get_storage_requirement_of_promise<T,N>();
    void * buffer = ::operator new(cap,std::nothrow);
    MemRes res{buffer, cap}; 
    Alloc alloc(&res);
     
    {
        std::vector<ara::core::Promise<T>> vec_p;
        std::vector<ara::core::Future<T>> vec_f;
        std::size_t i{0UL};
        while(res.probe_allocation(ara::core::pmr::get_size_of_promise_instance<T>())) {
            vec_p.emplace_back(std::allocator_arg, alloc);
            vec_f.emplace_back(vec_p[i].get_future());
            i++;
        }
        EXPECT_EQ(res.unused_memory(), 0UL);
    }
    
    EXPECT_EQ(res.memory_in_use(), 0UL);
    EXPECT_EQ(res.memory_in_use(), 0UL);

    ::operator delete(buffer);
}


TYPED_TEST(MemReqFixture, TwentytwoPromises) {
    using T = TypeParam;
    constexpr std::size_t N = 22;
    using MemRes = ara::core::pmr::safe_memory_resource;
    using Alloc = ara::core::pmr::polymorphic_allocator<T>;

    std::size_t cap = ara::core::pmr::get_storage_requirement_of_promise<T,N>();
    void * buffer = ::operator new(cap,std::nothrow);
    MemRes res{buffer, cap}; 
    Alloc alloc(&res);
     
    {
        std::vector<ara::core::Promise<T>> vec_p;
        std::vector<ara::core::Future<T>> vec_f;
        std::size_t i{0UL};
        while(res.probe_allocation(ara::core::pmr::get_size_of_promise_instance<T>())) {
            vec_p.emplace_back(std::allocator_arg, alloc);
            vec_f.emplace_back(vec_p[i].get_future());
            i++;
        }
        EXPECT_EQ(res.unused_memory(), 0UL);
    }
    
    EXPECT_EQ(res.memory_in_use(), 0UL);
    EXPECT_EQ(res.memory_in_use(), 0UL);

    ::operator delete(buffer);
}

TEST(MemReq, lambdaNoCaptureListReturnsInt) {

    using T = int;
    auto l = [](ara::core::Future<T> f){ return f.get();};

    using MemRes = ara::core::pmr::safe_memory_resource;
    using AllocP = ara::core::pmr::polymorphic_allocator<T>;
    using AllocL = ara::core::pmr::polymorphic_allocator<decltype(l)>;
  
    std::size_t cap_p = ara::core::pmr::get_storage_requirement_of_promise<T>();
    void * buffer_p = ::operator new(cap_p, std::nothrow);

    std::size_t cap_l = ara::core::pmr::get_storage_requirement_of_callable<decltype(l)>();
    void * buffer_l = ::operator new(cap_l, std::nothrow);

    MemRes res_p{buffer_p, cap_p}; 
    AllocP alloc_p(&res_p);

    MemRes res_l{buffer_l, cap_l}; 
    AllocL alloc_l(&res_l);

    {
        ara::core::Promise<T> p(std::allocator_arg, alloc_p);
        auto f = p.get_future();
        EXPECT_EQ(res_p.unused_memory(), 0UL);
        auto res = f.then(alloc_l, std::move(l));
        p.set_value(42);
        EXPECT_EQ(res.get(), 42);
        EXPECT_EQ(res_l.unused_memory(), 0UL);
    }
    
    EXPECT_EQ(res_p.memory_in_use(), 0UL);
    EXPECT_EQ(res_l.memory_in_use(), 0UL);

    ::operator delete(buffer_p);
    ::operator delete(buffer_l);

}

TEST(MemReq, lambdaWithCaptureListReturnsInt) {

    using T = int;
    int i = 1;
    int j = 2;
    int k = 3;
    auto l = [&i, &j, &k](ara::core::Future<T> f){return i+j+k+f.get();};

    using MemRes = ara::core::pmr::safe_memory_resource;
    using AllocP = ara::core::pmr::polymorphic_allocator<T>;
    using AllocL = ara::core::pmr::polymorphic_allocator<decltype(l)>;
  
    std::size_t cap_p = ara::core::pmr::get_storage_requirement_of_promise<T>();
    void * buffer_p = ::operator new(cap_p, std::nothrow);

    std::size_t cap_l = ara::core::pmr::get_storage_requirement_of_callable<decltype(l)>();
    void * buffer_l = ::operator new(cap_l, std::nothrow);

    MemRes res_p{buffer_p, cap_p}; 
    AllocP alloc_p(&res_p);

    MemRes res_l{buffer_l, cap_l}; 
    AllocL alloc_l(&res_l);

    {
        ara::core::Promise<T> p(std::allocator_arg, alloc_p);
        auto f = p.get_future();
        EXPECT_EQ(res_p.unused_memory(), 0U); 
        auto res = f.then(alloc_l, std::move(l));
        p.set_value(4);
        EXPECT_EQ(res.get(), 1+2+3+4);
        EXPECT_EQ(res_l.unused_memory(), 0U); 
        
    }
    
    EXPECT_EQ(res_p.memory_in_use(), 0UL);
    EXPECT_EQ(res_l.memory_in_use(), 0UL);

    ::operator delete(buffer_p);
    ::operator delete(buffer_l);

}

TEST(MemReq, lambdaWithCaptureListReturnsResult) {

    using T = int;
    int i = 1;
    int j = 2;
    int k = 3;
    auto l = [&i, &j, &k](ara::core::Future<T> f){return ara::core::Result<T>(i+j+k+f.get());};

    using MemRes = ara::core::pmr::safe_memory_resource;
    using AllocP = ara::core::pmr::polymorphic_allocator<T>;
    using AllocL = ara::core::pmr::polymorphic_allocator<decltype(l)>;
  
    std::size_t cap_p = ara::core::pmr::get_storage_requirement_of_promise<T>();
    void * buffer_p = ::operator new(cap_p, std::nothrow);

    std::size_t cap_l = ara::core::pmr::get_storage_requirement_of_callable<decltype(l)>();
    void * buffer_l = ::operator new(cap_l, std::nothrow);

    MemRes res_p{buffer_p, cap_p}; 
    AllocP alloc_p(&res_p);

    MemRes res_l{buffer_l, cap_l}; 
    AllocL alloc_l(&res_l);

    {
        ara::core::Promise<T> p(std::allocator_arg, alloc_p);
        auto f = p.get_future();
        EXPECT_EQ(res_p.unused_memory(), 0UL); 
        auto res = f.then(alloc_l, std::move(l));
        p.SetResult(4);
        EXPECT_EQ(res.GetResult().Value(), 1+2+3+4);
        EXPECT_EQ(res_l.unused_memory(), 0UL); 
    }
    
    EXPECT_EQ(res_p.memory_in_use(), 0UL);
    EXPECT_EQ(res_l.memory_in_use(), 0UL);

    ::operator delete(buffer_p);
    ::operator delete(buffer_l);

}

TEST(MemReq, lambdaWithCaptureListReturnVoid) {

    using T = std::uint64_t;
    std::uint64_t i = 1;
    std::uint64_t j = 2;
    std::uint64_t k = 3;
    auto l = [&i, &j, &k](ara::core::Future<T> f){
        EXPECT_EQ(i+j+k+f.get(), 1+2+3+4);
    };

    using MemRes = ara::core::pmr::safe_memory_resource;
    using AllocP = ara::core::pmr::polymorphic_allocator<T>;
    using AllocL = ara::core::pmr::polymorphic_allocator<decltype(l)>;
  
    std::size_t cap_p = ara::core::pmr::get_storage_requirement_of_promise<T>();
    void * buffer_p = ::operator new(cap_p, std::nothrow);

    std::size_t cap_l = ara::core::pmr::get_storage_requirement_of_callable<decltype(l)>();
    void * buffer_l = ::operator new(cap_l, std::nothrow);

    MemRes res_p{buffer_p, cap_p}; 
    AllocP alloc_p(&res_p);

    MemRes res_l{buffer_l, cap_l}; 
    AllocL alloc_l(&res_l);

    {
        ara::core::Promise<T> p(std::allocator_arg, alloc_p);
        auto f = p.get_future();
        EXPECT_EQ(res_p.unused_memory(), 0UL);
        auto res = f.then(alloc_l, std::move(l));
        p.set_value(4);
        EXPECT_EQ(res_l.unused_memory(), 0UL);
    }
    
    EXPECT_EQ(res_p.memory_in_use(), 0UL);
    EXPECT_EQ(res_l.memory_in_use(), 0UL);

    ::operator delete(buffer_p);
    ::operator delete(buffer_l);
}

using TestTypes_NoVoid = ::testing::Types<bool, int, double, long long, SMALL, ID, DD, DDDCI, BIG>;

template <typename T>
class MemReqFixtureNoVoid : public ::testing::Test {};

TYPED_TEST_SUITE(MemReqFixtureNoVoid, TestTypes_NoVoid);

TYPED_TEST(MemReqFixtureNoVoid, MultipleCallablesAllocated_WithCaptures) {
    using T = TypeParam;
    T i{}, j{}, k{}, l{};
    DDDCI dddci;

    auto get_function = [&i, &j, &k, &l, &dddci]() {
        return [&i, &j, &k, l, dddci](ara::core::Future<std::size_t> f) { return f.get() + 1; };
    };

    constexpr std::size_t N = 7;
    using MemRes = ara::core::pmr::safe_memory_resource;
    using Alloc = ara::core::pmr::polymorphic_allocator<T>;

    auto lambda = get_function();

    std::size_t cap = ara::core::pmr::get_storage_requirement_of_callable<decltype(lambda), N>();
    void* buffer = ::operator new(cap, std::nothrow);
    MemRes res{buffer, cap};
    Alloc alloc(&res);

    std::size_t lambda_size = ara::core::pmr::get_size_of_callable_instance<decltype(lambda)>();

    {
        std::vector<ara::core::Promise<std::size_t>> vec_p;
        std::vector<ara::core::Future<std::size_t>> vec_f;
        std::size_t i{0UL};

        while (res.probe_allocation(lambda_size)) {
            auto lambda2 = get_function();
            vec_p.emplace_back();
            auto f = vec_p[i].get_future();
            vec_f.emplace_back(f.then(alloc, std::move(lambda2)));
            i++;
        }

        EXPECT_EQ(i, N);
        for (std::size_t j = 0; j < i; j++) {
            vec_p[j].set_value(j);
            EXPECT_EQ(vec_f[j].get(), j + 1);
        }
    }

    EXPECT_EQ(res.memory_in_use(), 0UL);

    ::operator delete(buffer);
}

TEST(MemReq, MultipleCallablesAllocated_NoCaptures) {
    using T = long long;

    constexpr std::size_t N = 20;
    using MemRes = ara::core::pmr::safe_memory_resource;
    using Alloc = ara::core::pmr::polymorphic_allocator<T>;

    auto lambda = [](ara::core::Future<T> f) { return f.get() + 1; };

    std::size_t cap = ara::core::pmr::get_storage_requirement_of_callable<decltype(lambda), N>();
    void* buffer = ::operator new(cap, std::nothrow);
    MemRes res{buffer, cap};
    Alloc alloc(&res);

    {
        std::vector<ara::core::Promise<T>> vec_p;
        std::vector<ara::core::Future<T>> vec_f;
        std::size_t i{0UL};
        while (res.probe_allocation(ara::core::pmr::get_size_of_callable_instance<decltype(lambda)>())) {
            if (i == N - 1) {
                EXPECT_EQ(ara::core::pmr::get_size_of_callable_instance<decltype(lambda)>(),
                          res.unused_memory() - ara::core::tlsf::internal::USED_BLOCK_HEADER_SIZE);
            }
            auto lambda2 = [](ara::core::Future<T> f) { return f.get() + 1; };
            vec_p.emplace_back();
            auto f = vec_p[i].get_future();
            vec_f.emplace_back(f.then(alloc, std::move(lambda2)));
            i++;
        }
        EXPECT_EQ(res.unused_memory(), 0UL);
        EXPECT_EQ(i, N);
        for (std::size_t j = 0; j < i; j++) {
            vec_p[j].set_value(j);
            EXPECT_EQ(vec_f[j].get(), j + 1);
        }
    }

    EXPECT_EQ(res.memory_in_use(), 0UL);

    ::operator delete(buffer);
}

} // namespace Future_Promise_CT
