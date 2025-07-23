#=========================================================================================
# C O P Y R I G H T
#-----------------------------------------------------------------------------------------
# Copyright (c) 2022-2024 Robert Bosch GmbH/ETAS GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#=========================================================================================

add_library(com_sd OBJECT
    Client.cpp
    FindServiceDispatcher.cpp
    GatewayClient.cpp
    Runtime.cpp
    Server.cpp
    ServiceHandleFilter.cpp
    Config.cpp
)

target_include_directories(com_sd
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(com_sd
    PUBLIC
        ara_com
        com_config
        com_iam
        com_utils
)

# Header file installation TODO: Shall be replaced with 3.23 FILE_SET, once available.
install(DIRECTORY include/ DESTINATION include/com COMPONENT lib.dev)
