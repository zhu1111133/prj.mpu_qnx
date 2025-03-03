#=====================================================================================
# C O P Y R I G H T
#-------------------------------------------------------------------------------------
# (c) [2021-2024] Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
# =====================================================================================

# add all subdirectories
add_subdirectory(extension)
add_subdirectory(init)
add_subdirectory(pmr)

# source header files (in CMake 3.23+ we can use FILE_SET for this)
# added solely for IDE support, does not affect compilation
target_sources(${target_name} PRIVATE
	SysCalls.h
)

# source files
# this is required for compilation
target_sources(${target_name} PRIVATE
	MemoryOperations.cpp
	SysCalls.cpp
	abort.cpp
	initialization.cpp
)
