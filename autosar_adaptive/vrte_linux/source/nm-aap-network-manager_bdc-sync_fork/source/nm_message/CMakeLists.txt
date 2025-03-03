add_library (nm_message STATIC
           src/NmMessage.cpp)

add_library (NM::NMMESSAGE ALIAS nm_message)

target_include_directories(nm_message PRIVATE include)
target_include_directories(nm_message PRIVATE ${CMAKE_SOURCE_DIR}/source/network_management/include)
target_include_directories(nm_message PRIVATE ${CMAKE_SOURCE_DIR}/source/logging/include)
