set(PERSIST_LIBRARY persist)
add_library(${PERSIST_LIBRARY}
    src/persistencyhandler.cpp)

target_include_directories(${PERSIST_LIBRARY} PUBLIC 
    ./include
    ${STM_GENERIC_DIR}/include)

target_link_libraries(${PERSIST_LIBRARY} PUBLIC STM::LOG araper)

add_library(STM::PERSIST ALIAS ${PERSIST_LIBRARY})