# =============================================================================
# C O P Y R I G H T
# -----------------------------------------------------------------------------
# Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
# =============================================================================

cmake_minimum_required(VERSION 3.8.2)
project(phm-recovery-lib-test_PT)

set(CMAKE_BUILD_TYPE "RelWithDebInfo" CACHE STRING "Build type: RelWithDebInfo" FORCE)

add_subdirectory(source/lib)
add_subdirectory(source/mock)
