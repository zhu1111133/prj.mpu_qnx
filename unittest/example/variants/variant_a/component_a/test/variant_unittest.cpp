#include "gtest/gtest.h"

#include "variant.h"

namespace unittest
{
  TEST(test_component_a, sayHello)
  {
    testing::internal::CaptureStdout();
    variant();
    ASSERT_EQ(testing::internal::GetCapturedStdout(), "This package is using variant A\n");
  }

}
