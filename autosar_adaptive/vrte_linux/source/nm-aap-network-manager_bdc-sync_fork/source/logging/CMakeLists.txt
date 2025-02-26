add_library (logging STATIC
           src/LogManager.cpp)

add_library (NM::LOGGING ALIAS logging)

target_include_directories(logging PRIVATE ${DEFAULT_INCLUDE_PATH_LIST})
target_include_directories(logging PRIVATE ${PARTS_FOLDER_PATH}/lib/libara_com/include)
target_include_directories(logging PRIVATE include)
