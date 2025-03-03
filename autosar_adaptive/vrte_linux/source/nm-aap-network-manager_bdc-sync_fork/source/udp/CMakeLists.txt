add_library (udp STATIC
           src/UdpClient.cpp
           src/UdpInterface.cpp
           src/UdpServer.cpp)

add_library (NM::UDP ALIAS udp)


target_include_directories(udp PRIVATE include)
target_include_directories(udp PRIVATE ${CMAKE_SOURCE_DIR}/source/nm_message/include)
target_include_directories(udp PRIVATE ${CMAKE_SOURCE_DIR}/source/network_management/include)
target_include_directories(udp PRIVATE ${CMAKE_SOURCE_DIR}/source/network_management/states/include)
target_include_directories(udp PRIVATE ${CMAKE_SOURCE_DIR}/source/logging/include)
target_include_directories(udp PRIVATE ${CMAKE_SOURCE_DIR}/source/main/include)

target_link_libraries (udp
                      PRIVATE NM::NMMESSAGE                    
)
