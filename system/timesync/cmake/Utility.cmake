# *************************************************************************
# *                                                                       *
# *                      ROBERT BOSCH GMBH                                *
# *                          STUTTGART                                    *
# *                                                                       *
# *          Alle Rechte vorbehalten - All rights reserved                *
# *                                                                       *
# *************************************************************************


function(link_and_include_utility target)
        
    message(STATUS "link_and_include_utility ${TARGET_PLATFORMS_OS}")
    target_link_libraries(${target} PUBLIC Utility_${CMAKE_PROJECT_NAME})
    add_dependencies(${target}  Utility_${CMAKE_PROJECT_NAME})

    set(SUB_DIR_LIST "autosar" "compress" "debug" "filewriter" "log" "timer" "utl") 

    set(TOP_DIR ${PROJ_ROOT}/src/utils/)
    
    foreach (SUB_DIR ${SUB_DIR_LIST})
        target_include_directories(${target} PUBLIC ${TOP_DIR}/${SUB_DIR})
    endforeach ()


endfunction()

function(link_and_include_utility_without_autosar target)

    message(STATUS "link_and_include_utility_without_autosar ${TARGET_PLATFORMS_OS}")
    target_link_libraries(${target} PUBLIC Utility_without_autosar_${CMAKE_PROJECT_NAME})
    add_dependencies(${target}  Utility_without_autosar_${CMAKE_PROJECT_NAME})

    set(SUB_DIR_LIST  "compress" "debug" "filewriter" "log" "timer" "utl" "type")

    set(TOP_DIR ${PROJ_ROOT}/src/utils/)
    
    foreach (SUB_DIR ${SUB_DIR_LIST})
        target_include_directories(${target} PUBLIC ${TOP_DIR}/${SUB_DIR})
    endforeach ()

endfunction()

function(build_utility)

    
    add_library(Utility_${CMAKE_PROJECT_NAME} STATIC)
    set(SUB_DIR_LIST "autosar" "compress" "debug" "filewriter" "log" "timer" "utl") 

    foreach (SUB_DIR ${SUB_DIR_LIST})
        aux_source_directory(${PROJ_ROOT}/src/utils/${SUB_DIR} LIB_SRC_LIST)
        target_include_directories(Utility_${CMAKE_PROJECT_NAME} PRIVATE ${SUB_DIR})
    endforeach ()

    target_sources(Utility_${CMAKE_PROJECT_NAME} PRIVATE ${LIB_SRC_LIST})
    set_target_properties(Utility_${CMAKE_PROJECT_NAME} PROPERTIES POSITION_INDEPENDENT_CODE ON)

    link_and_include_autosar(Utility_${CMAKE_PROJECT_NAME})

    target_link_libraries(Utility_${CMAKE_PROJECT_NAME} PRIVATE ${PROJ_ROOT}/prebuild/lib/${TARGET_PLATFORMS_OS}/libminiz.a)

    install(TARGETS Utility_${CMAKE_PROJECT_NAME} ARCHIVE DESTINATION ${INSTALL_PATH_LIB})

    include_directories(${PROJ_ROOT}/prebuild/include/)

endfunction()

function(build_utility_without_autosar)
    add_library(Utility_without_autosar_${CMAKE_PROJECT_NAME} STATIC)
    set(SUB_DIR_LIST  "compress" "debug" "filewriter" "log" "timer" "utl" "type")

    foreach (SUB_DIR ${SUB_DIR_LIST})
        aux_source_directory(${PROJ_ROOT}/src/utils/${SUB_DIR} LIB_SRC_LIST)
        target_include_directories(Utility_without_autosar_${CMAKE_PROJECT_NAME} PRIVATE ${SUB_DIR})
    endforeach ()

    target_include_directories(Utility_without_autosar_${CMAKE_PROJECT_NAME} PRIVATE ${PROJ_ROOT}/prebuild/include/)
    target_link_libraries(Utility_without_autosar_${CMAKE_PROJECT_NAME} PRIVATE ${PROJ_ROOT}/prebuild/lib/${TARGET_PLATFORMS_OS}/libminiz.a)

    target_sources(Utility_without_autosar_${CMAKE_PROJECT_NAME} PRIVATE ${LIB_SRC_LIST})
    set_target_properties(Utility_without_autosar_${CMAKE_PROJECT_NAME} PROPERTIES POSITION_INDEPENDENT_CODE ON)

    install(TARGETS Utility_without_autosar_${CMAKE_PROJECT_NAME} ARCHIVE DESTINATION ${INSTALL_PATH_LIB})

    include_directories(${POCO_INC_PATH})

    include_directories(${PROJ_ROOT}/prebuild/include/)
endfunction()

