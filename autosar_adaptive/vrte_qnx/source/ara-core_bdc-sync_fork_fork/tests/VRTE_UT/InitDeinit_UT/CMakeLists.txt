#=========================================================================================================
# C O P Y R I G H T
#---------------------------------------------------------------------------------------------------------
# (c) [2021-2024] Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
#
# The reproduction, distribution and utilization of this file as well as the communication of its contents
# to others without express authorization is prohibited. Offenders will be held liable for the payment of
# damages. All rights reserved in the event of the grant of a patent, utility model or design.
#=========================================================================================================

set(UT_NAME InitDeinit_UT)

add_library(${UT_NAME}_count SHARED lib_count.cpp)

target_include_directories(${UT_NAME}_count
    PRIVATE
        ${PROJECT_SOURCE_DIR}/include/
	)

coretypes_ut(NAME ${UT_NAME}
    SRC
    	${UT_NAME}.cpp
        ${PROJECT_SOURCE_DIR}/src/ara/core/abort.cpp
        ${PROJECT_SOURCE_DIR}/src/ara/core/SysCalls.cpp
        ${PROJECT_SOURCE_DIR}/src/ara/core/init/resolver.cpp
        ${PROJECT_SOURCE_DIR}/src/ara/core/init/scanner.cpp
        ${PROJECT_SOURCE_DIR}/src/ara/core/initialization.cpp
        ${PROJECT_SOURCE_DIR}/src/ara/core/extension/mutex.cpp
    )

if(_ARA_CORE_THREAD_SANITIZER)
  target_compile_definitions(${UT_NAME} PRIVATE nr_funcs=2)
else()
    target_compile_definitions(${UT_NAME} PRIVATE nr_funcs=1)
endif()

target_link_libraries(${UT_NAME} PRIVATE
		${CMAKE_DL_LIBS}
        ${UT_NAME}_count
    )

set_target_properties(${UT_NAME} PROPERTIES
        POSITION_INDEPENDENT_CODE True      # This is needed for the dlsym tests on armhf
    )

install(TARGETS ${UT_NAME}_count
			LIBRARY DESTINATION share/test/lib/${package_name}
			COMPONENT UT
		)

############################## UT WORKAROUND PT2 ##############################
add_custom_command(TARGET ${UT_NAME}_count POST_BUILD COMMAND cp -v $<TARGET_FILE:InitDeinit_UT_count> ${UT_LIBPATH})
############################# UT WORKAROUND ENDS ##############################
