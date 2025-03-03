#=========================================================================================================
# C O P Y R I G H T
#---------------------------------------------------------------------------------------------------------
# (c) [2020-2024] Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
#
# The reproduction, distribution and utilization of this file as well as the communication of its contents
# to others without express authorization is prohibited. Offenders will be held liable for the payment of
# damages. All rights reserved in the event of the grant of a patent, utility model or design.
#=========================================================================================================

find_program(CCACHE_FOUND ccache)

if (_ARA_CORE_USE_CCACHE)
	message(STATUS "Trying to enable ccache, because _ARA_CORE_USE_CCACHE option is 'ON'")
	if (CCACHE_FOUND)
		# Try to compile a test program with ccache, in order to verify if it really works. (needed on exotic setups)
		# Create a temporary file with a simple program.
		set(TEMP_CPP_FILE "${CMAKE_BINARY_DIR}/${CMAKE_FILES_DIRECTORY}/CMakeTmp/test-program.cpp")
		file(WRITE "${TEMP_CPP_FILE}" "int main() { return 0; }")
		# And run the found ccache on it.
		execute_process(COMMAND "${CCACHE_FOUND}" "${CMAKE_CXX_COMPILER}" "${TEMP_CPP_FILE}"  RESULT_VARIABLE RET)
		if (${RET} EQUAL 0)
			# Success
			message(STATUS "Found usable ccache: ${CCACHE_FOUND}")
			set_property(GLOBAL PROPERTY RULE_LAUNCH_COMPILE "${CCACHE_FOUND}")
			set_property(GLOBAL PROPERTY RULE_LAUNCH_LINK    "${CCACHE_FOUND}")

		else()
			message(STATUS "Found ccache ${CCACHE_FOUND}, but is UNUSABLE! Return code: ${RET}")
		endif()
	else()
		message(STATUS "ccache NOT found! Please install it for faster rebuilds. sudo apt install ccache")
	endif()
else()
	message(STATUS "Didn't use ccache, because _ARA_CORE_USE_CCACHE option is not 'ON' (TCL requirement)")
endif()
