set(MSG_LOOP_LIBRARY msg_loop)
add_library(${MSG_LOOP_LIBRARY}
    ./src/EventBase.cpp
    ./src/Event.cpp
    ./src/eventmanager.cpp
    ./src/RetriedRequester.cpp)

target_include_directories(${MSG_LOOP_LIBRARY} PUBLIC 
    ./include
    ${STM_GENERIC_DIR}/include)

include(fdbus)

target_link_libraries(${MSG_LOOP_LIBRARY} PUBLIC STM::FDBUS)

add_library(STM::MSG_LOOP ALIAS ${MSG_LOOP_LIBRARY})
