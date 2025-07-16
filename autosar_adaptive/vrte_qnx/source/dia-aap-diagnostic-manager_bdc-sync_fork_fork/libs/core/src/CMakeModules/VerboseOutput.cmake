# \copyright  (c) 2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
cmake_minimum_required (VERSION 3.11)

macro(setup_output_mode)
   if (VERBOSE_OUTPUT)
      set (CMAKE_VERBOSE_MAKEFILE ON)
      if ("${CMAKE_VERSION}" VERSION_GREATER_EQUAL "3.17.0")
         set (CMAKE_MESSAGE_LOG_LEVEL VERBOSE)
      endif ()
   endif ()
endmacro()

setup_output_mode()
