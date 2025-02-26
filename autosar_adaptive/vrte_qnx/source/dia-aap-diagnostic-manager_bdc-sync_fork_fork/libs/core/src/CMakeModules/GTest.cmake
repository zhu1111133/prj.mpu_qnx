# \copyright  (c) 2019-2022 Robert Bosch GmbH. All rights reserved. code copied from
# \copyright  (c) 2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
# https://google.github.io/googletest/quickstart-cmake.html
cmake_minimum_required (VERSION 3.14)

include (FetchContent)
FetchContent_Declare (
   googletest
   GIT_REPOSITORY cm_gerrit:external/oss/google/googletest
   GIT_TAG release-1.12.1
)

# For Windows: Prevent overriding the parent project's compiler/linker settings
set (gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable (googletest)

enable_testing ()
include (GoogleTest)
