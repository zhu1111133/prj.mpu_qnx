// =============================================================================================
//  C O P Y R I G H T
// ---------------------------------------------------------------------------------------------
// @copyright (c) [2023] by Robert Bosch GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
// =============================================================================================

#include <dlfcn.h>
#include <gmock/gmock-matchers.h>
#include <gmock/gmock.h>
#include <gtest/gtest.h>
#include <malloc.h>

#include <bitset>
#include <chrono>
#include <cmath>
#include <codecvt>
#include <fstream>
#include <locale>
#include <thread>

#include "ara/core/error_domain.h"
#include "ara/core/string.h"
#include "ara/core/vector.h"


#include "../include/exception_mem_pool.h"

extern "C" void abort_handler(int signo) {
    (void)signo;
#ifdef __CTC__
    _Pragma("CTC APPEND");
#endif
}

using namespace ara::core;

using ::testing::Eq;
using ::testing::Lt;
using ::testing::Ne;
using ::testing::Not;

static std::size_t malloc_count = 0UL;
static std::size_t operator_new_count = 0UL;

// Overwriting malloc on QNX leads to a core dump
#ifndef __QNX__
void* malloc(size_t size) {
    static void* (*real_malloc)(size_t) = nullptr;
    if (!real_malloc) {
        real_malloc = (void* (*)(size_t))dlsym(RTLD_NEXT, "malloc");
    }
    void* p = real_malloc(size);
    malloc_count++;
    return p;
}
#endif

class StaticExceptionsTest : public ::testing::Test {
   protected:
    void SetUp(void) {
        signal(SIGABRT, &abort_handler);
        malloc_count = 0;
        operator_new_count = 0;
    }

    void TearDown(void) {
        malloc_count = 0;
        operator_new_count = 0;
    }
};

TEST_F(StaticExceptionsTest, OutOfRange_CorrectFuncUsed_NoMallocCalled) {
    ara::core::Vector<int> v{1, 2, 3, 4};
    malloc_count = 0;
    operator_new_count = 0;
    try {
        v.at(5);
        FAIL();
    } catch (const std::out_of_range& e) {
        EXPECT_EQ(malloc_count, 0);
        EXPECT_EQ(operator_new_count, 0);
        EXPECT_EQ(ara::core::get_exception_pool_used_segments(), 2);
        EXPECT_EQ(ara::core::String(e.what()),
#ifdef __QNX__
                  ara::core::String("vector"));
#else
                  ara::core::String("vector::_M_range_check: __n (which is 5) >= this->size() (which is 4)"));
#endif
    }
    EXPECT_EQ(ara::core::get_exception_pool_used_segments(), 0);
}

TEST_F(StaticExceptionsTest, InvalidArgument_CorrectFuncUsed_NoMallocCalled) {
    try {
        std::bitset<4> b{"0102"};
        FAIL();
    } catch (const std::invalid_argument& e) {
        EXPECT_EQ(malloc_count, 0);
        EXPECT_EQ(operator_new_count, 0);
        EXPECT_EQ(ara::core::get_exception_pool_used_segments(), 2);
        EXPECT_EQ(ara::core::String(e.what()),
#ifdef __QNX__
                  ara::core::String("bitset string ctor has invalid argument")
#else
                  ara::core::String("bitset::_M_copy_from_ptr")
#endif
        );
    }
    EXPECT_EQ(ara::core::get_exception_pool_used_segments(), 0);
}

TEST_F(StaticExceptionsTest, LengthError_CorrectFuncUsed_NoMallocCalled) {
    ara::core::Vector<int> v{1, 2, 3, 4};
    malloc_count = 0;
    operator_new_count = 0;
    try {
        v.reserve(v.max_size() + 1);
        FAIL();
#ifdef __QNX__
    } catch (const std::bad_alloc& e) {
    }
#else
    } catch (const std::length_error& e) {
        EXPECT_EQ(malloc_count, 0);
        EXPECT_EQ(operator_new_count, 0);
        EXPECT_EQ(ara::core::get_exception_pool_used_segments(), 2);
        EXPECT_EQ(ara::core::String(e.what()), ara::core::String("vector::reserve"));
    }
