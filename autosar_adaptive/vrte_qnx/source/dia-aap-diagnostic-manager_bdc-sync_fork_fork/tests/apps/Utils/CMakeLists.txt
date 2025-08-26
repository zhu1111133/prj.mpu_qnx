# @copyright 2023 ETAS GmbH. All rights reserved.

cmake_minimum_required (VERSION 3.13)

set(TEST_APP_UTILS "apps_utils" CACHE INTERNAL "")

add_library(${TEST_APP_UTILS} OBJECT
   "MetaInfoUtil.cpp"
   "MetaInfoUtil.h"
)

target_link_libraries(${TEST_APP_UTILS} PUBLIC
   ${DIA_DIAGNOSTIC_MANAGER_LIB_RB_DIAG}
   ${core-types_LIBRARIES}
)