# --------------------------------------------------------------------------
# Copyright (c) Robert Bosch GmbH, 2019. All rights reserved.
# The reproduction, distribution and utilization of this document as well as the communication of its contents to
# others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
# All rights reserved in the event of the grant of a patent, utility model or design.
# --------------------------------------------------------------------------
 

# Set the APP_NAME and the EXE_APP_NAME
set(EXE_APP_NAME "Exe_DvDiagService")
set(PROJECT_NAME ${EXE_APP_NAME})

# Change the name of the project and the executable name (project name = executable name)
project(${PROJECT_NAME} LANGUAGES CXX)

# Define the "executable-part" of the application (everything that is in the Executables folder)
add_executable(${PROJECT_NAME} _src/${EXE_APP_NAME}.cpp)

### ARA::COM
find_package(com-communication-manager CONFIG REQUIRED)

### ARA::LOG
find_package(log-framework-if CONFIG REQUIRED)

### ARA::EXEC
find_package(exm-executionclient-lib CONFIG REQUIRED)


target_link_libraries(${PROJECT_NAME}           
    PRIVATE
        ${com-communication-manager_LIBRARIES} 
        ${exm-executionclient-LIBRARIES}
        ${log-framework-if_LIBRARIES}
)

target_include_directories(${PROJECT_NAME}
    PRIVATE
    	${com-communication-manager_INCLUDE_DIRS}
    	${log-framework-if_INCLUDE_DIRS}
)
#################################################   FINDING NEEDED PACKAGES ABOVE  ##############################################################################################

target_link_libraries(${PROJECT_NAME}           
    PRIVATE
        CPTestServer
)
# Include the proxy-skeleton directory which has been generated in the SWC-Cmake-List. They are needed
# for the included files in the src-file
target_include_directories(${PROJECT_NAME} 
    PRIVATE
        ${CMAKE_BINARY_DIR}/gen/DvDiagService
        ${CMAKE_CURRENT_LIST_DIR}/../VehFct/DvDiagService/_inc

)

vrteb_strip_debug(TARGET_NAME ${PROJECT_NAME} INSTALL_STRIPPED_DIR /hk/opt/app)