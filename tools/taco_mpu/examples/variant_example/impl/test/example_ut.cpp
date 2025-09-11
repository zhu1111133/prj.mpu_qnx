// Copyright (C) 2025 Robert Bosch GmbH.
// The reproduction, distribution and utilization of this file as well
// as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant of
// a patent, utility model or design.

#include <gtest/gtest.h>
#include "../include/example.h"

TEST(ExampleTest, TEST_CASE_SW___Example_COMPONENT_1)
{
   // Capture output
   testing::internal::CaptureStdout();
   std::cout << EXAMPLE::Hi();
   std::string output = testing::internal::GetCapturedStdout();

   // Verify output
   EXPECT_EQ(output, "Hi Example!");
}

TEST(ExampleTest, TEST_CASE_SW___Example_COMPONENT_2)
{
   // Capture output
   testing::internal::CaptureStdout();
   std::cout << EXAMPLE::Hi();
   std::string output = testing::internal::GetCapturedStdout();

   // Verify output
   EXPECT_EQ(output, "Hi Example!");
}

TEST(ExampleTest, TEST_CASE_SW___Example_COMPONENT_3)
{
   // Capture output
   testing::internal::CaptureStdout();
   std::cout << EXAMPLE::Hi();
   std::string output = testing::internal::GetCapturedStdout();

   // Verify output
   EXPECT_EQ(output, "Hi Example!");
}

TEST(ExampleTest, TEST_CASE_SW___Example_COMPONENT_4)
{
   // Capture output
   testing::internal::CaptureStdout();
   std::cout << EXAMPLE::Hi();
   std::string output = testing::internal::GetCapturedStdout();

   // Verify output
   EXPECT_EQ(output, "Hi Example!");
}
