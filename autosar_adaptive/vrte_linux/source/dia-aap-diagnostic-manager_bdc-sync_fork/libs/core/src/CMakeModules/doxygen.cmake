# \copyright  (c) 2021 Robert Bosch GmbH. All rights reserved.
#
############################################################################################################################
## Doxygen
##
## TODO: currently no install destination is set
############################################################################################################################

# Add a target to generate API documentation with Doxygen (make docDoxygen_PROJECT_NAME)
find_package (Doxygen)
find_package (Sphinx)

set (USERDOCU_SOURCE_FOLDER "docs/user_docu")
set (UMLDOCU_SOURCE_FOLDER  "docs/model")

if (NOT DEFINED CORE_SDK_CMAKE_HELPERS_PATH)
  set(CORE_SDK_CMAKE_HELPERS_PATH ${PROJECT_SOURCE_DIR}/../CMakeModules)
endif()
option (BUILD_DOCUMENTATION_DOXYGEN "Create and install the HTML based API documentation (requires Doxygen)" ${DOXYGEN_FOUND})
option (BUILD_DOCUMENTATION_SPHINX  "Create and install the HTML based API documentation (requires Sphinx)"  ${SPHINX_FOUND})

if (DOXYGEN_FOUND)
   message (STATUS "Doxygen found")
else ()
   message (WARNING "Doxygen NOT found")
endif ()

if (SPHINX_FOUND)
   message (STATUS "Sphinx found")
else ()
   message (WARNING "Sphinx NOT found")
endif ()


## If build DOXYGEN documentation is enabled
if (BUILD_DOCUMENTATION_DOXYGEN)
   message (STATUS "Configuration of Doxygen")
   message (STATUS "  - make docDoxygen_" ${PROJECT_NAME} " -- will generate Doxygen files in doc folder")
    
   if (NOT DOXYGEN_FOUND)
      message (FATAL_ERROR 
         "Doxygen is needed to build the documentation."
         "Please install it via apt-get (Ubuntu/OSD)\n"
         "   - sudo apt-get install doxygen"
      )
   endif ()

   set (doxyfile_in ${CORE_SDK_CMAKE_HELPERS_PATH}/Doxyfile.in)
   set (doxyfile    ${CMAKE_CURRENT_BINARY_DIR}/Doxyfile)

   configure_file (${doxyfile_in} ${doxyfile} @ONLY)

   add_custom_target (docDoxygen_${PROJECT_NAME}
      COMMAND ${CMAKE_COMMAND} -E make_directory ${DOCUMENTATION_DIR_INSTALL}
      COMMAND ${DOXYGEN_EXECUTABLE} ${doxyfile}
      WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}
      COMMENT "Generating API documentation with Doxygen"
      VERBATIM
   )
endif ()

