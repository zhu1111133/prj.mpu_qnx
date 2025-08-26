##########################
# DLT logd-converter test
##########################
configure_file(${PROJECT_SOURCE_DIR}/tests/component/dlt-logd-converter/dlt-logd-converter.conf ${CMAKE_CURRENT_BINARY_DIR} COPYONLY)
configure_file(${PROJECT_SOURCE_DIR}/tests/component/dlt-logd-converter/dlt-logdctxt.json ${CMAKE_CURRENT_BINARY_DIR} COPYONLY)
configure_file(${PROJECT_SOURCE_DIR}/tests/component/dlt-logd-converter/abnormal-dlt-logd-converter.conf ${CMAKE_CURRENT_BINARY_DIR} COPYONLY)

set(dlt_logd_converter_SRC ${PROJECT_SOURCE_DIR}/src/android/dlt-logd-converter.cpp)
set(gtest_dlt_logd_converter_SRC ${PROJECT_SOURCE_DIR}/tests/component/dlt-logd-converter/gtest_dlt_logd_converter.cpp)

add_executable(gtest_dlt_logd_converter ${dlt_logd_converter_SRC} ${gtest_dlt_logd_converter_SRC})

# configure gtest variables. 
if("${GTEST_BOTH_LIBRARIES}" STREQUAL "")
set(GTEST_LIBS gtest gtest_main)
set(GTEST_LIBS ${GTEST_LIBS} CACHE STRING "Gtest libraries")
else()
set(GTEST_LIBS ${GTEST_BOTH_LIBRARIES})
endif()

if(${CMAKE_SYSTEM_NAME} STREQUAL "Linux")
set(LIBRARIES "")
else()
set(LIBRARIES socket)
endif()

set(DLT_LIBRARIES dlt ${GTEST_LIBS} ${LIBRARIES})

target_link_libraries(gtest_dlt_logd_converter ${DLT_LIBRARIES})

add_test(NAME gtest_dlt_logd_converter
        COMMAND gtest_dlt_logd_converter)
