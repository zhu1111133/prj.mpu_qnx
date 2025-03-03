################# prd_reset_soc ####################
add_executable(prd_reset_soc 
    reset_soc.cpp)

target_link_libraries(prd_reset_soc PRD::SYSMON)

target_include_directories(prd_reset_soc PUBLIC 
    ./inc/)
install(TARGETS prd_reset_soc RUNTIME DESTINATION bin) 
####################################################