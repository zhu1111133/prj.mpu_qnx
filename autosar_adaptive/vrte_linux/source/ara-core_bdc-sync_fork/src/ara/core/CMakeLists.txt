#=============================================================================
# C O P Y R I G H T
#-----------------------------------------------------------------------------
# Copyright (c) 2021-2022 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#=============================================================================

add_library(${PROJECT_NAME}
	SHARED
		${PROJECT_SOURCE_DIR}/src/ara/core/initialization.cpp
		${PROJECT_SOURCE_DIR}/src/ara/core/init/scanner.h
		${PROJECT_SOURCE_DIR}/src/ara/core/init/scanner.cpp
		${PROJECT_SOURCE_DIR}/src/ara/core/init/resolver.h
		${PROJECT_SOURCE_DIR}/src/ara/core/init/resolver.cpp
		${PROJECT_SOURCE_DIR}/src/ara/core/abort.cpp
		${HEADERS_CORE_PUBLIC}
		${HEADERS_CORE_INTERNAL}
	)

set_target_properties(${PROJECT_NAME} PROPERTIES CXX_STANDARD 14)

if (${CMAKE_THREAD_LIBS_INIT} MATCHES "pthread")
    # std::call_once needs pthread to be linked, but there is a bug in gcc, where it is discarded.
    # this flag will add `-Wl,--no-as-needed` to the linker to keep pthread around
    # Without this we will see this print in the SCT:
    # "terminate called after throwing an instance of 'std::system_error'"
    set_target_properties(${PROJECT_NAME} PROPERTIES LINK_WHAT_YOU_USE True)
endif()

target_include_directories(${PROJECT_NAME}
    PRIVATE
        ${PROJECT_SOURCE_DIR}/include/
        ${PROJECT_SOURCE_DIR}/src/ara/core
    )

target_link_libraries(${PROJECT_NAME}
    PUBLIC
        ${CMAKE_DL_LIBS}
        Threads::Threads
    )

install(TARGETS ${PROJECT_NAME}
        EXPORT ${PROJECT_NAME}Targets
        LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
        INCLUDES DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
        COMPONENT library
    )

# Add dependency to install_library, so it is built correctly
add_dependencies(build_library ${PROJECT_NAME})

install(EXPORT ${PROJECT_NAME}Targets
        FILE ${PROJECT_NAME}Targets.cmake
        NAMESPACE ara-core::
        DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/${PROJECT_NAME}
        COMPONENT library
    )
