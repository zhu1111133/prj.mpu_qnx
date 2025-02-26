//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      tests/VRTE_UT/heap_trace_UT/heap_trace_UT.cpp
/// @brief     unit test for heap_trace
/// @copyright Robert Bosch GmbH 2023
/// @author    VRTE StM Team
//
//=============================================================================

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#define private public
#define protected public
#define dlsym Mock_dlsym
#include "bosch/vrte/stm/heap/tracer.cpp"
#undef dlsym
#undef protected
#undef public

// Mocks imported from "stm-generic-lib" package
#include "bosch/vrte/stm/mock_logging.hpp"
#include "mock_dlfcn.hpp"

using ::testing::_;
using ::testing::Return;

class Tracerr_UT : public StateManagementTest
{
public:
    int    heap_trace_enabled;
    size_t heap_value;
};

TEST_F(Tracerr_UT, enableTracerWorks)
{
    heap_trace_enabled = 0;
    EXPECT_CALL(*g_mockdlfcn, dlsym(RTLD_NEXT, "_heap_trace_enabled")).WillOnce(Return(&heap_trace_enabled));
    EXPECT_NO_THROW(bosch::vrte::stm::heap::Tracer::Enable());
    EXPECT_EQ(heap_trace_enabled, 1);
}

TEST_F(Tracerr_UT, enableTracerFails)
{
    heap_trace_enabled = 0;
    EXPECT_CALL(*g_mockdlfcn, dlsym(RTLD_NEXT, "_heap_trace_enabled")).WillOnce(Return(nullptr));
    EXPECT_NO_THROW(bosch::vrte::stm::heap::Tracer::Enable());
    EXPECT_EQ(heap_trace_enabled, 0);
}

TEST_F(Tracerr_UT, disableTracerWorks)
{
    heap_trace_enabled = 1;
    EXPECT_CALL(*g_mockdlfcn, dlsym(RTLD_NEXT, "_heap_trace_enabled")).WillOnce(Return(&heap_trace_enabled));
    EXPECT_NO_THROW(bosch::vrte::stm::heap::Tracer::Disable());
    EXPECT_EQ(heap_trace_enabled, 0);
}

TEST_F(Tracerr_UT, disableTracerFails)
{
    heap_trace_enabled = 1;
    EXPECT_CALL(*g_mockdlfcn, dlsym(RTLD_NEXT, "_heap_trace_enabled")).WillOnce(Return(nullptr));
    EXPECT_NO_THROW(bosch::vrte::stm::heap::Tracer::Disable());
    EXPECT_EQ(heap_trace_enabled, 1);
}

TEST_F(Tracerr_UT, GetCurrentUsedMemoryWorks)
{
    heap_value = 1000000U;
    EXPECT_CALL(*g_mockdlfcn, dlsym(RTLD_NEXT, "_heap_trace_memory_current")).WillOnce(Return(&heap_value));
    auto size = bosch::vrte::stm::heap::Tracer::GetCurrentUsedMemory();
    EXPECT_EQ(size, 1000000U);
}

TEST_F(Tracerr_UT, GetCurrentUsedMemoryFails)
{
    heap_value = 1000000U;
    EXPECT_CALL(*g_mockdlfcn, dlsym(RTLD_NEXT, "_heap_trace_memory_current")).WillOnce(Return(nullptr));
    auto size = bosch::vrte::stm::heap::Tracer::GetCurrentUsedMemory();
    EXPECT_EQ(size, 0U);
}

TEST_F(Tracerr_UT, GetMaxUsedMemoryWorks)
{
    heap_value = 1000000U;
    EXPECT_CALL(*g_mockdlfcn, dlsym(RTLD_NEXT, "_heap_trace_memory_max")).WillOnce(Return(&heap_value));
    auto size = bosch::vrte::stm::heap::Tracer::GetMaxUsedMemory();
    EXPECT_EQ(size, 1000000U);
}

TEST_F(Tracerr_UT, GetMaxUsedMemoryFails)
{
    heap_value = 1000000U;
    EXPECT_CALL(*g_mockdlfcn, dlsym(RTLD_NEXT, "_heap_trace_memory_max")).WillOnce(Return(nullptr));
    auto size = bosch::vrte::stm::heap::Tracer::GetMaxUsedMemory();
    EXPECT_EQ(size, 0U);
}
