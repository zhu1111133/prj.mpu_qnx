set(UTILITIES_LIB utilities_lib)

set(SOURCE_CODE_PATH_PREFIX ${STM_CORE_DIR}/utilities)

add_library(${UTILITIES_LIB} STATIC
    ${SOURCE_CODE_PATH_PREFIX}/src/fgutils.cpp
    ${SOURCE_CODE_PATH_PREFIX}/src/stringutils.cpp
    ${SOURCE_CODE_PATH_PREFIX}/src/version.cpp
    fgutils_UnitTest.cpp
    stringutils_UnitTest.cpp
    version_UnitTest.cpp
    )

target_include_directories(${UTILITIES_LIB} PUBLIC
    ${SOURCE_CODE_PATH_PREFIX}/include)

target_link_libraries(${UTILITIES_LIB} PUBLIC
    STM::LOG)

add_library(STM::UTILITIES ALIAS ${UTILITIES_LIB})

