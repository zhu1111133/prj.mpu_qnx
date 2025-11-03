// Copyright (C) 2025 Robert Bosch GmbH.
// The reproduction, distribution and utilization of this file as well
// as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant of
// a patent, utility model or design.

#include <gtest/gtest.h>
#include "../include/example.h"

/// @rst
/// .. test-case:: TEST_CASE_SW___Example_COMPONENT_1
///    :id: TEST_CASE_SW___Example_COMPONENT_1
///    :verifies: REQ_SW_SwCps_LongEmergency_Request
///    :expected_result: This describes the behaviour that is expected when the test case is executed.
///    :da_safety_integrity: ASIL_A
///    :da_status: Not yet started
///    :da_test_platform: Debugger_SoL
///    :test_regression: Nightly
///    :test_level: Software qualification test level
///    :instruction: ""
///    :da_feature_name: FEATURE_ExampleTACOSoftwareFeatureA
///    :da_safety_relevance: no
///    :precondition: ""
///    :test_design_technique: requirementsbasedtesting
///    :test_input: ""
///    :duration: ""
///    :test_category: ""
///    :postcondition: ""
///    :test_data: ""
///    :test_specification: ""
///
///    **When**::
///
///     Run the Fct_MainProc
///
///    **Scenario**::
///
///     Check if taco equals taco.
///
///    **Given**::
///
///     1. xxx
///
///    **Then**::
///
///     1. xxx
/// @endrst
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
