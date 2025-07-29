#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================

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


