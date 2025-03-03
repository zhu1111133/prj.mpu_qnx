# **************************************************************************************************
# COPYRIGHT RESERVED, Robert Bosch GmbH, 2021-2022. All rights reserved.
# The reproduction, distribution and utilization of this document as well as the communication of
# its contents to others without explicit authorization is prohibited. Offenders will be held liable
# for the payment of damages.
# All rights reserved in the event of the grant of a patent, utility model or design.
# **************************************************************************************************

set(SCT_NAME "InitDeinit_SCT")
set(MAIN_GOOD "${SCT_NAME}_main_good")
set(MAIN_BAD "${SCT_NAME}_main_bad")
set(LIB1 "${SCT_NAME}_lib1")
set(LIB2_GOOD "${SCT_NAME}_lib2_good")
set(LIB2_BAD "${SCT_NAME}_lib2_bad")

macro(Add_lib_SCT LIB_NAME LIB_SRC_NAME)
    add_library("${LIB_NAME}" SHARED "${LIB_SRC_NAME}")
    set_target_properties("${LIB_NAME}" PROPERTIES CXX_STANDARD 14)
    target_link_libraries("${LIB_NAME}" PRIVATE core-types)
    target_include_directories("${LIB_NAME}" PUBLIC ${PROJECT_SOURCE_DIR}/include/)

	install(TARGETS ${LIB_NAME}
			LIBRARY DESTINATION share/test/VRTE_SCT/${SCT_NAME}
			COMPONENT SCT
		)
	add_dependencies(build_SCT ${LIB_NAME})
endmacro()

macro(Add_bin_SCT BIN_NAME BIN_LIB_NAME)
    add_executable("${BIN_NAME}" main.cpp)
    set_target_properties("${BIN_NAME}" PROPERTIES CXX_STANDARD 14)
    target_link_libraries("${BIN_NAME}" PRIVATE core-types "${BIN_LIB_NAME}" ${LIB1} ${CMAKE_DL_LIBS})

	install(TARGETS ${BIN_NAME}
			RUNTIME DESTINATION share/test/VRTE_SCT/${SCT_NAME}
			COMPONENT SCT
		)
	add_dependencies(build_SCT ${BIN_NAME})
endmacro()

Add_lib_SCT(${LIB1} lib1.cpp)
Add_lib_SCT(${LIB2_GOOD} lib2_good.cpp)
Add_lib_SCT(${LIB2_BAD} lib2_bad.cpp)

Add_bin_SCT(${MAIN_GOOD} ${LIB2_GOOD})
Add_bin_SCT(${MAIN_BAD} ${LIB2_BAD})


# CTest targets
add_test(NAME "${SCT_NAME}_GOOD" COMMAND ${MAIN_GOOD})
set_tests_properties("${SCT_NAME}_GOOD" PROPERTIES PASS_REGULAR_EXPRESSION
"^lib1: init invoked[\r\n]+\
lib1: deferred, need feature X[\r\n]+\
lib2: init start[\r\n]+\
lib2: initialized feature X[\r\n]+\
lib1: init invoked[\r\n]+\
lib1: init[\r\n]+\
main.cpp[\r\n]+\
lib1[\r\n]+\
lib2[\r\n]+\
lib1: deinit invoked[\r\n]+\
lib2: deinit invoked[\r\n]+\
$"
)

add_test(NAME "${SCT_NAME}_BAD" COMMAND ${MAIN_BAD})
set_tests_properties("${SCT_NAME}_BAD" PROPERTIES PASS_REGULAR_EXPRESSION
"^lib1: init invoked[\r\n]+\
lib1: deferred, need feature X[\r\n]+\
lib2: init start[\r\n]+\
init error: broken promise.5.[\r\n]+\
$"
)
