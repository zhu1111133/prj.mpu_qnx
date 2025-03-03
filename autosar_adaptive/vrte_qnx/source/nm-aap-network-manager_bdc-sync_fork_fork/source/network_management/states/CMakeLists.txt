add_library (states STATIC
           ./src/NetworkModeState.cpp
           ./src/nm_timer.cpp
           ./src/NormalSubState.cpp 
           ./src/PrepareSleepModeState.cpp
           ./src/ReadyToSleepSubState.cpp
           ./src/SleepModeState.cpp
           ./src/RepeatMessageSubState.cpp
           ./src/ImmediateNmMessageSender.cpp
)

add_library (NM::STATES ALIAS states)

target_include_directories(states PRIVATE ./include/)
target_include_directories(states PUBLIC ${CMAKE_SOURCE_DIR}/source/network_management/include)
target_include_directories(states PUBLIC ${CMAKE_SOURCE_DIR}/source/nm_message/include)
target_include_directories(states PRIVATE ${CMAKE_SOURCE_DIR}/source/logging/include)
