#include "gtest/gtest.h"

TEST(APP1, SayHelloWorld)
{
    std::cout << "Hello World." << std::endl;

    ASSERT_FALSE(false);
}