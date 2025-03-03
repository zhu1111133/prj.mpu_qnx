cmake_minimum_required(VERSION 3.15)

# adding executable of the component test SW
set(EXEC_NAME SecOC_SCT)

# creatng executeable for the Software component test
add_executable(
    ${EXEC_NAME}
    ${CMAKE_CURRENT_SOURCE_DIR}/SecOC_SCT.cpp
)

target_compile_options(${EXEC_NAME} PRIVATE "-Werror")

target_include_directories(${EXEC_NAME} 
    PRIVATE 
    ${PROJECT_SOURCE_DIR}/tests/VRTE_UT/CommonMocks/
    ${PROJECT_SOURCE_DIR}/tests/VRTE_QT/Utils/
    ${CMAKE_SOURCE_DIR}/include/
    ${CMAKE_SOURCE_DIR}/source/bosch/vrte
)

target_link_libraries(${EXEC_NAME} 
    PRIVATE    
    c
    ${CORE_TYPES_LIBRARIES}
    ${FVM_LIBRARIES} 
    secoc-lib 
    GTest::gtest_main 
    GTest::gmock_main 
)

install(TARGETS ${EXEC_NAME} DESTINATION share/test/bin/)

