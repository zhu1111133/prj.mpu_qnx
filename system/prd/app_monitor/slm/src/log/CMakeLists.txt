set(LOG prd_log)
add_library (${LOG} src/Log.cpp)

add_library (PRD::LOG ALIAS ${LOG})

target_link_libraries(${LOG} 
    PRD::UTILS
    PRD::GENERIC_LOG)

# Make it position independent, because it is used in shared libraries.
set_target_properties(${LOG} PROPERTIES POSITION_INDEPENDENT_CODE True)

target_include_directories(${LOG} PUBLIC  ./inc/)
target_include_directories(${LOG} PRIVATE ./src/)