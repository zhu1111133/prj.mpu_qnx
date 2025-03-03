
#=====================================================================================
# C O P Y R I G H T
#-------------------------------------------------------------------------------------
# © 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
#=====================================================================================
# Set the variable where to find the DSLs for subdirectory builds
set(STUDIO_AF_DSLS
      "${CMAKE_CURRENT_SOURCE_DIR}/"
   CACHE INTERNAL "EcucfgDsl files for ${STUDIO_AF_DSLS}"
)

message( STATUS "STUDIO_AF_DSLS: " ${STUDIO_AF_DSLS} )

# Where to install DSL files in the conan package
set(DSL_INSTALL_DIR "studioartifacts")

# Install the DSL files to studioartifacts
if(TARGET exm_execution_client)
   install(
      DIRECTORY ${STUDIO_AF_DSLS} 
      DESTINATION "${DSL_INSTALL_DIR}" 
      COMPONENT exm_execution_client
      FILES_MATCHING
         PATTERN "*.ecucfgdsl"
      )
endif()


