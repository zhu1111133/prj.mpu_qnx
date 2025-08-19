if(NOT USE_ARACOM)
  if(${CMAKE_SYSTEM_NAME} MATCHES "Linux")
    target_sources(${LIB_NAME_CLIENT}
      PRIVATE
      linux/ConnectionClient.cpp
      linux/ConnectionImpl.cpp
      linux/PollEventList.cpp
      linux/SyscallerImpl.cpp
      Shm.cpp
    )
    target_include_directories(${LIB_NAME_CLIENT} PRIVATE linux/)
  else()
    target_sources(${LIB_NAME_CLIENT}
      PRIVATE
      qnx/ConnectionClient.cpp
      qnx/ConnectionImpl.cpp
      qnx/SyscallerImpl.cpp
      Shm.cpp
    )
    target_include_directories(${LIB_NAME_CLIENT} PRIVATE qnx/)
  endif()
  target_include_directories(${LIB_NAME_CLIENT} PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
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
    ConnectionId.cpp
    Shm.cpp
  )
  target_include_directories(${LIB_NAME_SERVER} PRIVATE linux/)
else()
  target_sources(${LIB_NAME_SERVER}
    PRIVATE
    qnx/ConnectionServer.cpp
    qnx/ConnectionImpl.cpp
    qnx/ListenerImpl.cpp
    qnx/AcceptHandler.cpp
    qnx/SyscallerImpl.cpp
    ConnectionId.cpp
    Shm.cpp
  )
  target_include_directories(${LIB_NAME_SERVER} PRIVATE qnx/)
endif()

target_include_directories(${LIB_NAME_SERVER} PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
