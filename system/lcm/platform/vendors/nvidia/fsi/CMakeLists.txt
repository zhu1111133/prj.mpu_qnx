set(FSI_LIB fsi_trigger)

add_library(${FSI_LIB} STATIC
    src/FSITrigger.cpp
    src/FSIMsgHandler.cpp
    )

target_include_directories(${FSI_LIB} PUBLIC
    include
    ${COMMON_DIR})

target_link_libraries(${FSI_LIB} PUBLIC
    STM::LOG
    STM::IPC
    STM::OS_INFRASTRUCTURE)

add_library(STM::FSI ALIAS ${FSI_LIB})