#endif
    EXPECT_EQ(ara::core::get_exception_pool_used_segments(), 0);
}

TEST_F(StaticExceptionsTest, RuntimeError_CorrectFuncUsed_NoMallocCalled) {
    const char* ptr = nullptr;
    try {
        std::locale{ptr};
        FAIL();
    } catch (const std::runtime_error& e) {
        EXPECT_EQ(malloc_count, 0);
        EXPECT_EQ(operator_new_count, 0);
        EXPECT_EQ(ara::core::get_exception_pool_used_segments(), 2);
        EXPECT_EQ(ara::core::String(e.what()),
#ifdef __QNX__
                  ara::core::String("locale constructed with null")
#else
                  ara::core::String("locale::locale null not valid")
#endif
        );
    }
    EXPECT_EQ(ara::core::get_exception_pool_used_segments(), 0);
}

TEST_F(StaticExceptionsTest, RangeError_CorrectFuncUsed_NoMallocCalled) {
    std::string invalid = "\xC3\x28";
    try {
        std::wstring_convert<std::codecvt_utf8<wchar_t>> converter;
        converter.from_bytes(invalid);
        FAIL();
    } catch (const std::range_error& e) {
        EXPECT_EQ(operator_new_count, 2);
        EXPECT_EQ(ara::core::get_exception_pool_used_segments(), 2);
        EXPECT_EQ(ara::core::String(e.what()),
#ifdef __QNX__
                  ara::core::String("wstring_convert: from_bytes error")
#else
                  ara::core::String("wstring_convert::from_bytes")
#endif
        );
    }
    EXPECT_EQ(ara::core::get_exception_pool_used_segments(), 0);
}

TEST_F(StaticExceptionsTest, OverflowError_CorrectFuncUsed_NoMallocCalled) {
    std::bitset<65> b{"11111111111111111111111111111111111111111111111111111111111111111"};
    try {
        unsigned long x = b.to_ulong();
        (void)x;
        FAIL();
    } catch (const std::overflow_error& e) {
        EXPECT_EQ(malloc_count, 0);
        EXPECT_EQ(operator_new_count, 0);
        EXPECT_EQ(ara::core::get_exception_pool_used_segments(), 2);
        EXPECT_EQ(ara::core::String(e.what()),
#ifdef __QNX__
                  ara::core::String("bitset to_ulong overflow error")
#else
                  ara::core::String("_Base_bitset::_M_do_to_ulong")
#endif
        );
    }
    EXPECT_EQ(ara::core::get_exception_pool_used_segments(), 0);
}

// TEST_F(StaticExceptionsTest, IosFailure_CorrectFuncUsed_NoMallocCalled) {
//     std::ifstream f("invalid");
//     malloc_count = 0;
//     try {
//         f.exceptions(f.failbit);
//         FAIL();
// // #ifdef __QNX__
//     } catch (const std::ios_base::failure& e) {
// // #else
//     // } catch (const ara::core::IOSBaseFailure& e) {
//         // EXPECT_EQ(malloc_count, 2);
// // #endif
//         EXPECT_EQ(ara::core::String(e.what()),
// #ifdef __QNX__
//                   ara::core::String("ios_base::clear: unspecified iostream_category error")
// #else
//                   ara::core::String("basic_ios::clear")
// #endif
//         );
//     }
// }

TEST_F(StaticExceptionsTest, RangeError_VeryLongName_IsTruncated) {
    const char* msg =
        "This long message will be truncated aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa";
    try {
        std::__throw_range_error(msg);
    } catch (const std::range_error& e) {
        EXPECT_EQ(malloc_count, 0);
        EXPECT_THAT(std::string(e.what()), ::testing::EndsWith("... <<Message truncated, too long>>"));
    }
}

struct MyExcept {
    MyExcept() {
        for (int i = 0; i < 64; i++) {
            data[i] = i;
        }
    }
    ~MyExcept() {
        for (int i = 0; i < 64; i++) {
            EXPECT_EQ(i, data[i]);
        }
    }
    int data[64];
};

