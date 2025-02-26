# **************************************************************************************************
# COPYRIGHT RESERVED, Robert Bosch GmbH, 2021-2022. All rights reserved.
# The reproduction, distribution and utilization of this document as well as the communication of
# its contents to others without explicit authorization is prohibited. Offenders will be held liable
# for the payment of damages.
# All rights reserved in the event of the grant of a patent, utility model or design.
# **************************************************************************************************

set(BT_NAME InitDeinit_BT)
set(SO_SUCCESS_NAME "${BT_NAME}_success_lib")
set(SO_INIT_FAILURE_NAME "${BT_NAME}_init_failure_lib")
set(SO_DEINIT_FAILURE_NAME "${BT_NAME}_deinit_failure_lib")
set(SO_INIT_DEPENDENCY_NAME "${BT_NAME}_init_dependency_lib")

macro(add_lib_BT LIB_NAME LIB_SRC_NAME)
    add_library(${LIB_NAME} SHARED ${LIB_SRC_NAME})
    set_target_properties(${LIB_NAME} PROPERTIES CXX_STANDARD 14)
    target_link_libraries(${LIB_NAME} PRIVATE core-types)
    target_include_directories(${LIB_NAME} PUBLIC ${PROJECT_SOURCE_DIR}/include/)

	install(TARGETS ${LIB_NAME}
			LIBRARY DESTINATION share/test/lib/${PROJECT_NAME}
			COMPONENT BT
		)
	add_dependencies(build_BT ${LIB_NAME})
endmacro()

macro(add_exe_BT EXE_NAME EXE_SRC_NAME EXE_DEP_LIB_NAME)
    add_executable(${EXE_NAME} ${EXE_SRC_NAME})
    set_target_properties(${EXE_NAME} PROPERTIES CXX_STANDARD 14)
    target_link_libraries(${EXE_NAME} PRIVATE core-types ${EXE_DEP_LIB_NAME} ${GTEST_BOTH_LIBRARIES})

	install(TARGETS ${EXE_NAME}
			RUNTIME DESTINATION share/test/VRTE_BT/${PROJECT_NAME}
			COMPONENT BT
		)
	add_dependencies(build_BT ${EXE_NAME})
    add_test(${BT_NAME} ${EXE_NAME} "--gtest_output=xml:${BT_RESULT_DIR}/${BT_NAME}.xml")
endmacro()

add_lib_BT(${SO_SUCCESS_NAME} lib_init_success.cpp)
add_lib_BT(${SO_INIT_FAILURE_NAME} lib_init_failure.cpp)
add_lib_BT(${SO_DEINIT_FAILURE_NAME} lib_deinit_failure.cpp)
add_lib_BT(${SO_INIT_DEPENDENCY_NAME} lib_init_dependency.cpp)
add_exe_BT("${BT_NAME}_success" "${BT_NAME}_success.cpp" ${SO_SUCCESS_NAME})
add_exe_BT("${BT_NAME}_failure" "${BT_NAME}_failure.cpp" ${SO_INIT_FAILURE_NAME})
add_exe_BT("${BT_NAME}_deinit_failure" "${BT_NAME}_deinit_failure.cpp" ${SO_DEINIT_FAILURE_NAME})
add_exe_BT("${BT_NAME}_init_dependency" "${BT_NAME}_init_dependency.cpp" ${SO_INIT_DEPENDENCY_NAME})
