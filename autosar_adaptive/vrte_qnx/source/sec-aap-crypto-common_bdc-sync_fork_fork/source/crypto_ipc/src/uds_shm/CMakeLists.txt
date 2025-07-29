# @copyright 2021 All rights reserved by ROBERT BOSCH GMBH and DENSO CORPORATION.

if(NOT USE_ARACOM)
  if(${CMAKE_SYSTEM_NAME} MATCHES "Linux")
    target_sources(${LIB_NAME_CLIENT}
      PRIVATE
      linux/ConnectionClient.cpp
      linux/ConnectionImpl.cpp
      linux/PollEventList.cpp
      linux/SyscallerImpl.cpp
      AclImpl.cpp
      Shm.cpp
    )
    target_include_directories(${LIB_NAME_CLIENT} PUBLIC linux/)
    target_link_libraries(${LIB_NAME_CLIENT} PUBLIC acl rt)
  else()
    target_sources(${LIB_NAME_CLIENT}
      PRIVATE
      qnx/ConnectionClient.cpp
      qnx/ConnectionImpl.cpp
      qnx/SyscallerImpl.cpp
      AclImpl.cpp
      Shm.cpp
    )
    target_include_directories(${LIB_NAME_CLIENT} PUBLIC qnx/)
    target_compile_definitions(${LIB_NAME_CLIENT} PUBLIC QNX)
    target_link_libraries(${LIB_NAME_CLIENT} PUBLIC c)
  endif()
  target_include_directories(${LIB_NAME_CLIENT} PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
endif()

if(${CMAKE_SYSTEM_NAME} MATCHES "Linux")
  target_sources(${LIB_NAME_SERVER}
    PRIVATE
    linux/AcceptHandler.cpp
    linux/ConnectionServer.cpp
    linux/ConnectionImpl.cpp
    linux/ListenerImpl.cpp
    linux/PollEventList.cpp
    linux/SyscallerImpl.cpp
    AclImpl.cpp
    ConnectionId.cpp
    Shm.cpp
  )
  target_include_directories(${LIB_NAME_SERVER} PRIVATE linux/)
  target_link_libraries(${LIB_NAME_SERVER} PUBLIC acl pthread rt)
else()
  target_sources(${LIB_NAME_SERVER}
    PRIVATE
    qnx/ConnectionServer.cpp
    qnx/ConnectionImpl.cpp
    qnx/ListenerImpl.cpp
    qnx/AcceptHandler.cpp
    qnx/SyscallerImpl.cpp
    AclImpl.cpp
    ConnectionId.cpp
    Shm.cpp
  )
  target_include_directories(${LIB_NAME_SERVER} PRIVATE qnx/)
  target_compile_definitions(${LIB_NAME_SERVER} PRIVATE QNX)
  target_link_libraries(${LIB_NAME_SERVER} PUBLIC c)
endif()

target_include_directories(${LIB_NAME_SERVER} PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
