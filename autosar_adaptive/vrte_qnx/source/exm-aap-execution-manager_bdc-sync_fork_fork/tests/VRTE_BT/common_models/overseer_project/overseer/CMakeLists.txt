add_executable(overseer ./src/overseer.cpp)

target_include_directories(overseer BEFORE PRIVATE ./inc/)

target_link_libraries(overseer PRIVATE         
$<$<PLATFORM_ID:Linux>:pthread> 
$<$<PLATFORM_ID:Linux>:rt>
${core-types_LIBRARIES}
vrte::pipc_sa
${log-framework-if_LIBRARIES}
)

install(
    TARGETS overseer
    DESTINATION tests/VRTE_BT
    COMPONENT VRTE_BT
    PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE
)