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

// This is a Qualification Test implemented for the BanHeap shared-library functionalities, to
// prove that they are able to detect our heap memory allocations.
//
// This test is part of our Tool Qualification strategy, to verify the correct behavior of the
// library we use to implement our ISO26262 tests and provide evidence of FFI and no heap allocations.
//
// Hence, it has no test-spec and is not qualified according to the xAAP platform process.

// Offered Functionalities/APIs:
// BanHeap: Causes the program to abort when any heap allocation function is invoked.
// PermitHeap: Lifts that restriction, and allows heap allocation where necessary.

#include <new>
#include <gmock/gmock.h>
#include <gtest/gtest.h>
#include <optional>

#include "ban_heap.h"

using ara::core::heap::BanHeap;
using ara::core::heap::PermitHeap;

// Over-aligned type.
// Used to test allocation functions for types
// exceeding __STDCPP_DEFAULT_NEW_ALIGNMENT__
struct alignas(64) OverAligned {
    std::int64_t i_;
};

TEST(BanHeap, AllocationsAreDetected) {
    // malloc() / std::malloc() calls are detected
    {
        testing::internal::CaptureStdout();
        BanHeap(false);
        auto ptr = std::malloc(sizeof(int));
        if(!ptr) {
            FAIL();
        }
        std::free(ptr);
        PermitHeap();
        auto cout = testing::internal::GetCapturedStdout();
        ASSERT_STREQ(cout.c_str(),"[testing][ban_heap] void* malloc(size_t size) called.\n");
    }

    // calloc() / std::calloc() calls are detected
    {
        testing::internal::CaptureStdout();
        BanHeap(false);
        auto ptr = std::calloc(sizeof(int),sizeof(int));
        if(!ptr) {
            FAIL();
        }
        std::free(ptr);
        PermitHeap();
        auto cerr_out = testing::internal::GetCapturedStdout();
        ASSERT_STREQ(cerr_out.c_str(),"[testing][ban_heap] void* calloc(size_t nmemb, size_t size) called.\n");
    }

    // realloc() / std::realloc() calls are detected
    {
        testing::internal::CaptureStdout();
        auto mptr = std::malloc(1);
        BanHeap(false);
        auto ptr = std::realloc(mptr, sizeof(int));
        if(!ptr) {
            FAIL();
        }
        std::free(ptr);
        PermitHeap();
        auto cerr_out = testing::internal::GetCapturedStdout();
        ASSERT_STREQ(cerr_out.c_str(),"[testing][ban_heap] void* realloc(void* ptr, size_t size) called.\n");
    }

    // aligned_alloc(size_t __alignment, size_t __size) call is detected
    {
        testing::internal::CaptureStdout();
        BanHeap(false);
        auto ptr = aligned_alloc(alignof(OverAligned), sizeof(OverAligned));
        if(!ptr) {
            FAIL();
        }
        std::free(ptr);
        PermitHeap();
        auto cerr_out = testing::internal::GetCapturedStdout();
        ASSERT_STREQ(cerr_out.c_str(),"[testing][ban_heap] void *aligned_alloc( size_t alignment, size_t size)\n");
    }

    // void* operator new (std::size_t count) call is detected
    {
        testing::internal::CaptureStdout();
        BanHeap(false);
        auto ptr = ::new int{};
        if(!ptr) {
            FAIL();
        }
        ::delete ptr;
        PermitHeap();
        auto cerr_out = testing::internal::GetCapturedStdout();
        ASSERT_STREQ(cerr_out.c_str(),"[testing][ban_heap] void* operator new (std::size_t count) called.\n[testing][ban_heap] void* malloc(size_t size) called.\n");
    }

    // void* operator new[](std::size_t count) call is detected
    {
        testing::internal::CaptureStdout();
        BanHeap(false);
        auto ptr = ::new int[1];
        if(!ptr) {
            FAIL();
        }
        ::delete[] ptr;
        PermitHeap();
        auto cerr_out = testing::internal::GetCapturedStdout();
        ASSERT_STREQ(cerr_out.c_str(),"[testing][ban_heap] void* operator new[](std::size_t count) called.\n[testing][ban_heap] void* malloc(size_t size) called.\n");
    }

    // void* operator new(std::size_t count, const std::nothrow_t& tag) call is detected
    {
        testing::internal::CaptureStdout();
        BanHeap(false);
        auto ptr = ::new(std::nothrow) int{};
        if(!ptr) {
            FAIL();
        }
        ::delete ptr;
        PermitHeap();
        auto cerr_out = testing::internal::GetCapturedStdout();
        ASSERT_STREQ(cerr_out.c_str(),"[testing][ban_heap] void* operator new(std::size_t count, const std::nothrow_t& tag) called.\n[testing][ban_heap] void* malloc(size_t size) called.\n");
    }

    // void* operator new[](std::size_t count, const std::nothrow_t& tag) call is detected
    {
        testing::internal::CaptureStdout();
        BanHeap(false);
        auto ptr = ::new(std::nothrow) int[1];
        if(!ptr) {
            FAIL();
        }
        ::delete[] ptr;
        PermitHeap();
        auto cerr_out = testing::internal::GetCapturedStdout();
        ASSERT_STREQ(cerr_out.c_str(),"[testing][ban_heap] void* operator new[](std::size_t count, const std::nothrow_t& tag) called.\n[testing][ban_heap] void* malloc(size_t size) called.\n");
    }

    // void* operator new(std::size_t count, std::align_val_t al) call is detected
    {
        testing::internal::CaptureStdout();
        BanHeap(false);
        auto ptr = ::new OverAligned;
        if(!ptr) {
            FAIL();
        }
        ::delete ptr;
        PermitHeap();
        auto cerr_out = testing::internal::GetCapturedStdout();
        ASSERT_STREQ(cerr_out.c_str(),"[testing][ban_heap] void* operator new(std::size_t count, std::align_val_t al) called.\n[testing][ban_heap] void *aligned_alloc( size_t alignment, size_t size)\n");
    }

    // void* operator new[](std::size_t count, std::align_val_t al) call is detected
    {
        testing::internal::CaptureStdout();
        BanHeap(false);
        auto ptr = ::new OverAligned[1];
        if(!ptr) {
            FAIL();
        }
        ::delete[] ptr;
        PermitHeap();
        auto cerr_out = testing::internal::GetCapturedStdout();
        ASSERT_STREQ(cerr_out.c_str(),"[testing][ban_heap] void* operator new[](std::size_t count, std::align_val_t al) called.\n[testing][ban_heap] void *aligned_alloc( size_t alignment, size_t size)\n");
    }

    // void* operator new(std::size_t count, std::align_val_t al, const std::nothrow_t&) call is detected
    {
        testing::internal::CaptureStdout();
        BanHeap(false);
        auto ptr = ::new(std::nothrow) OverAligned;
        if(!ptr) {
            FAIL();
        }
        ::delete ptr;
        PermitHeap();
        auto cerr_out = testing::internal::GetCapturedStdout();
        ASSERT_STREQ(cerr_out.c_str(),"[testing][ban_heap] void* operator new(std::size_t count, std::align_val_t al, const std::nothrow_t&) called.\n[testing][ban_heap] void *aligned_alloc( size_t alignment, size_t size)\n");
    }

    // void* operator new[](std::size_t count, std::align_val_t al, const std::nothrow_t&) call is detected
    {
        testing::internal::CaptureStdout();
        BanHeap(false);
        auto ptr = ::new(std::nothrow) OverAligned[1];
        if(!ptr) {
            FAIL();
        }
        ::delete[] ptr;
        PermitHeap();
        auto cerr_out = testing::internal::GetCapturedStdout();
        ASSERT_STREQ(cerr_out.c_str(),"[testing][ban_heap] void* operator new[](std::size_t count, std::align_val_t al, const std::nothrow_t&) called.\n[testing][ban_heap] void *aligned_alloc( size_t alignment, size_t size)\n");
    }
}
