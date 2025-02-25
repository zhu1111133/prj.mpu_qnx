
if (ENABLE_3RDPARTY_ZIP)
    project(miniz LANGUAGES C VERSION "0.3.0")
    set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -Wall -Wextra -Werror -pedantic")

    if(CMAKE_SIZEOF_VOID_P EQUAL 4)
        # large file support
        add_definitions(-D_LARGEFILE_SOURCE -D_FILE_OFFSET_BITS=64)
    endif()

    # zip
    set(SRC zip/src/miniz.h zip/src/zip.h zip/src/zip.c)

    add_library(${PROJECT_NAME} ${SRC})
    add_library(${PROJECT_NAME}::${PROJECT_NAME} ALIAS ${PROJECT_NAME})

    set_property(TARGET ${PROJECT_NAME} PROPERTY POSITION_INDEPENDENT_CODE 1)
    set_property(TARGET ${PROJECT_NAME} PROPERTY C_VISIBILITY_PRESET hidden)

    target_include_directories(${PROJECT_NAME} PUBLIC
            $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/src>
            $<INSTALL_INTERFACE:include>
    )
    set(CMAKE_C_STANDARD 90)

    set(INCLUDE_INSTALL_DIR "${PROJ_ROOT}/prebuild/include")
    set(LIB_INSTALL_DIR "${PROJ_ROOT}/prebuild/lib/${TARGET_PLATFORMS_OS}/")

    install(FILES ${PROJECT_SOURCE_DIR}/zip/src/zip.h DESTINATION ${INCLUDE_INSTALL_DIR}/)

    install(TARGETS ${PROJECT_NAME}
            ARCHIVE DESTINATION ${LIB_INSTALL_DIR}
            LIBRARY DESTINATION ${LIB_INSTALL_DIR}
            INCLUDES DESTINATION ${INCLUDE_INSTALL_DIR}
    )
 endif (ENABLE_3RDPARTY_ZIP)