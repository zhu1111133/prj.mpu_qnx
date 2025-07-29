add_executable(log_sender log_sender.cpp)
set(OVERSEER_PATH ${EM_APPL}/tests/VRTE_BT/common_models/overseer_project/overseer)
message(STATUS "OVERSEER PATH: "  ${OVERSEER_PATH})

target_include_directories(log_sender BEFORE PRIVATE ${OVERSEER_PATH}/inc/)

target_link_libraries(log_sender PRIVATE         
$<$<PLATFORM_ID:Linux>:pthread> 
$<$<PLATFORM_ID:Linux>:rt>
${core-types_LIBRARIES}
vrte::pipc_sa
)

install(
    TARGETS log_sender
    DESTINATION tests/VRTE_BT
    COMPONENT VRTE_BT
    PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE
)