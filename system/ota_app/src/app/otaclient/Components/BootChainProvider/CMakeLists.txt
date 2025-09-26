# *************************************************************************
# *                                                                       *
# *                      ROBERT BOSCH GMBH                                *
# *                          STUTTGART                                    *
# *                                                                       *
# *          Alle Rechte vorbehalten - All rights reserved                *
# *                                                                       *
# *************************************************************************
string(REGEX REPLACE ".*/\(.*\)" "\\1" CURDIR ${CMAKE_CURRENT_SOURCE_DIR})
set(SOFTWARE_COMPONENT_NAME ${CURDIR})

message(STATUS ">>>>>>>>>>>>>>>>>>>>>>> Component Start ${SOFTWARE_COMPONENT_NAME} <<<<<<<<<<<<<<<<<<<<<<<<<<")
set(ARACOM_IFGEN "${CMAKE_BINARY_DIR}/gen/${SOFTWARE_COMPONENT_NAME}")


add_library(${SOFTWARE_COMPONENT_NAME} STATIC)
set_target_properties(${SOFTWARE_COMPONENT_NAME} PROPERTIES POSITION_INDEPENDENT_CODE on)

file(GLOB COMPONENT_SRC_LIST ./src/*.cpp ./src/*.c ./inc/*.hpp ./inc/*.h /inc/dup/*.h)

file(GLOB HBRE_OTAUPDATE_SRC_LIST
    ${PROJ_ROOT}/../../chipcode/j6b_sdk/hbre/otaupdate/src/*.c
    ${PROJ_ROOT}/../../chipcode/j6b_sdk/hbre/otaupdate/src/ota_apis/*.c
    ${PROJ_ROOT}/../../chipcode/j6b_sdk/hbre/otaupdate/src/common/*.c
)

file(GLOB EXTERNAL_SRC_LIST
    ${PROJ_ROOT}/../../chipcode/j6b_sdk/external/liblog/*.c
    ${PROJ_ROOT}/../../chipcode/j6b_sdk/external/minizip/*.c
)

target_sources(${SOFTWARE_COMPONENT_NAME}
    PRIVATE
        ${COMPONENT_SRC_LIST}
        ${HBRE_OTAUPDATE_SRC_LIST}
        ${EXTERNAL_SRC_LIST}
        )

target_include_directories(BootChainProvider
    PRIVATE
        ${PROJ_ROOT}/../../chipcode/j6b_sdk/hbre/otaupdate/include
        ${PROJ_ROOT}/../../chipcode/j6b_sdk/hbre/otaupdate/src/inc
        ${PROJ_ROOT}/../../chipcode/j6b_sdk/external/minizip
        ${PROJ_ROOT}/../../chipcode/j6b_sdk/external/liblog/include
)

target_link_libraries(${SOFTWARE_COMPONENT_NAME}
    PRIVATE
        slog2
        qh
)

add_compile_definitions(MINIZIP_FOPEN_NO_64)

########   FINDING NEEDED PACKAGES BELOW  #######

link_and_include_autosar(${SOFTWARE_COMPONENT_NAME})
link_and_include_poco(${SOFTWARE_COMPONENT_NAME})
link_and_include_utility(${SOFTWARE_COMPONENT_NAME})

########   FINDING NEEDED PACKAGES ABOVE  #######

message(STATUS ">>>>>>>>>>>>>>>>>>>>>>> Component End ${SOFTWARE_COMPONENT_NAME} <<<<<<<<<<<<<<<<<<<<<<<<<<")
