// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2021-2022 by Robert Bosch GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
// =============================================================================
//
/// @file      Lib_Timestamp_Existence_UT.cpp
/// @brief     unit tests - implementation
// =============================================================================

#include <ara/tsync/timestamp.h>
#include <gtest/gtest.h>

#include <type_traits>

using namespace ara::tsync;

TEST(Lib_TimeStamp_Existence_UT, TypeExists) {
    ASSERT_TRUE(std::is_constructible<Timestamp>::value);
}
