# **************************************************************************************************
# COPYRIGHT RESERVED, Robert Bosch GmbH, 2021-2022. All rights reserved.
# The reproduction, distribution and utilization of this document as well as the communication of
# its contents to others without explicit authorization is prohibited. Offenders will be held liable
# for the payment of damages.
# All rights reserved in the event of the grant of a patent, utility model or design.
# **************************************************************************************************

set(UT_NAME InitDeinit_UT)

add_library(${UT_NAME}_count SHARED lib_count.cpp)
set_target_properties(${UT_NAME}_count PROPERTIES CXX_STANDARD 14)

target_include_directories(${UT_NAME}_count
    PRIVATE
        ${PROJECT_SOURCE_DIR}/include/
	)

coretypes_ut(NAME ${UT_NAME}
    SRC
    	${UT_NAME}.cpp
        ${PROJECT_SOURCE_DIR}/src/ara/core/abort.cpp
    )

target_link_libraries(${UT_NAME} PRIVATE
		${CMAKE_DL_LIBS}
        ${UT_NAME}_count
    )

set_target_properties(${UT_NAME} PROPERTIES
        POSITION_INDEPENDENT_CODE True      # This is needed for the dlsym tests on armhf
    )

install(TARGETS ${UT_NAME}_count
			LIBRARY DESTINATION share/test/lib/${PROJECT_NAME}
			COMPONENT UT
		)
############################## UT WORKAROUND PT2 ##############################
add_custom_command(TARGET ${UT_NAME}_count POST_BUILD COMMAND cp -v $<TARGET_FILE:InitDeinit_UT_count> ${UT_LIBPATH})
############################# UT WORKAROUND ENDS ##############################
