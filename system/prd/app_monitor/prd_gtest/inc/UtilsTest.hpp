#ifndef UtilsTest_H
#define UtilsTest_H

#include <gtest/gtest.h>
#define protected public
#define private public

#define ASSERT_OK(expr) ASSERT_EQ(true, expr)
#define ASSERT_ERR(expr) ASSERT_NE(true, expr)
#define EXPECT_OK(expr) EXPECT_EQ(true, expr)
#define EXPECT_ERR(expr) EXPECT_NE(true, expr)
class UtilsTest : public ::testing::Test
{
protected:
    UtilsTest();
    ~UtilsTest();
    void SetUp();
    void TearDown();

public:
    static void SetUpTestCase();
    static void TearDownTestCase();
private:
};

#endif