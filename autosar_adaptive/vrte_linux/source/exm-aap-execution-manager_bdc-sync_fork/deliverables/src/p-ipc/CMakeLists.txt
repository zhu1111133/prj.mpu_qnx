# Don't allow doubtful implicit conversions in our own sources
add_compile_options("-Wconversion")

string(TOLOWER ${TARGET} PIPC_SYSTEM_NAME)

# The PIPC library with all components
add_library(pipc INTERFACE)

set_property(TARGET pipc PROPERTY POSITION_INDEPENDENT_CODE ON)

add_library(EXM_PHM::PIPC ALIAS pipc)

if(${PIPC_SYSTEM_NAME} STREQUAL "linux")
    target_link_libraries(pipc INTERFACE acl rt pthread)
endif()

target_include_directories(pipc
    INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
)

install(DIRECTORY include/ DESTINATION include/)