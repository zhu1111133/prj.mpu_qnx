set(MSG_LOOP_LIBRARY msg_loop)

set(SOURCE_CODE_PATH_PREFIX ${STM_CORE_DIR}/msg_loop)

add_library(${MSG_LOOP_LIBRARY}
    ${SOURCE_CODE_PATH_PREFIX}/src/EventBase.cpp
    ${SOURCE_CODE_PATH_PREFIX}/src/Event.cpp
    ${SOURCE_CODE_PATH_PREFIX}/src/eventmanager.cpp
    ${SOURCE_CODE_PATH_PREFIX}/src/RetriedRequester.cpp)

target_include_directories(${MSG_LOOP_LIBRARY} PUBLIC 
    ${SOURCE_CODE_PATH_PREFIX}/include)

# ERROR: fdbus path is conflicted with gmock, do NOT use fdbus.cmake in UT context
#        this directory has gtest gmock libraries which impact the ones compiled 
#        by Coco Framework.
add_library(dummy_fdbus_lib INTERFACE)
target_include_directories(dummy_fdbus_lib INTERFACE
    ${GTEST_CONTEXT_DIR}/gtest/googlemock/include
    ${GTEST_CONTEXT_DIR}/gtest/googletest/include
    ${GTEST_CONTEXT_DIR}/ext/include
    ${VRTE_FDBUS_INCLUDE_DIRS})

target_link_libraries(dummy_fdbus_lib INTERFACE fdbus)
target_link_directories(dummy_fdbus_lib INTERFACE ${VRTE_FDBUS_LINK_DIRS})
add_library(STM::FDBUS ALIAS dummy_fdbus_lib)

target_link_libraries(${MSG_LOOP_LIBRARY} PUBLIC STM::LOG STM::FDBUS)

add_library(STM::MSG_LOOP ALIAS ${MSG_LOOP_LIBRARY})

############ ut library ###############
set(MSG_LOOP_UT_LIBRARY msg_loop_ut)
add_library(${MSG_LOOP_UT_LIBRARY}
    RetriedRequesterTest.cpp
    EventBaseTest.cpp)

target_link_libraries(${MSG_LOOP_UT_LIBRARY} PUBLIC STM::MSG_LOOP)

add_library(STM::MSG_LOOP_UT ALIAS ${MSG_LOOP_UT_LIBRARY})
