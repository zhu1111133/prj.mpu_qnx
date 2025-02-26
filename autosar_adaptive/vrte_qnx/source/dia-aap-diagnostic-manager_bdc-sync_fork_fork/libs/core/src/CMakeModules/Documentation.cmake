# \copyright  (c) 2019-2022 Robert Bosch GmbH. All rights reserved.
# \copyright  (c) 2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
############################################################################################################################
## Doxygen
##
## TODO: currently no install destination is set
############################################################################################################################

# Add a target to generate API documentation with Doxygen (make docDoxygen_PROJECT_NAME)
find_package (Doxygen)
find_package (Sphinx)

# PlantUML settings
if (EXISTS "${UCORE_SDK_ROOT_DIR}/../tools/PlantUML/plantuml.jar" )
   set (PLANTUML_PATH "${UCORE_SDK_ROOT_DIR}/../tools/PlantUML/plantuml.jar")
elseif (EXISTS "/usr/share/plantuml/plantuml.jar")
   set (PLANTUML_PATH "/usr/share/plantuml/plantuml.jar")
else ()
   message (FATAL_ERROR " Could not find plantuml.\n"
                        " We checked following loacations:\n"
                        " - ${UCORE_SDK_ROOT_DIR}/../tools/PlantUML/plantuml.jar\n"
                        " - /usr/share/plantuml/plantuml.jar\n")
endif ()

message (STATUS "Plantuml found at ${PLANTUML_PATH}.")

if (NOT DEFINED CORE_SDK_CMAKE_HELPERS_PATH)
   set (CORE_SDK_CMAKE_HELPERS_PATH ${UCORE_SDK_ROOT_DIR}/CMakeModules)
endif (NOT DEFINED CORE_SDK_CMAKE_HELPERS_PATH)

# Doxygen setup and target creation step
set (DOCUMENTATION_DIR_INSTALL ${UCORE_SDK_ROOT_DIR}/doc)
set (doxyfile_in ${CORE_SDK_CMAKE_HELPERS_PATH}/Doxyfile.in)

set (doxygen_root_path ${DOCUMENTATION_DIR_INSTALL}/${PROJECT_NAME}_Doxygen )

if (Doxygen_FOUND)
   message (VERBOSE "Doxygen available.")

   set (doxyfile    ${CMAKE_CURRENT_BINARY_DIR}/Doxyfile)

   # all entries tagged with e.g. @PROJECT_NAME@ inside the file "${doxyfile_in}" 
   # will be replaced and at the end we write the new file into ${doxyfile}
   configure_file (${doxyfile_in} ${doxyfile} @ONLY)

   file (MAKE_DIRECTORY ${DOCUMENTATION_DIR_INSTALL}) #Doxygen won't create this for us

   add_custom_target (docDoxygen_${PROJECT_NAME}
      COMMAND ${CMAKE_COMMAND} -E make_directory ${DOCUMENTATION_DIR_INSTALL}
      COMMAND ${DOXYGEN_EXECUTABLE} ${doxyfile}
      WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}
      COMMENT "Generating API documentation with Doxygen"
      VERBATIM
   )
else (Doxygen_FOUND)
   message (WARNING
      "Doxygen is needed to build the documentation."
      "Please install it via apt-get (Ubuntu/OSD)\n"
      "   - sudo apt-get install doxygen"
   )
endif (Doxygen_FOUND)

# Sphinx
if (Sphinx_FOUND)
   configure_file (${CORE_SDK_CMAKE_HELPERS_PATH}/conf_ReST/conf.py.in ${CMAKE_SOURCE_DIR}/conf.py)

   # If we have Sphinx generate Target for Sphinx Documentation
   add_custom_target (docUserDocu_${PROJECT_NAME}_html
      # COMMAND ${CMAKE_COMMAND} -E make_directory ${SPHINX_BUILD}
      COMMAND
      ${SPHINX_EXECUTABLE} -b html 
      ${CMAKE_SOURCE_DIR} ${DOCUMENTATION_DIR_INSTALL}/${PROJECT_NAME}
      WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}
      COMMENT "Generating documentation with Sphinx"
   )

   add_dependencies (docUserDocu_${PROJECT_NAME}_html docDoxygen_${PROJECT_NAME})
else (Sphinx_FOUND)
   message (WARNING
      "Sphinx is needed to build the documentation."
      "Please install it via pip: \n"
      "   - pip install sphinx"
      "   - pip install sphinxcontrib-plantuml"
      "   - pip install sphinx-rtd-theme"
   )
endif (Sphinx_FOUND)