#=============================================================================
# C O P Y R I G H T
#-----------------------------------------------------------------------------
# Copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#=============================================================================

find_program(CCACHE_FOUND ccache)

# Keep the USE_CCACHE OFF by default, in order not to interfere with the QNX build process unintentionally (TCL requirement)
option(USE_CCACHE	"Use ccache for accelerated rebuilds?"	OFF)

if (USE_CCACHE)
	message(STATUS "Trying to enable ccache, because USE_CCACHE option is 'ON'")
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
	message(STATUS "Didn't use ccache, because USE_CCACHE option is not 'ON' (TCL requirement)")
endif()