# For User Documentation we need Sphinx
# Check if available on your machine
if (BUILD_DOCUMENTATION_SPHINX)
   # If we have Sphinx generate Target for Sphinx Documentation
   if (NOT SPHINX_FOUND)
      message (FATAL_ERROR 
         "Sphinx is needed to build the documentation."
         "Please install it via pip: \n"
         "   - pip install sphinx"
         "   - pip install sphinxcontrib-plantuml"
         "   - pip install sphinx-rtd-theme"
      )
   endif ()

   # Set variables used in *.in files and here
   set (SPHINX_SOURCE ${PROJECT_SOURCE_DIR}/${USERDOCU_SOURCE_FOLDER}/)
   set (SPHINX_BUILD  ${DOCUMENTATION_DIR_INSTALL}/${PROJECT_NAME})

   set (USERDOCU_ROOT_INPUT  ${PROJECT_SOURCE_DIR}/${USERDOCU_SOURCE_FOLDER}/)
   set (USERDOCU_ROOT_OUTPUT ${CMAKE_CURRENT_BINARY_DIR}/${USERDOCU_SOURCE_FOLDER})

   # Path to CMakeModules - Config documentation
   set (CMAKEMODULESDOCU_GENERIC_INPUT  ${UCORE_SDK_ROOT_DIR}/dia_ukernel/docs/generic)

   set (USERDOCU_MAINNAME "Diagnostics")

   if (EXISTS "${CMAKEMODULESDOCU_GENERIC_INPUT}")
      file (GLOB_RECURSE USER_DOCU_FILES LIST_DIRECTORIES false ${CMAKEMODULESDOCU_GENERIC_INPUT}/*)
      
      # iterate over all files from CMakeModules docu and copy with change control
      foreach (CurrentFile IN LISTS USER_DOCU_FILES)
         # get relative path of file
         file (RELATIVE_PATH CurrentFileName ${CMAKEMODULESDOCU_GENERIC_INPUT}/ ${CurrentFile})

         configure_file (${CMAKEMODULESDOCU_GENERIC_INPUT}/${CurrentFileName}
                         ${USERDOCU_ROOT_OUTPUT}/generic/${CurrentFileName}
                         COPYONLY)
      endforeach ()

   endif ()

   if(COMMAND modify_user_doc)
     modify_user_doc(
       FILES_CREATED fileCreated
       )
   endif()

   # check if project has a user docu folder
   if (EXISTS "${USERDOCU_ROOT_INPUT}" OR fileCreated)

      configure_file (${CORE_SDK_CMAKE_HELPERS_PATH}/conf_ReST/conf.py.in
                      ${USERDOCU_ROOT_OUTPUT}/conf.py)

      # collect all files in docu folder
      file (GLOB_RECURSE USER_DOCU_FILES LIST_DIRECTORIES false ${USERDOCU_ROOT_INPUT}/*)

      # iterate over all files from user docu and copy with change control
      foreach (CurrentFile IN LISTS USER_DOCU_FILES)
         # get relative path of file
         file (RELATIVE_PATH CurrentFileName ${USERDOCU_ROOT_INPUT}/ ${CurrentFile})

         configure_file (${USERDOCU_ROOT_INPUT}/${CurrentFileName}
                         ${USERDOCU_ROOT_OUTPUT}/${CurrentFileName}
                         COPYONLY)
      endforeach ()

      if (EXISTS "${PROJECT_SOURCE_DIR}/${UMLDOCU_SOURCE_FOLDER}")
         file (GLOB_RECURSE USER_DOCU_UML_FILES LIST_DIRECTORIES false ${PROJECT_SOURCE_DIR}/${UMLDOCU_SOURCE_FOLDER}/*)

         # iterate over all files from uml directory and copy with change control
         foreach (CurrentFile IN LISTS USER_DOCU_UML_FILES)
            # get relative path of file
            file (RELATIVE_PATH CurrentFileName ${PROJECT_SOURCE_DIR}/${UMLDOCU_SOURCE_FOLDER}/ ${CurrentFile})

            # for ReSt
            configure_file (${PROJECT_SOURCE_DIR}/${UMLDOCU_SOURCE_FOLDER}/${CurrentFileName}
                            ${CMAKE_CURRENT_BINARY_DIR}/${UMLDOCU_SOURCE_FOLDER}/${CurrentFileName}
                            COPYONLY)
            # for Doxygen
            configure_file (${PROJECT_SOURCE_DIR}/${UMLDOCU_SOURCE_FOLDER}/${CurrentFileName}
                            ${USERDOCU_ROOT_OUTPUT}/${UMLDOCU_SOURCE_FOLDER}/${CurrentFileName}
                            COPYONLY)
         endforeach ()
      endif ()

      file (COPY ${CORE_SDK_CMAKE_HELPERS_PATH}/conf_ReST/_static DESTINATION ${USERDOCU_ROOT_OUTPUT}/)
      file (COPY ${CORE_SDK_CMAKE_HELPERS_PATH}/conf_ReST/_extensions DESTINATION ${USERDOCU_ROOT_OUTPUT}/)
      file (COPY ${CORE_SDK_CMAKE_HELPERS_PATH}/conf_ReST/sphinxNeedsConf.py DESTINATION ${USERDOCU_ROOT_OUTPUT}/)
      file (COPY ${CORE_SDK_CMAKE_HELPERS_PATH}/conf_ReST/cmservice.py DESTINATION ${USERDOCU_ROOT_OUTPUT}/)

   else ()
      message (WARNING "User Documentation folder is missing.")
   endif ()

   add_custom_target (docUserDocu_${PROJECT_NAME}_html
                  COMMAND ${CMAKE_COMMAND} -E make_directory ${SPHINX_BUILD}
                  COMMAND
                  ${SPHINX_EXECUTABLE} -b html 
                  ${USERDOCU_ROOT_OUTPUT} ${SPHINX_BUILD}
                  WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}
                  COMMENT "Generating documentation with Sphinx"
               )

   find_package (LATEX COMPONENTS XELATEX)
   if (LATEX_FOUND)
      message (STATUS "xelatex found")

      # this should be handle via PRE_BUILD but does not work yet.
      # \TODO: recheck after cmake version update
      file (MAKE_DIRECTORY ${USERDOCU_ROOT_OUTPUT}/Xelatex/)

      add_custom_target (docUserDocu_${PROJECT_NAME}_pdf 
         COMMAND echo "BUILD is called"
         COMMAND ${CMAKE_COMMAND} -E make_directory ${SPHINX_BUILD}
         COMMAND ${CMAKE_COMMAND} -E make_directory ${USERDOCU_ROOT_OUTPUT}/Xelatex/
         COMMAND ${SPHINX_EXECUTABLE} -b latex ${USERDOCU_ROOT_OUTPUT} ${USERDOCU_ROOT_OUTPUT}/Xelatex/
         COMMAND ${XELATEX_COMPILER} ${USERDOCU_ROOT_OUTPUT}/Xelatex/UserDocumentation_${PROJECT_NAME}.tex
         COMMAND ${XELATEX_COMPILER} ${USERDOCU_ROOT_OUTPUT}/Xelatex/UserDocumentation_${PROJECT_NAME}.tex
         WORKING_DIRECTORY ${USERDOCU_ROOT_OUTPUT}/Xelatex/
         COMMENT "Generating documentation with Sphinx"
      )

      # Setup before we build PDF UserDocumentation
      add_custom_command (TARGET docUserDocu_${PROJECT_NAME}_pdf PRE_BUILD
         COMMAND echo "PRE_BUILD is called"
         COMMAND ${CMAKE_COMMAND} -E make_directory ${USERDOCU_ROOT_OUTPUT}/Xelatex/
      )

      # After creation of PDF file copy it to correct place
      add_custom_command (TARGET docUserDocu_${PROJECT_NAME}_pdf POST_BUILD
         COMMAND echo "POST_BUILD is called"
         COMMAND ${CMAKE_COMMAND} -E copy ${USERDOCU_ROOT_OUTPUT}/Xelatex/UserDocumentation_${PROJECT_NAME}.pdf ${SPHINX_BUILD}
      )
   else ()
      message (STATUS "xelatex not found")
   endif ()
endif ()




















##
## WILL BE ENABLED LATER
##
## ReST + Doxygen

#if (BUILD_DOCUMENTATION_SPHINX)
#   # If we have Sphinx generate Target for Sphinx Documentation
#
#   # Set variables used in *.in files and here
#   set(SPHINX_SOURCE ${PROJECT_SOURCE_DIR}/${USERDOCU_SOURCE_FOLDER}/)
#   set(SPHINX_BUILD  ${DOCUMENTATION_DIR_INSTALL}/${PROJECT_NAME})
#
#   set (DOXYREST_ROOT ${UCORE_SDK_ROOT_DIR}/../tools/doxyrest)
#   set (DOXYREST_COMMAND ${DOXYREST_ROOT}/bin/doxyrest)
#
#   set (USERDOCU_ROOT_INPUT  ${PROJECT_SOURCE_DIR}/${USERDOCU_SOURCE_FOLDER}/)
#   set (USERDOCU_ROOT_OUTPUT ${CMAKE_CURRENT_BINARY_DIR}/${USERDOCU_SOURCE_FOLDER})
#
#   set (USERDOCU_MAINNAME "Diagnostics")
#
#   # check if project has a user docu folder
#   if (EXISTS "${USERDOCU_ROOT_INPUT}")
#
#      configure_file (${UCORE_SDK_ROOT_DIR}/CMakeModules/conf_ReST/conf_WithDoxygen.py.in
#                      ${USERDOCU_ROOT_OUTPUT}/conf.py)
#      configure_file (${UCORE_SDK_ROOT_DIR}/CMakeModules/conf_ReST/doxyrest-config.lua.in
#                      ${USERDOCU_ROOT_OUTPUT}/doxyrest-config.lua)
#
#      # collect all files in docu folder
#      file (GLOB_RECURSE USER_DOCU_FILES LIST_DIRECTORIES false ${USERDOCU_ROOT_INPUT}/*)
#
#      # iterate over all files from user docu and copy with change control
#      foreach (CurrentFile IN LISTS USER_DOCU_FILES)
#         # get relative path of file
#         file (RELATIVE_PATH CurrentFileName ${USERDOCU_ROOT_INPUT}/ ${CurrentFile})
#
#         configure_file (${USERDOCU_ROOT_INPUT}/${CurrentFileName}
#                         ${USERDOCU_ROOT_OUTPUT}/${CurrentFileName}
#                         COPYONLY)
#      endforeach ()
#
#      if (EXISTS "${PROJECT_SOURCE_DIR}/uml")
#         file (GLOB_RECURSE USER_DOCU_UML_FILES LIST_DIRECTORIES false ${PROJECT_SOURCE_DIR}/uml/*)
#
#         # iterate over all files from uml directory and copy with change control
#         foreach (CurrentFile IN LISTS USER_DOCU_UML_FILES)
#            # get relative path of file
#            file (RELATIVE_PATH CurrentFileName ${PROJECT_SOURCE_DIR}/uml/ ${CurrentFile})
#
#            configure_file (${PROJECT_SOURCE_DIR}/uml/${CurrentFileName}
#                            ${CMAKE_CURRENT_BINARY_DIR}/uml/${CurrentFileName}
#                            COPYONLY)
#            configure_file (${PROJECT_SOURCE_DIR}/uml/${CurrentFileName}
#                            ${CMAKE_CURRENT_BINARY_DIR}/user_docu/uml/${CurrentFileName}
#                            COPYONLY)
#         endforeach ()
#      endif ()
#   else ()
#      message( WARNING "User Documentation folder is missing." )
#   endif()
#
#   #   breathe-apidoc -o doc/TEST doc/dia_coreplugin_srvhdl_internal_Doxygen/xml/      
#
#      set(
#         DOXYREST_CMD_LINE
#         ${SPHINX_BUILD}_Doxygen/xml/index.xml
#         -c ${USERDOCU_ROOT_OUTPUT}/doxyrest-config.lua
#         -o ${USERDOCU_ROOT_OUTPUT}/api/index.rst
#         -F ${DOXYREST_ROOT}/share/doxyrest/frame/cfamily
#         -F ${DOXYREST_ROOT}/share/doxyrest/frame/generic
#         -f ${DOXYREST_ROOT}/share/doxyrest/frame/lua/index.rst.in
#      )
#
#      add_custom_target(docSphinx_${PROJECT_NAME}
#                  COMMAND ${CMAKE_COMMAND} -E make_directory ${SPHINX_BUILD}
#                  #COMMAND ${DOXYREST_COMMAND} ${DOXYREST_CMD_LINE}
#                  #COMMAND breathe-apidoc -o ${USERDOCU_ROOT_OUTPUT}/api ${SPHINX_BUILD}_Doxygen/xml/
#                  COMMAND
#                  ${SPHINX_EXECUTABLE} -b html 
#                  # Tell Breathe where to find the Doxygen output
#                  ${USERDOCU_ROOT_OUTPUT} ${SPHINX_BUILD}
#                  WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}
#                  COMMENT "Generating documentation with Sphinx")
#
##     install(DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}/html DESTINATION ${DOCUMENTATION_DIR_INSTALL})
#endif ( )

