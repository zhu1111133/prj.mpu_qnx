# ==============================================================================
# C O P Y R I G H T
# ------------------------------------------------------------------------------
# Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
# ==============================================================================

add_library(common STATIC
    src/app.cpp
    src/filewatcher.cpp
    src/logging.cpp
    src/stringutils.cpp
)

target_include_directories(common PUBLIC include)

target_link_libraries(common
    # Library needed since of the usage of ara::Runtime in app.cpp
    # Library is provided by COM
    # In case that applications are not using any COM interaction (like interfaces),
    # then the vrteb_generate_comapi will not be called, and this library will not be
    # included. This will case a compilation error, since the ara::Runtime is undefined!
    ${com-communication-manager_LIBRARIES}
)
