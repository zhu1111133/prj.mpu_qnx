#ifndef COMMON_TESTMACROS_HPP_INCLUDED
#define COMMON_TESTMACROS_HPP_INCLUDED

#include <gtest/gtest.h>

#define ASSERT_OK(expr) ASSERT_EQ(true, expr)
#define ASSERT_ERR(expr) ASSERT_NE(true, expr)
#define EXPECT_OK(expr) EXPECT_EQ(true, expr)
#define EXPECT_ERR(expr) EXPECT_NE(true, expr)

#endif