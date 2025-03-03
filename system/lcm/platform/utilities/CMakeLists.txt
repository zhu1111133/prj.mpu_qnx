set(UTILITIES_LIB utilities_lib)

add_library(${UTILITIES_LIB} STATIC
    src/fgutils.cpp
    src/stringutils.cpp
    src/version.cpp)

target_include_directories(${UTILITIES_LIB} PUBLIC
    include)

target_link_libraries(${UTILITIES_LIB} PUBLIC
    STM::LOG)

################################################################################
## Extract Git SHA
################################################################################
set(PLATFORM_GIT_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../../../../.repo/projects/system/lcm/platform.git")

IF (EXISTS "${PLATFORM_GIT_DIR}")
    FIND_PACKAGE(Git)

    IF (GIT_FOUND)
        EXECUTE_PROCESS(
            COMMAND ${GIT_EXECUTABLE} --git-dir=${PLATFORM_GIT_DIR} describe --long --all
            OUTPUT_VARIABLE GIT_COMMIT_HASH
            ERROR_QUIET
            OUTPUT_STRIP_TRAILING_WHITESPACE)

        IF (NOT GIT_COMMIT_HASH)
            MESSAGE(WARNING "Failed to retrieve Git commit hash1.")
            SET(GIT_COMMIT_HASH 0)
        ELSE()
            MESSAGE(STATUS "Platform Git version: ${GIT_COMMIT_HASH}")
        ENDIF()
    ELSE()
        SET(GIT_COMMIT_HASH 0)
        MESSAGE(STATUS "Git version not found, GIT_COMMIT_HASH set to 0")
    ENDIF()
ELSE()
    MESSAGE(WARNING "platform.git directory does not exist.")
ENDIF()

target_compile_definitions(${UTILITIES_LIB} PRIVATE _GIT_HASH_="${GIT_COMMIT_HASH}")

add_library(STM::UTILITIES ALIAS ${UTILITIES_LIB})
