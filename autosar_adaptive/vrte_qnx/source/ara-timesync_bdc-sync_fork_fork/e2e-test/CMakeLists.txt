# ==============================================================================================
#  C O P Y R I G H T
# ----------------------------------------------------------------------------------------------
#  (c) [2021-2024] ETAS GmbH and Robert Bosch GmbH. All rights reserved.
#
#  The reproduction, distribution and utilization of this file as well as the communication of
#  its contents to others without express authorization is prohibited. Offenders will be held
#  liable for the payment of damages. All rights reserved in the event of the grant of a patent,
#  utility model or design.
# ==============================================================================================

# Package dependencies
set(E2E_APP_SRCS
    src/e2e_main.cpp
    src/ArgParser.cpp
    src/TsyncConsumerTestRunner.cpp
    src/TsyncProviderTestRunner.cpp
)

set(E2E_APP__LIBS
    ${core-types_LIBRARIES}
    Threads::Threads
    ${LIB_NAME}
    ${flatcfg-lib_LIBRARIES}
)

add_executable(${E2E_TEST_APP_NAME} ${E2E_APP_SRCS})

# This triggers the generation of tsync_flatcfg_generated.h files for the build
add_subdirectory(models)

add_dependencies(${E2E_TEST_APP_NAME} tsync-cfg-model_AUTOSAR_config_1)
add_dependencies(${E2E_TEST_APP_NAME} tsync-cfg-model_AUTOSAR_config_2)
add_dependencies(${E2E_TEST_APP_NAME} tsync-cfg-model_AUTOSAR_config_3)
add_dependencies(${E2E_TEST_APP_NAME} tsync-cfg-model_AUTOSAR_config_4)

target_include_directories(${E2E_TEST_APP_NAME}
        PRIVATE
        ${flatcfg-lib_INCLUDE_DIRS}
        ${CMAKE_CURRENT_SOURCE_DIR}/include
        ${CMAKE_SOURCE_DIR}/include
        PUBLIC
        ${core-types_INCLUDE_DIRS}

    )

target_compile_features(${E2E_TEST_APP_NAME} PRIVATE cxx_std_17)

target_link_libraries(${E2E_TEST_APP_NAME} PRIVATE ${E2E_APP__LIBS})

install(TARGETS ${E2E_TEST_APP_NAME}
        RUNTIME DESTINATION ${PROJECT_NAME}/share/tests/e2e
        PERMISSIONS
            OWNER_EXECUTE OWNER_WRITE OWNER_READ
            GROUP_EXECUTE GROUP_READ
            WORLD_EXECUTE WORLD_READ
        COMPONENT test
    )
