cmake_minimum_required(VERSION 3.13)

if(USE_ARACOM OR USE_ARACOM_SERVER)
  message("using ara::com for ipc ")
  # Changes for COM- Start set incl dirs
  set(GEN_FOLDER "${CMAKE_CURRENT_SOURCE_DIR}/_gen/")
  set(ARA_COM_SOURCE_PATH ${CMAKE_CURRENT_SOURCE_DIR})

  set(ARA_COM_INCLUDE_DIRS ${GEN_FOLDER} ${ARA_COM_SOURCE_PATH})

  # for ara::com headers & libs
  find_package(log-framework-if CONFIG REQUIRED)
  IF(log-framework-if_FOUND)
    MESSAGE( STATUS "log-framework-if found!")
  ELSE(log-framework-if_FOUND)
    MESSAGE( FATAL_ERROR "log-framework-if not found!")
  ENDIF(log-framework-if_FOUND)

  message(STATUS "log-framework-if_INCLUDE_DIRS: ${log-framework-if_INCLUDE_DIRS}")
  message(STATUS "log-framework-if_LIBRARY_DIRS: ${log-framework-if_LIBRARY_DIRS}")
  message(STATUS "log-framework-if_LIBRARIES: ${log-framework-if_LIBRARIES}")
  message(STATUS "log-framework-if_DIR: ${log-framework-if_DIR}")

  # for ara::com headers& libs
  find_package(com-communication-manager CONFIG REQUIRED)
  if(com-communication-manager_FOUND)
    message(STATUS "com-communication-manager was found")

  else()
    message(FATAL_ERROR "com-communication-manager was not found!")
  endif()

  message(
    STATUS
      "com-communication-manager_INCLUDE_DIRS: ${com-communication-manager_INCLUDE_DIRS}"
  )
  message(
    STATUS
      "com-communication-manager_LIBRARY_DIRS: ${com-communication-manager_LIBRARY_DIRS}"
  )
  message(
    STATUS
      "com-communication-manager_LIBRARIES: ${com-communication-manager_LIBRARIES}"
  )
  message(
    STATUS
      "com-communication-manager_DIR: ${com-communication-manager_DIR}")
  message(STATUS "CMAKE_MODULE_PATH: ${CMAKE_MODULE_PATH}")
  message(STATUS "CMAKE_PREFIX_PATH: ${CMAKE_PREFIX_PATH}")
  #

  # Set the folder for the generated files

  file(REMOVE_RECURSE ${GEN_FOLDER})
  # Function to prepare the CMAKE variables
  function(SETUP_CMAKE_TEST_VARIABLES)

    # Get the test name
    get_filename_component(tmp "${CMAKE_CURRENT_LIST_FILE}" PATH)
    get_filename_component(current_test_name "${tmp}" NAME)

    set(CURRENT_TEST_NAME
        "${current_test_name}"
        PARENT_SCOPE)

    set(CFG_FOLDER
        "${CMAKE_CURRENT_SOURCE_DIR}/cfg"
        PARENT_SCOPE)

    # Set the name for the install - folder
    set(INSTALL_FOLDER_NAME
        "share/tests/${current_test_type}/${current_test_name}"
        PARENT_SCOPE)

  endfunction()

  # Function for file generation
  function(GENERATE_FILES DUMMY)
    # Output directory
    message("")

    # Generate files for comapi
    generate_files_individually(comapi)

  endfunction()

  # -------------------------------------------------------------------
  # Function to generate files for specific functions
  function(GENERATE_FILES_INDIVIDUALLY OUTPUT_TYPE)

	set(ARGS_FTL_DIR ${COM_COMMUNICATION_MANAGER_TEMPLATES_DIR})
    message(STATUS "Generating ${OUTPUT_TYPE} files for ${CURRENT_TEST_NAME}")
    # Generate files
    execute_process(
      COMMAND
      $ENV{VRTEB_FS_PROCESSOR_CLI_HOME}/vrte_fs -b
      ${CMAKE_SOURCE_DIR}/arxml -fp **.arxml
      ${OUTPUT_TYPE} -o ${GEN_FOLDER} --ftlpath ${ARGS_FTL_DIR}
      RESULT_VARIABLE resVAR)
    # Check result of process:
    if(${resVAR})
      message(
        FATAL_ERROR
          "Generation of ${OUTPUT_TYPE} files for ${CURRENT_TEST_NAME} has failed!"
      )
    endif(${resVAR})
    message("")

  endfunction()
  # -------------------------------------------------------------------

  generate_files(placeholder)

endif()

# -----------------------------------------------------------------------

if(USE_ARACOM)
  set(SOURCES_CLIENT_ARACOM
    ${ARA_COM_SOURCE_PATH}/ConnectionClientAraCom.cpp
    ${GEN_FOLDER}/bosch/vrte/sec/crypto/seccryptoservice_proxy.cpp
    )

  target_sources(
    ${LIB_NAME_CLIENT}
    PRIVATE
    ${SOURCES_CLIENT_ARACOM}
    )

  target_link_libraries(${LIB_NAME_CLIENT}
    PUBLIC
    ${com-communication-manager_LIBRARIES}
    ${log-framework-if_LIBRARIES}
    )

  target_include_directories(${LIB_NAME_CLIENT}
    PRIVATE
    ${ARA_COM_INCLUDE_DIRS}
    ${com-communication-manager_INCLUDE_DIRS}
    )

  if(${CMAKE_SYSTEM_NAME} MATCHES "Linux")
    target_link_libraries(${LIB_NAME_CLIENT}
      PUBLIC
      rt
      pthread # not our direct dependency, but is needed by com::binding lib(which should add it herself)
      )
  endif()

endif()

if(USE_ARACOM_SERVER)

  set(SOURCES_SERVER_ARACOM
    ${ARA_COM_SOURCE_PATH}/AraComDataHandler.cpp
    ${ARA_COM_SOURCE_PATH}/ConnectionServerAraCom.cpp
    ${ARA_COM_SOURCE_PATH}/ListenerAraCom.cpp
    ${ARA_COM_SOURCE_PATH}/SecServerImpl.cpp
    ${GEN_FOLDER}/bosch/vrte/sec/crypto/seccryptoservice_skeleton.cpp
    )

  target_sources(${LIB_NAME_SERVER} PUBLIC ${SOURCES_SERVER_ARACOM})

  target_link_libraries(${LIB_NAME_SERVER}
    PUBLIC
    ${com-communication-manager_LIBRARIES}
    ${log-framework-if_LIBRARIES}
    )

  target_include_directories(${LIB_NAME_SERVER}
    PUBLIC
    ${ARA_COM_INCLUDE_DIRS}
    ${com-communication-manager_INCLUDE_DIRS}
    )

endif()