TEST_F(StaticExceptionsTest, MemoryPool_Exception_AllocatedInPool) {
    EXPECT_EQ(ara::core::get_exception_pool_used_segments(), 0);
    try {
        throw MyExcept{};
    } catch (...) {
        EXPECT_EQ(malloc_count, 0);
        EXPECT_EQ(ara::core::get_exception_pool_used_segments(), 1);
    }
    EXPECT_EQ(ara::core::get_exception_pool_used_segments(), 0);
}

TEST_F(StaticExceptionsTest, MemoryPool_ExceptionPtr_AllocatedInPool) {
    EXPECT_EQ(ara::core::get_exception_pool_used_segments(), 0);
    std::exception_ptr eptr;

    try {
        throw MyExcept{};
    } catch (...) {
        try {
            EXPECT_EQ(ara::core::get_exception_pool_used_segments(), 1);
            eptr = std::current_exception();
            std::rethrow_exception(eptr);
        } catch (...) {
            EXPECT_EQ(ara::core::get_exception_pool_used_segments(), 2);
        }
    }
}

TEST_F(StaticExceptionsTest, MemoryPool_ExceptionTooLarge_Terminates) {
    class TooLarge {
        char buffer[ara::core::internal::buffer_size + 1];
    };
    EXPECT_DEATH(throw(TooLarge{}), "");
}

void recursive_thrower(std::size_t max_depth, std::size_t current_depth = 0UL) {
    if (current_depth >= max_depth) {
        return;
    } else {
        try {
            throw MyExcept{};
        } catch (...) {
            recursive_thrower(max_depth, current_depth + 1);
        }
    }
}

TEST_F(StaticExceptionsTest, Throw_MaxAmountOfExceptions_NoAbort) {
    EXPECT_NO_FATAL_FAILURE(recursive_thrower(ara::core::internal::number_exceptions));
}

TEST_F(StaticExceptionsTest, Throw_TooManyExceptions_Abort) {
    EXPECT_DEATH(recursive_thrower(ara::core::internal::number_exceptions + 1), "");
}

TEST_F(StaticExceptionsTest, FeeException_MemoryLeak_Abort) {
    void* ptr = nullptr;
    EXPECT_DEATH(__cxxabiv1::__cxa_free_exception(ptr), "");
}

TEST_F(StaticExceptionsTest, MemoryPool_ComplexAllocOrder_AllocDeallocCorrectly) {
    auto t = std::thread([]() {
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
        try {
            throw MyExcept{};
        } catch (...) {
            EXPECT_EQ(ara::core::get_exception_pool_used_segments(), 2);
            std::this_thread::sleep_for(std::chrono::milliseconds(2000));
        }
    });

    try {
        throw MyExcept{};
    } catch (...) {
        EXPECT_EQ(ara::core::get_exception_pool_used_segments(), 1);
        std::this_thread::sleep_for(std::chrono::milliseconds(1000));
    }
    EXPECT_EQ(ara::core::get_exception_pool_used_segments(), 1);

    try {
        throw MyExcept{};
    } catch (...) {
        EXPECT_EQ(ara::core::get_exception_pool_used_segments(), 2);
    }
    t.join();
    EXPECT_EQ(ara::core::get_exception_pool_used_segments(), 0);
}

TEST_F(StaticExceptionsTest, Throw_MultipleThreads_NoRaceCondition) {
    std::vector<std::thread> threads{};
    for (std::size_t i = 0UL; i < 5UL; i++) {
        for (std::size_t j = 0UL; j < ara::core::internal::number_exceptions; j++) {
            threads.push_back(std::thread([]() {
                std::this_thread::sleep_for(std::chrono::milliseconds(std::rand() % 100));
                try {
                    throw MyExcept{};
                } catch (...) {
                }
            }));
        }
        // Malloc should only be called when creating the threads
        std::size_t nr_mallocs_for_threads = malloc_count;
        for (auto& t : threads) {
            t.join();
        }
        EXPECT_EQ(ara::core::get_exception_pool_used_segments(), 0);
        EXPECT_EQ(malloc_count, nr_mallocs_for_threads);
        threads.clear();
    }
}

void* operator new(std::size_t size) {
    operator_new_count++;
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
