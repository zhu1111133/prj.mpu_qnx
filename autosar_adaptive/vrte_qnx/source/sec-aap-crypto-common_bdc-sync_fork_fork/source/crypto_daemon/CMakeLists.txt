# @copyright  2017-2023 Robert Bosch GmbH DENSO Corporation. All rights reserved.

add_subdirectory(svc)
add_subdirectory(exe)

find_package(core-types CONFIG REQUIRED)
find_package(wolfssl CONFIG REQUIRED)
find_package(flatcfg-lib CONFIG REQUIRED)
find_package(log-framework-if CONFIG REQUIRED)
