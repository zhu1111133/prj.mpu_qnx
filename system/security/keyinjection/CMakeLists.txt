cmake_minimum_required(VERSION 3.13)
project(keyinjection LANGUAGES CXX)
set(COMPONENT_NAME keyinjection)
set(ROOT_PROJECT_PATH "$ENV{ROOT_PROJECT_PATH}")
set(J6B_SDK_PATH ${ROOT_PROJECT_PATH}/chipcode/j6b_sdk)


add_executable(${COMPONENT_NAME}
             ${CMAKE_CURRENT_SOURCE_DIR}/src/security_app_rpmb_keyinjection.cpp
          )

target_link_directories(${COMPONENT_NAME} PUBLIC ${J6B_SDK_PATH}/install/aarch64le/lib)
target_include_directories(${COMPONENT_NAME} PUBLIC ${J6B_SDK_PATH}/hbre/secure_storage/include/)

target_include_directories(${COMPONENT_NAME} PUBLIC ${J6B_SDK_PATH}/install/usr/include)

target_include_directories(${COMPONENT_NAME} 
        PUBLIC 
        ${CMAKE_CURRENT_SOURCE_DIR}/inc
)

target_link_libraries(${COMPONENT_NAME} PUBLIC 
       ${J6B_SDK_PATH}/install/aarch64le/lib/libsecure_storage.so
     )
set_target_properties(${COMPONENT_NAME} PROPERTIES LINK_FLAGS "-Wl,-Map=${CMAKE_CURRENT_BINARY_DIR}/${COMPONENT_NAME}.map")


















######################################################################

#set(EXE_APP_NAME "keyinjection")
#set(CMAKE_CXX_STANDARD 17)
#project(${EXE_APP_NAME} LANGUAGES CXX)
#file(GLOB COMPONENT_SRC_LIST ./src/*.cpp ./inc/*.hpp ./inc/*.h) 
#set(ROOT_PROJECT_PATH "$ENV{ROOT_PROJECT_PATH}")
#if(POLICY CMP0079)
#  cmake_policy(SET CMP0079 NEW)
#endif()
#option(ENABLE_QNX "Enable QNX" ON)

#if(ENABLE_QNX)
#    set(CUR_PREBUILD_LIB_DIR "qnx_aarch64")
 #   set(J6B_SDK_NAME "j6b_sdk")
  #  set(QNX TRUE)
 #   set(ENABLE_RECOVERY "ON")
 #   add_definitions(-DQNX_AARCH64)
#endif(ENABLE_QNX)
#set(TARGET_ARCHITECTURE "aarch64")

#set(J6B_SDK_PATH ${ROOT_PROJECT_PATH}/chipcode/j6b_sdk)

#add_executable(${EXE_APP_NAME}
 #              ${CMAKE_CURRENT_SOURCE_DIR}/src/security_app_rpmb_keyinjection.cpp
  #             )

# target_link_directories(${EXE_APP_NAME} PUBLIC ${J6B_SDK_PATH}/install/aarch64le/lib)
 #target_include_directories(${EXE_APP_NAME} PUBLIC ${J6B_SDK_PATH}/hbre/secure_storage/include/)
 #target_include_directories(${EXE_APP_NAME} PUBLIC ${J6B_SDK_PATH}/hbre/secure_storage/src/libsecure_storage/secure_storage_api/)

 #if(QNX)
  #      target_include_directories(${EXE_APP_NAME} PUBLIC ${J6B_SDK_PATH}/install/usr/include)
 #endif(QNX)

#target_include_directories(${EXE_APP_NAME} 
 #       PUBLIC 
 #       ${CMAKE_CURRENT_SOURCE_DIR}/inc
#)

#target_link_libraries(${EXE_APP_NAME} PUBLIC 
 #       ${J6B_SDK_PATH}/install/aarch64le/lib/libhb_shutdown.so
  #      )
