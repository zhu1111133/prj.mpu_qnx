#=========================================================================================================
# C O P Y R I G H T
#---------------------------------------------------------------------------------------------------------
# (c) [2021-2024] Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
#
# The reproduction, distribution and utilization of this file as well as the communication of its contents
# to others without express authorization is prohibited. Offenders will be held liable for the payment of
# damages. All rights reserved in the event of the grant of a patent, utility model or design.
#=========================================================================================================

set(BT_NAME InitDeinit_BT)
set(SO_SUCCESS_NAME "${BT_NAME}_success_lib")
set(SO_INIT_FAILURE_NAME "${BT_NAME}_init_failure_lib")
set(SO_DEINIT_FAILURE_NAME "${BT_NAME}_deinit_failure_lib")
set(SO_INIT_DEPENDENCY_NAME "${BT_NAME}_init_dependency_lib")
set(SO_INIT_DUP_NAME_1 "${BT_NAME}_init_dup_lib1")
set(SO_INIT_DUP_NAME_2 "${BT_NAME}_init_dup_lib2")
set(SO_INIT_ORDER_NAME_1 "${BT_NAME}_order_lib1")
set(SO_INIT_ORDER_NAME_2 "${BT_NAME}_order_lib2")

macro(add_lib_BT LIB_NAME LIB_SRC_NAME)
    add_library(${LIB_NAME} SHARED ${LIB_SRC_NAME})
    target_link_libraries(${LIB_NAME} PRIVATE ara::core)

	install(TARGETS ${LIB_NAME}
			LIBRARY DESTINATION share/test/lib/${package_name}
			COMPONENT BT
		)
	add_dependencies(build_BT ${LIB_NAME})
endmacro()

macro(add_exe_BT EXE_NAME EXE_SRC_NAME EXE_DEP_LIB_NAME)
    add_executable(${EXE_NAME} ${EXE_SRC_NAME})
    target_link_libraries(${EXE_NAME} PRIVATE ara::core ${EXE_DEP_LIB_NAME} ${GTEST_BOTH_LIBRARIES})

	install(TARGETS ${EXE_NAME}
			RUNTIME DESTINATION share/test/VRTE_BT/${package_name}
			COMPONENT BT
		)
	add_dependencies(build_BT ${EXE_NAME})
    add_test(${BT_NAME} ${EXE_NAME} "--gtest_output=xml:${BT_RESULT_DIR}/${BT_NAME}.xml")
endmacro()

macro(add_exe_BT_multiple_shared_obj EXE_NAME EXE_SRC_NAME EXE_DEP_LIB_NAME_1 EXE_DEP_LIB_NAME_2)
    add_executable(${EXE_NAME} ${EXE_SRC_NAME})
    set_target_properties(${EXE_NAME} PROPERTIES CXX_STANDARD 17)
    target_link_libraries(${EXE_NAME} PRIVATE ara::core ${EXE_DEP_LIB_NAME_1} ${EXE_DEP_LIB_NAME_2} ${GTEST_BOTH_LIBRARIES})
	Add_Sanitizer_Options(${EXE_NAME})
	install(TARGETS ${EXE_NAME}
			RUNTIME DESTINATION share/test/VRTE_BT/${package_name}
			COMPONENT BT
		)
	add_dependencies(build_BT ${EXE_NAME})
    add_test(${BT_NAME} ${EXE_NAME} "--gtest_output=xml:${BT_RESULT_DIR}/${BT_NAME}.xml")
endmacro()

add_lib_BT(${SO_SUCCESS_NAME} lib_init_success.cpp)
add_lib_BT(${SO_INIT_FAILURE_NAME} lib_init_failure.cpp)
add_lib_BT(${SO_DEINIT_FAILURE_NAME} lib_deinit_failure.cpp)
add_lib_BT(${SO_INIT_DEPENDENCY_NAME} lib_init_dependency.cpp)
add_lib_BT(${SO_INIT_DUP_NAME_1} lib_init_dup1.cpp)
add_lib_BT(${SO_INIT_DUP_NAME_2} lib_init_dup2.cpp)
add_lib_BT(${SO_INIT_ORDER_NAME_1} lib_init_order1.cpp)
add_lib_BT(${SO_INIT_ORDER_NAME_2} lib_init_order2.cpp)

add_exe_BT("${BT_NAME}_success" "${BT_NAME}_success.cpp" ${SO_SUCCESS_NAME})
add_exe_BT("${BT_NAME}_failure" "${BT_NAME}_failure.cpp" ${SO_INIT_FAILURE_NAME})
add_exe_BT("${BT_NAME}_deinit_failure" "${BT_NAME}_deinit_failure.cpp" ${SO_DEINIT_FAILURE_NAME})
add_exe_BT("${BT_NAME}_init_dependency" "${BT_NAME}_init_dependency.cpp" ${SO_INIT_DEPENDENCY_NAME})
add_exe_BT("${BT_NAME}_empty" "${BT_NAME}_empty.cpp" "")

add_exe_BT_multiple_shared_obj("${BT_NAME}_init_dup" "${BT_NAME}_init_dup.cpp" ${SO_INIT_DUP_NAME_1} ${SO_INIT_DUP_NAME_2})
add_exe_BT_multiple_shared_obj("${BT_NAME}_init_order" "${BT_NAME}_init_order.cpp" ${SO_INIT_ORDER_NAME_1} ${SO_INIT_ORDER_NAME_2})
